// The OpenXR runtime and API layers checked on this PC before the OpenXR loader takes them, and the loader's own words caught
// (xrcheck.h says what and why).

#include "xrcheck.h"

#include <windows.h>
#include <fcntl.h>
#include <io.h>

#include <algorithm>
#include <cstdio>
#include <mutex>

namespace xrcheck {
namespace {

bool FileThere(const std::wstring& path) {
    const DWORD a = path.empty() ? INVALID_FILE_ATTRIBUTES : GetFileAttributesW(path.c_str());
    return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY);
}

std::wstring Folder(const std::wstring& path) {
    const size_t slash = path.find_last_of(L"\\/");
    return slash == std::wstring::npos ? std::wstring() : path.substr(0, slash);
}

std::wstring FileName(const std::wstring& path) {
    const size_t slash = path.find_last_of(L"\\/");
    return slash == std::wstring::npos ? path : path.substr(slash + 1);
}

std::wstring Lower(std::wstring s) {
    for (wchar_t& c : s)
        if (c >= L'A' && c <= L'Z')
            c = static_cast<wchar_t>(c - L'A' + L'a');
    return s;
}

// Windows' own words for an error code (one line, no full stop).
std::string SystemText(DWORD code) {
    char text[512] = {};
    const DWORD n = FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, nullptr, code,
                                   MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US), text, sizeof(text), nullptr);
    std::string s(text, n);
    while (!s.empty() && (s.back() == '\n' || s.back() == '\r' || s.back() == ' ' || s.back() == '.'))
        s.pop_back();
    return s;
}

// A file's first `most` bytes; error: Windows' error when it can't be opened or read.
bool ReadBytes(const std::wstring& path, size_t most, std::vector<unsigned char>& out, DWORD& error) {
    out.clear();
    error = 0;
    const HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                                 OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) {
        error = GetLastError();
        return false;
    }
    LARGE_INTEGER size{};
    GetFileSizeEx(h, &size);
    const size_t want = static_cast<size_t>(std::min<long long>(size.QuadPart, static_cast<long long>(most)));
    out.resize(want);
    size_t got = 0;
    while (got < want) {
        DWORD n = 0;
        if (!ReadFile(h, out.data() + got, static_cast<DWORD>(std::min<size_t>(want - got, 1 << 20)), &n, nullptr)) {
            error = GetLastError();
            break;
        }
        if (!n)
            break;
        got += n;
    }
    CloseHandle(h);
    out.resize(got);
    return error == 0;
}

std::string Shown(const std::wstring& path) { return Utf8(path); }

std::string ErrorWithText(DWORD code) {
    char n[32];
    std::snprintf(n, sizeof(n), "error %lu", static_cast<unsigned long>(code));
    const std::string text = SystemText(code);
    return text.empty() ? std::string(n) : std::string(n) + ": " + text;
}

// The DLLs a library names (its import table) that Windows wouldn't find: in none of the places the loader's two loads look (the
// library's own folder, the game's, Windows' 32-bit system folder, the Windows folder, the current folder, the PATH). Names Windows
// provides itself (api-ms-..., ext-ms-...) are never missing.
std::vector<std::string> MissingImports(const std::wstring& library) {
    std::vector<std::string> missing;
    std::vector<unsigned char> bytes;
    DWORD error = 0;
    if (!ReadBytes(library, 64u << 20, bytes, error))
        return missing;
    const Pe pe = ReadPe(bytes.data(), bytes.size(), true);
    std::vector<std::wstring> places{Folder(library)};
    wchar_t buffer[MAX_PATH * 2] = {};
    if (GetModuleFileNameW(nullptr, buffer, MAX_PATH))
        places.push_back(Folder(buffer));
    if (GetSystemDirectoryW(buffer, MAX_PATH))  // (a 32-bit program's System32 is SysWOW64, by Windows' own redirection)
        places.push_back(buffer);
    if (GetWindowsDirectoryW(buffer, MAX_PATH))
        places.push_back(buffer);
    if (GetCurrentDirectoryW(MAX_PATH, buffer))
        places.push_back(buffer);
    std::vector<wchar_t> pathVar(32768);
    if (const DWORD n = GetEnvironmentVariableW(L"PATH", pathVar.data(), static_cast<DWORD>(pathVar.size())); n && n < pathVar.size()) {
        std::wstring all(pathVar.data(), n);
        for (size_t at = 0; at <= all.size();) {
            size_t end = all.find(L';', at);
            if (end == std::wstring::npos)
                end = all.size();
            std::wstring one = all.substr(at, end - at);
            if (!one.empty())
                places.push_back(one);
            at = end + 1;
        }
    }
    for (const std::string& name : pe.imports) {
        if (ApiSet(name))
            continue;
        const std::wstring wide = Wide(name);
        bool found = false;
        for (const std::wstring& place : places)
            if (!place.empty() && FileThere(place + L"\\" + wide)) {
                found = true;
                break;
            }
        if (!found)
            missing.push_back(name);
    }
    return missing;
}

