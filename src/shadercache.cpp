#include "shadercache.h"

#include <windows.h>
#include <d3dcompiler.h>

#include <atomic>
#include <condition_variable>
#include <cstdio>
#include <deque>
#include <map>
#include <mutex>
#include <thread>

#include "log.h"

namespace {

struct Entry {
    bool done = false;         // false: being compiled (by the warm-up, or by a Get)
    ID3DBlob* code = nullptr;  // one reference, the cache's own; null when it didn't compile
    std::string error;
    double ms = 0.0;
};

std::mutex g_mutex;
std::condition_variable g_finished;
std::map<std::string, Entry> g_entries;  // by KeyOf (entries are never erased while the game runs: ForgetForTests alone)
std::deque<const shadercache::Shader*> g_queue;
bool g_warming = false;
shadercache::Counts g_counts;
std::atomic<bool> g_ahead{false};  // SetAhead (weapon.txt "firsthold 1"; off without the line)

// What makes a compile what it is: the text (where it is and how long), the function, the profile, the flags and the macros.
std::string KeyOf(const shadercache::Shader& s) {
    char head[96];
    std::snprintf(head, sizeof(head), "%p:%zu:%x:", static_cast<const void*>(s.source), s.size, s.flags);
    std::string key(head);
    key += s.entry ? s.entry : "";
    key += ':';
    key += s.profile ? s.profile : "";
    for (const D3D_SHADER_MACRO* m = s.macros; m && m->Name; ++m) {
        key += ';';
        key += m->Name;
        key += '=';
        key += m->Definition ? m->Definition : "";
    }
    return key;
}

double Now() {
    static LARGE_INTEGER s_frequency{};
    if (!s_frequency.QuadPart)
        QueryPerformanceFrequency(&s_frequency);
    LARGE_INTEGER t;
    QueryPerformanceCounter(&t);
    return 1000.0 * static_cast<double>(t.QuadPart) / static_cast<double>(s_frequency.QuadPart);
}

// D3DCompile as the modules called it before (no lock held).
ID3DBlob* CompileNow(const shadercache::Shader& s, std::string& error, double& ms) {
    const double from = Now();
    ID3DBlob* code = nullptr;
    ID3DBlob* errors = nullptr;
    const HRESULT hr = D3DCompile(s.source, s.size, s.name, s.macros, nullptr, s.entry, s.profile, s.flags, 0, &code, &errors);
    ms = Now() - from;
    if (FAILED(hr) || !code) {
        if (code)
            code->Release();
        code = nullptr;
        error = errors && errors->GetBufferPointer() ? static_cast<const char*>(errors->GetBufferPointer()) : "no message";
    }
    if (errors)
        errors->Release();
    return code;
}

void WarmThread() {
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_LOWEST);
    const double from = Now();
    int made = 0, failed = 0;
    double slowest = 0.0;
    const char* slowestName = "";
    std::unique_lock lock(g_mutex);
    while (!g_queue.empty()) {
        const shadercache::Shader* s = g_queue.front();
        g_queue.pop_front();
        std::string key;
        try {
            key = KeyOf(*s);
            if (g_entries.count(key))
                continue;  // asked for already (being compiled by its Get, or done)
            g_entries[key];  // being compiled
        } catch (...) {
            continue;  // (no memory for its name: its Get compiles it, as before)
        }
        lock.unlock();
        std::string error;
        double ms = 0.0;
        ID3DBlob* code = CompileNow(*s, error, ms);
        lock.lock();
        Entry& e = g_entries[key];  // (there: inserted above, never erased meanwhile)
        e.code = code;
        e.error = error;
        e.ms = ms;
        e.done = true;
        ++g_counts.warmed;
        g_counts.warmMs += ms;
        code ? ++made : ++failed;
        if (ms > slowest)
            slowest = ms, slowestName = s->name;
        g_finished.notify_all();
    }
    g_warming = false;
    g_counts.warming = false;
    lock.unlock();
    Log("Shaders: %d of the mod's own compiled ahead on a thread of their own in %.0f ms (the slowest %s, %.0f ms)%s: a gun's first sight, "
        "shot or casing doesn't compile them on the drawing thread",
        made, Now() - from, slowestName, slowest, failed ? "; some didn't compile, said when they're asked for" : "");
}

}  // namespace