// A real load of the library, as the loader makes it (LoadLibraryW; on error 126 with the file there, again with its own folder and
// the default ones), freed at once. Windows' error, 0 when it loaded. Error boxes are kept off (a damaged file would show one).
DWORD TestLoad(const std::wstring& path, bool& already) {
    already = GetModuleHandleW(path.c_str()) != nullptr;
    if (already)
        return 0;  // (in the game already: it loads, and it's left as it is)
    DWORD previous = 0;
    SetThreadErrorMode(SEM_FAILCRITICALERRORS | SEM_NOOPENFILEERRORBOX, &previous);
    HMODULE h = LoadLibraryW(path.c_str());
    DWORD error = h ? 0 : GetLastError();
    if (!h && error == ERROR_MOD_NOT_FOUND && FileThere(path)) {
        h = LoadLibraryExW(path.c_str(), nullptr, LOAD_LIBRARY_SEARCH_DEFAULT_DIRS | LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR);
        error = h ? 0 : GetLastError();
    }
    SetThreadErrorMode(previous, nullptr);
    if (h)
        FreeLibrary(h);
    return error;
}

// The library a manifest names, checked: there, a 32-bit program file, and with testLoad loaded for real. kind: "its library" or the
// like for the words. Fills the finding's library, what, todo (todo: the caller's, for the library's own problems).
void CheckLibrary(Finding& f, const Library& lib, bool testLoad, const std::string& todo) {
    f.library = lib.path;
    if (!lib.bareName) {
        if (!FileThere(lib.path)) {
            f.ok = false;
            f.what = "its library " + Shown(lib.path) + " is missing";
            f.todo = todo;
            return;
        }
        std::vector<unsigned char> head;
        DWORD error = 0;
        if (!ReadBytes(lib.path, 4096, head, error)) {
            f.ok = false;
            f.what = "its library " + Shown(lib.path) + " can't be read (" + ErrorWithText(error) + ")";
            f.todo = error == ERROR_ACCESS_DENIED || error == ERROR_SHARING_VIOLATION
                         ? "if an antivirus holds or blocked it, allow it there; else " + todo
                         : todo;
            return;
        }
        const Pe pe = ReadPe(head.data(), head.size(), false);
        if (!pe.program) {
            f.ok = false;
            f.what = "its library " + Shown(lib.path) + " isn't a program file (damaged, or a half-finished download)";
            f.todo = todo;
            return;
        }
        if (pe.machine != kMachineX86) {
            f.ok = false;
            f.what = "its library " + Shown(lib.path) + " is a " + MachineWords(pe.machine) +
                     " program file, and Battlefield 3 is a 32-bit game: it needs a 32-bit one";
            f.todo = todo;
            return;
        }
    }
    if (!testLoad) {
        f.what = lib.bareName ? "its library " + Shown(lib.path) + " is a name alone (found the way Windows finds DLLs)"
                              : "its library " + Shown(lib.path) + " is there, a 32-bit program file";
        return;
    }
    bool already = false;
    f.loadTested = true;
    f.loadError = TestLoad(lib.path, already);
    if (!f.loadError) {
        f.what = "its library " + Shown(lib.path) + (already ? " is loaded in the game already" : " is there, 32-bit, and loads (a test load, freed at once)");
        return;
    }
    f.ok = false;
    f.what = "Windows can't load its library " + Shown(lib.path) + ": " + LoadErrorWords(f.loadError, SystemText(f.loadError));
    f.todo = todo;
    if (f.loadError == ERROR_MOD_NOT_FOUND && FileThere(lib.path)) {
        f.missing = MissingImports(lib.path);
        const bool vc = std::any_of(f.missing.begin(), f.missing.end(), [](const std::string& n) { return VcRuntime(n); });
        std::string named;
        for (const std::string& n : f.missing)
            named += (named.empty() ? "" : ", ") + n;
        if (!named.empty())
            f.what += ": it needs " + named + ", not found on this PC";
        if (vc || f.missing.empty())
            f.todo = std::string(vc ? "install" : "most likely the 32-bit Microsoft Visual C++ Redistributable is missing: install") +
                     " Microsoft's Visual C++ Redistributable for x86 (the 32-bit one; a 64-bit Windows needs it too, beside the x64 "
                     "one): https://aka.ms/vs/17/release/vc_redist.x86.exe" +
                     (vc ? "" : "; if that doesn't help, " + todo);
    } else if (f.loadError == ERROR_ACCESS_DENIED || f.loadError == 225) {
        f.todo = "allow " + Shown(FileName(lib.path)) + " in your antivirus (Windows Security: Protection history), then start again";
    } else if (f.loadError == 4551 || f.loadError == 1260) {
        f.todo = "it's blocked by Windows' application control on this PC (Smart App Control or a policy): " + todo;
    }
}

// The registry's string under HKEY_LOCAL_MACHINE as this 32-bit program sees it (the loader's own view), or empty.
std::wstring RegistryString(const wchar_t* key, const wchar_t* name) {
    HKEY k = nullptr;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, key, 0, KEY_QUERY_VALUE, &k) != ERROR_SUCCESS)
        return {};
    wchar_t value[1024] = {};
    DWORD size = sizeof(value) - sizeof(wchar_t), type = 0;
    const bool ok = RegQueryValueExW(k, name, nullptr, &type, reinterpret_cast<BYTE*>(value), &size) == ERROR_SUCCESS &&
                    (type == REG_SZ || type == REG_EXPAND_SZ);
    RegCloseKey(k);
    return ok ? value : std::wstring();
}

bool EnvSet(const std::string& name) {
    return !name.empty() && GetEnvironmentVariableW(Wide(name).c_str(), nullptr, 0) != 0;
}

std::mutex g_captureMutex;
std::wstring g_capture;      // the loader's words' file
long long g_captureRead = 0;  // how far LoaderLines has read it
bool g_captureQuiet = false;  // std::cout no longer caught (past 4 MB)

}  // namespace

std::wstring Wide(const std::string& utf8) {
    if (utf8.empty())
        return {};
    const int n = MultiByteToWideChar(CP_UTF8, 0, utf8.data(), static_cast<int>(utf8.size()), nullptr, 0);
    std::wstring w(static_cast<size_t>(std::max(n, 0)), L'\0');
    if (n > 0)
        MultiByteToWideChar(CP_UTF8, 0, utf8.data(), static_cast<int>(utf8.size()), w.data(), n);
    return w;
}

std::string Utf8(const std::wstring& wide) {
    if (wide.empty())
        return {};
    const int n = WideCharToMultiByte(CP_UTF8, 0, wide.data(), static_cast<int>(wide.size()), nullptr, 0, nullptr, nullptr);
    std::string s(static_cast<size_t>(std::max(n, 0)), '\0');
    if (n > 0)
        WideCharToMultiByte(CP_UTF8, 0, wide.data(), static_cast<int>(wide.size()), s.data(), n, nullptr, nullptr);
    return s;
}