namespace shadercache {

ID3DBlob* Get(const Shader& shader, std::string* error) {
    if (!g_ahead.load(std::memory_order_relaxed)) {
        // No "firsthold 1" (or "firsthold 0"): as before, compiled here every time, kept nowhere.
        std::string words;
        double ms = 0.0;
        ID3DBlob* code = CompileNow(shader, words, ms);
        if (!code && error)
            *error = words;
        return code;
    }
    std::unique_lock lock(g_mutex);
    Entry* e = nullptr;  // (a map's node: stays where it is as others are added)
    bool mine = false;   // nothing had asked for it: compiled here
    try {
        const std::string key = KeyOf(shader);
        auto it = g_entries.find(key);
        if (it == g_entries.end()) {
            it = g_entries.emplace(key, Entry{}).first;
            mine = true;
        }
        e = &it->second;
    } catch (...) {
        // No memory for the cache's own: compiled here and kept nowhere, as before.
        lock.unlock();
        std::string words;
        double ms = 0.0;
        ID3DBlob* code = CompileNow(shader, words, ms);
        if (!code && error)
            *error = words;
        return code;
    }
    if (mine) {
        lock.unlock();
        std::string words;
        double ms = 0.0;
        ID3DBlob* code = CompileNow(shader, words, ms);
        if (ms >= 20.0)
            Log("Shaders: %s %s compiled where it was asked for, %.0f ms (it wasn't made ready ahead)", shader.name ? shader.name : "?",
                shader.entry ? shader.entry : "?", ms);
        lock.lock();
        e->code = code;
        e->error = words;
        e->ms = ms;
        e->done = true;
        ++g_counts.compiled;
        g_counts.compileMs += ms;
        g_finished.notify_all();
    } else if (!e->done) {
        const double from = Now();
        g_finished.wait(lock, [e] { return e->done; });
        ++g_counts.waited;
        g_counts.waitMs += Now() - from;
    } else {
        ++g_counts.ready;
    }
    if (!e->code) {
        if (error)
            *error = e->error;
        return nullptr;
    }
    e->code->AddRef();
    return e->code;
}

void Warm(const Shader* const* list, size_t count) {
    if (!list || !count)
        return;
    std::lock_guard lock(g_mutex);
    try {
        for (size_t i = 0; i < count; ++i)
            if (list[i])
                g_queue.push_back(list[i]);
        if (g_warming)
            return;  // the running thread takes these too
        std::thread(WarmThread).detach();
        g_warming = true;
        g_counts.warming = true;
    } catch (...) {
        // No thread (or no memory): nothing compiled ahead; each Get compiles its own, as before.
        g_queue.clear();
    }
}

void SetAhead(bool on) {
    g_ahead.store(on, std::memory_order_relaxed);
}

bool Ahead() {
    return g_ahead.load(std::memory_order_relaxed);
}

Counts Count() {
    std::lock_guard lock(g_mutex);
    return g_counts;
}

bool BeingCompiled(const Shader& shader) {
    std::lock_guard lock(g_mutex);
    try {
        const auto it = g_entries.find(KeyOf(shader));
        return it != g_entries.end() && !it->second.done;
    } catch (...) {
        return false;
    }
}

void ForgetForTests() {
    std::lock_guard lock(g_mutex);
    for (auto& kv : g_entries)
        if (kv.second.code)
            kv.second.code->Release();
    g_entries.clear();
    g_queue.clear();
    g_counts = Counts{};
}

}  // namespace shadercache