Runtime RuntimeOf(const std::wstring& manifest) {
    const std::wstring name = Lower(FileName(manifest));
    if (name == L"steamxr_win32.json" || name == L"steamxr_win64.json")
        return Runtime::kSteamVr;
    if (name == L"virtualdesktop-openxr-32.json" || name == L"virtualdesktop-openxr.json")
        return Runtime::kVdxr;
    if (name == L"oculus_openxr_32.json" || name == L"oculus_openxr_64.json")
        return Runtime::kMeta;
    return Runtime::kOther;
}

const char* RuntimeName(Runtime runtime) {
    switch (runtime) {
    case Runtime::kSteamVr: return "SteamVR's OpenXR runtime";
    case Runtime::kVdxr: return "Virtual Desktop's own OpenXR runtime (VDXR)";
    case Runtime::kMeta: return "Meta's OpenXR runtime (the Quest's PC app)";
    default: return "the OpenXR runtime";
    }
}

namespace {
const char* RuntimeTodo(Runtime runtime) {
    switch (runtime) {
    case Runtime::kSteamVr:
        return "start SteamVR once from Steam (it sets its runtime up again); if that doesn't do it, have Steam check SteamVR's files "
               "(Library, SteamVR, Properties, Installed Files, Verify integrity of tool files)";
    case Runtime::kVdxr:
        return "update or reinstall the Virtual Desktop Streamer on this PC (VDXR comes with it), or start with Start BF3 VR.bat to "
               "play through SteamVR";
    case Runtime::kMeta:
        return "repair the Quest's PC app (Meta Horizon Link), or install SteamVR: the mod takes SteamVR's runtime when it's there";
    default:
        return "reinstall the VR program it belongs to, or install SteamVR (the mod takes SteamVR's runtime when it's there)";
    }
}
}  // namespace

bool Elevated() {
    static const bool elevated = [] {
        HANDLE token = nullptr;
        if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token))
            return false;
        unsigned char buffer[SECURITY_MAX_SID_SIZE + sizeof(DWORD) + 16] = {};
        DWORD size = 0;
        bool high = false;
        if (GetTokenInformation(token, TokenIntegrityLevel, buffer, sizeof(buffer), &size)) {
            const auto* label = reinterpret_cast<const TOKEN_MANDATORY_LABEL*>(buffer);
            if (label->Label.Sid) {
                const DWORD count = *GetSidSubAuthorityCount(label->Label.Sid);
                high = count && *GetSidSubAuthority(label->Label.Sid, count - 1) > SECURITY_MANDATORY_MEDIUM_RID;
            }
        }
        CloseHandle(token);
        return high;
    }();
    return elevated;
}

Target LoaderTarget() {
    Target t;
    std::vector<wchar_t> value(32768);
    const DWORD n = GetEnvironmentVariableW(L"XR_RUNTIME_JSON", value.data(), static_cast<DWORD>(value.size()));
    if (n && n < value.size())
        t.env.assign(value.data(), n);
    if (!t.env.empty() && !Elevated()) {
        t.manifest = t.env;
        t.from = "XR_RUNTIME_JSON";
    } else {
        t.envIgnored = !t.env.empty();
        t.manifest = RegistryString(L"SOFTWARE\\Khronos\\OpenXR\\1", L"ActiveRuntime");
        t.from = "the registry's 32-bit active runtime";
    }
    // (The loader makes a relative one absolute from the game's current folder.)
    if (!t.manifest.empty()) {
        wchar_t full[MAX_PATH * 2] = {};
        if (const DWORD m = GetFullPathNameW(t.manifest.c_str(), MAX_PATH * 2, full, nullptr); m && m < MAX_PATH * 2)
            t.manifest = full;
    }
    return t;
}

Finding CheckRuntime(const std::wstring& manifest, bool testLoad) {
    Finding f;
    const Runtime kind = RuntimeOf(manifest);
    const std::string todo = RuntimeTodo(kind);
    f.name = Utf8(FileName(manifest));
    if (manifest.empty()) {
        f.ok = false;
        f.what = "no 32-bit OpenXR runtime is set on this PC (none is active for 32-bit programs, and the mod points the game at none)";
        f.todo = "install SteamVR from Steam (free) and start it once: the mod takes its runtime";
        return f;
    }
    std::vector<unsigned char> bytes;
    DWORD error = 0;
    if (!ReadBytes(manifest, 1u << 20, bytes, error)) {
        f.ok = false;
        f.what = error == ERROR_FILE_NOT_FOUND || error == ERROR_PATH_NOT_FOUND
                     ? "its manifest " + Shown(manifest) + " is missing"
                     : "its manifest " + Shown(manifest) + " can't be read (" + ErrorWithText(error) + ")";
        f.todo = todo;
        return f;
    }
    const Manifest m = RuntimeManifest(std::string(bytes.begin(), bytes.end()));
    if (!m.name.empty())
        f.name = m.name;
    if (!m.valid) {
        f.ok = false;
        f.what = "its manifest " + Shown(manifest) + " can't be used: " + m.problem;
        f.todo = todo;
        return f;
    }
    CheckLibrary(f, ResolveLibrary(manifest, Wide(m.libraryPath)), testLoad, todo);
    return f;
}

Layer LayerFrom(const std::wstring& manifest, bool user) {
    Layer l;
    l.manifest = manifest;
    l.user = user;
    std::vector<unsigned char> bytes;
    DWORD error = 0;
    if (!ReadBytes(manifest, 1u << 20, bytes, error)) {
        l.skipped = "its manifest can't be read (" + ErrorWithText(error) + "): the OpenXR loader passes it over";
        return l;
    }
    l.m = LayerManifest(std::string(bytes.begin(), bytes.end()), true, [](const std::string& name) { return EnvSet(name); });
    if (!l.m.valid) {
        l.skipped = l.m.problem;
        return l;
    }
    const Library lib = ResolveLibrary(manifest, Wide(l.m.libraryPath));
    l.library = lib.path;
    if (!lib.bareName && !FileThere(lib.path)) {
        l.skipped = "its library " + Shown(lib.path) + " isn't there: the OpenXR loader passes it over";
        return l;
    }
    l.loads = true;
    return l;
}

std::vector<Layer> ImplicitLayers() {
    std::vector<Layer> layers;
    auto read = [&](HKEY hive, bool user) {
        HKEY k = nullptr;
        if (RegOpenKeyExW(hive, L"SOFTWARE\\Khronos\\OpenXR\\1\\ApiLayers\\Implicit", 0, KEY_QUERY_VALUE, &k) != ERROR_SUCCESS)
            return;
        for (DWORD i = 0; i < 512; ++i) {
            wchar_t name[1024] = {};
            DWORD nameSize = 1023, value = 1, valueSize = sizeof(value), type = 0;
            if (RegEnumValueW(k, i, name, &nameSize, nullptr, &type, reinterpret_cast<BYTE*>(&value), &valueSize) != ERROR_SUCCESS)
                break;
            // (The loader's rule: on when its value is a DWORD 0; the name a .json file that's there.)
            if (valueSize != sizeof(value) || value != 0)
                continue;
            const std::wstring path = name;
            if (path.size() < 5 || path.compare(path.size() - 5, 5, L".json") != 0 || !FileThere(path))
                continue;
            layers.push_back(LayerFrom(path, user));
        }
        RegCloseKey(k);
    };
    read(HKEY_LOCAL_MACHINE, false);
    if (!Elevated())
        read(HKEY_CURRENT_USER, true);
    return layers;
}

Finding CheckLayer(const Layer& layer, bool testLoad) {
    Finding f;
    f.name = layer.m.name.empty() ? Utf8(FileName(layer.manifest)) : layer.m.name;
    if (!layer.loads) {
        f.what = layer.skipped;
        return f;
    }
    const std::string folder = Shown(Folder(layer.manifest));
    CheckLibrary(f, ResolveLibrary(layer.manifest, Wide(layer.m.libraryPath)), testLoad,
                 "update or uninstall the program this OpenXR add-on comes with (its files are in " + folder + ")");
    return f;
}

bool TurnOff(const Layer& layer) {
    if (layer.m.disableEnv.empty())
        return false;
    return SetEnvironmentVariableW(Wide(layer.m.disableEnv).c_str(), L"1") != 0;
}

bool CaptureLoader(const std::wstring& file) {
    const HANDLE h = CreateFileW(file.c_str(), GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                                 CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE)
        return false;
    // stdout and stderr given descriptors of their own first (in a game they have none), then both pointed at the file's one handle:
    // one place in the file for both, so their lines come in the order written.
    FILE* f = nullptr;
    if (_wfreopen_s(&f, L"NUL", L"w", stdout) != 0 || _wfreopen_s(&f, L"NUL", L"w", stderr) != 0) {
        CloseHandle(h);
        return false;
    }
    const int fd = _open_osfhandle(reinterpret_cast<intptr_t>(h), _O_WRONLY | _O_TEXT);
    if (fd < 0) {
        CloseHandle(h);
        return false;
    }
    const bool ok = _dup2(fd, _fileno(stdout)) == 0 && _dup2(fd, _fileno(stderr)) == 0;
    _close(fd);
    setvbuf(stdout, nullptr, _IONBF, 0);
    setvbuf(stderr, nullptr, _IONBF, 0);
    std::lock_guard lock(g_captureMutex);
    g_capture = ok ? file : std::wstring();
    g_captureRead = 0;
    g_captureQuiet = false;
    return ok;
}

bool Capturing() {
    std::lock_guard lock(g_captureMutex);
    return !g_capture.empty();
}

std::vector<std::string> LoaderLines() {
    std::vector<std::string> kept;
    std::lock_guard lock(g_captureMutex);
    if (g_capture.empty())
        return kept;
    const HANDLE h = CreateFileW(g_capture.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                                 OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE)
        return kept;
    LARGE_INTEGER size{};
    GetFileSizeEx(h, &size);
    if (size.QuadPart < g_captureRead)
        g_captureRead = 0;
    const long long count = std::min<long long>(size.QuadPart - g_captureRead, 1 << 20);
    std::string text(static_cast<size_t>(std::max<long long>(count, 0)), '\0');
    LARGE_INTEGER at{};
    at.QuadPart = g_captureRead;
    DWORD got = 0;
    if (count > 0 && SetFilePointerEx(h, at, nullptr, FILE_BEGIN))
        ReadFile(h, text.data(), static_cast<DWORD>(count), &got, nullptr);
    CloseHandle(h);
    text.resize(got);
    const size_t end = text.find_last_of('\n');
    if (end != std::string::npos) {
        g_captureRead += static_cast<long long>(end + 1);
        for (size_t from = 0; from <= end;) {
            size_t stop = text.find('\n', from);
            std::string line = text.substr(from, stop - from);
            while (!line.empty() && (line.back() == '\r' || line.back() == ' '))
                line.pop_back();
            if (LoaderLineKept(line) && (kept.empty() || kept.back() != line))  // (an error comes on both streams: once here)
                kept.push_back(std::move(line));
            from = stop + 1;
        }
    }
    if (!g_captureQuiet && size.QuadPart > (4ll << 20)) {
        // std::cout from here into nothing; std::cerr (the loader's errors) still into the file.
        FILE* f = nullptr;
        if (_wfreopen_s(&f, L"NUL", L"w", stdout) == 0)
            setvbuf(stdout, nullptr, _IONBF, 0);
        g_captureQuiet = true;
        kept.push_back("(the OpenXR loader's own lines: past 4 MB, only its errors are kept from here)");
    }
    return kept;
}

}  // namespace xrcheck
