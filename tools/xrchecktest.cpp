// The OpenXR runtime's and API layers' check (src/xrcheck.h, src/xrcheck.cpp) without a headset or a VR runtime: made-up manifests and
// the fixture DLLs built beside this program (tools/xrchecktest_fixtures.cpp), in a folder of its own under %TEMP%, removed after.
//   x1  a runtime's manifest read by the loader's rules: SteamVR's, VDXR's and Meta's as they are on disk, a byte-order mark and comments,
//       and the broken ones (single backslashes, no runtime, no library_path, another file_format_version)
//   x2  an implicit API layer's manifest: on, no disable_environment, its enable_environment not set, its disable_environment set (off in
//       this game), an api_version the loader doesn't take
//   x3  where the loader looks for a library: beside the manifest, absolute, a name alone
//   x4  a program file's header: 32-bit, 64-bit (Windows' own, through Sysnative), not a program; the DLLs it names
//   x5  CheckRuntime without a test load: the manifest missing, held by another program, not JSON; its library missing, 64-bit, not a
//       program file; and a good one
//   x6  ... with a test load: a DLL it needs missing (error 126, the missing ones named; a Visual C++ runtime's name: the Redistributable
//       for x86 named, with its link), with them beside it (it loads), its start-up refusing (error 1114), one in this program already
//   x7  implicit layers: a 64-bit layer the loader would load found, its words and what to do; turned off by its own disable_environment
//       (the loader then passes it over); a layer whose library isn't there passed over
//   x8  the manifest the loader takes: XR_RUNTIME_JSON (a relative one made absolute), else the registry's 32-bit active runtime
//   x9  the loader's lines kept for the mod's log, and not
//   x10 the real OpenXR loader (1.1.38, as linked into the mod), in a child process each (never elevated: an elevated one would take the
//       PC's own runtime, so SKIP), every implicit layer of this PC turned off in it, its std::cout and std::cerr caught (CaptureLoader):
//       a runtime whose library is missing, 64-bit or needs a missing DLL gives -51 and the loader's own line with Windows' error; a
//       runtime that loads with a 64-bit API layer gives -32, the runtime said loaded and the layer said skipped with error 193 (what
//       -32 means: Luca72's report, 2026-12-03); with no layer the runtime's own refusal (-2)
//   x11 the mod's wiring read from src\xr_runtime.cpp (from the project's folder or a worktree; SKIP elsewhere): the check, the loader's lines, the
//       fallbacks (VDXR to SteamVR's runtime once, a layer that can't load turned off)
//   x12 an IMPLICIT 64-bit layer with the real loader, registered for a child alone (its HKEY_LOCAL_MACHINE and HKEY_CURRENT_USER pointed at a private
//       key under HKEY_CURRENT_USER\Software\BF3VR_xrchecktest_<process>, removed after: no other program reads it): -32; with the mod's way first
//       (checked, turned off by its own switch) the loader passes it over and reaches the runtime
//   x13 the VDXR fallback's way with the real loader: VDXR's manifest that can't load (-51), XR_RUNTIME_JSON pointed at another runtime in the same
//       process, the next start takes it
//   x14 a runtime that loads and answers -51 itself (not ready yet), with the real loader: told from the loader's own -51 by its lines
//       (xrcheck::LoaderCouldntLoadRuntime), so the mod neither falls back from VDXR nor test-loads a runtime on it
// Usage: xrchecktest. The exit code is the number of failed checks.
#include <windows.h>

#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <string>
#include <vector>

#include <openxr/openxr.h>

#include "../src/xrcheck.h"

namespace {

int g_failed = 0, g_counted = 0;

void Report(const char* id, const char* what, bool pass, const char* format, ...) {
    char numbers[4096];
    va_list args;
    va_start(args, format);
    std::vsnprintf(numbers, sizeof(numbers), format, args);
    va_end(args);
    std::printf("%-5s %-5s %s | %s\n", id, pass ? "PASS" : "FAIL", what, numbers);
    std::fflush(stdout);
    ++g_counted;
    g_failed += !pass;
}

void Skip(const char* id, const char* what, const char* why) {
    std::printf("%-5s SKIP  %s | %s\n", id, what, why);
    std::fflush(stdout);
}

bool Has(const std::string& text, const char* part) { return text.find(part) != std::string::npos; }

void Write(const std::wstring& path, const std::string& text) {
    std::ofstream f(path, std::ios::binary);
    f << text;
}

bool There(const std::wstring& path) { return GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES; }

std::wstring Here() {
    wchar_t path[MAX_PATH];
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    std::wstring p = path;
    return p.substr(0, p.find_last_of(L'\\'));
}

// A path as a JSON string's inside: UTF-8, each backslash doubled.
std::string Json(const std::wstring& path) {
    std::string s;
    for (char c : xrcheck::Utf8(path)) {
        if (c == '\\')
            s += "\\\\";
        else
            s += c;
    }
    return s;
}

std::string RuntimeJson(const std::string& library) {
    return "{\n  \"file_format_version\": \"1.0.0\",\n  \"runtime\": {\n    \"name\": \"xrchecktest\",\n    \"library_path\": \"" + library +
           "\"\n  }\n}\n";
}

std::string LayerJson(const std::string& name, const std::string& library, const std::string& extra) {
    return "{\n  \"file_format_version\": \"1.0.0\",\n  \"api_layer\": {\n    \"name\": \"" + name + "\",\n    \"library_path\": \"" + library +
           "\",\n    \"api_version\": \"1.0\",\n    \"implementation_version\": \"1\",\n    \"description\": \"xrchecktest\"" + extra +
           "\n  }\n}\n";
}

// ---- the child: the real loader, once, in a process of its own ----

int Child(const std::wstring& dir, const std::wstring& manifest, const std::wstring& layerDir, const std::wstring& layerName) {
    if (xrcheck::Elevated())
        return 77;  // (elevated, the loader would take the PC's own runtime, not the made-up one)
    SetEnvironmentVariableW(L"XR_LOADER_DEBUG", L"all");
    SetEnvironmentVariableW(L"XR_RUNTIME_JSON", manifest.c_str());
    SetEnvironmentVariableW(L"XR_API_LAYER_PATH", layerDir.empty() ? nullptr : layerDir.c_str());
    SetEnvironmentVariableW(L"XR_ENABLE_API_LAYERS", layerName.empty() ? nullptr : layerName.c_str());
    // (Every implicit layer of this PC off in this process: none is loaded into the test.)
    for (const xrcheck::Layer& l : xrcheck::ImplicitLayers())
        xrcheck::TurnOff(l);
    const bool caught = xrcheck::CaptureLoader(dir + L"\\loader.log");
    XrInstanceCreateInfo ci{XR_TYPE_INSTANCE_CREATE_INFO};
    strcpy_s(ci.applicationInfo.applicationName, "xrchecktest");
    strcpy_s(ci.applicationInfo.engineName, "xrchecktest");
    ci.applicationInfo.apiVersion = XR_API_VERSION_1_0;
    XrInstance instance = XR_NULL_HANDLE;
    const XrResult result = xrCreateInstance(&ci, &instance);
    if (XR_SUCCEEDED(result))
        xrDestroyInstance(instance);
    char text[64];
    std::snprintf(text, sizeof(text), "%d %d\n", static_cast<int>(result), caught ? 1 : 0);
    Write(dir + L"\\result.txt", text);
    return 0;
}

XrResult CreateOnce() {
    XrInstanceCreateInfo ci{XR_TYPE_INSTANCE_CREATE_INFO};
    strcpy_s(ci.applicationInfo.applicationName, "xrchecktest");
    strcpy_s(ci.applicationInfo.engineName, "xrchecktest");
    ci.applicationInfo.apiVersion = XR_API_VERSION_1_0;
    XrInstance instance = XR_NULL_HANDLE;
    const XrResult result = xrCreateInstance(&ci, &instance);
    if (XR_SUCCEEDED(result))
        xrDestroyInstance(instance);
    return result;
}

// The private registry key a child's own HKEY_LOCAL_MACHINE and HKEY_CURRENT_USER are pointed at (RegOverridePredefKey: that process alone),
// so an implicit layer can be registered for the loader without touching what any other program reads. Removed by the parent after.
std::wstring ScratchKey(DWORD pid) { return L"Software\\BF3VR_xrchecktest_" + std::to_wstring(pid); }

// --implicit: the loader with an implicit API layer registered (in the private key only); turnOff: the mod's own way first, every implicit layer
// checked and the ones that can't load turned off by their own switch (xrcheck::CheckLayer, TurnOff), as xr_runtime.cpp does.
int ChildImplicit(const std::wstring& dir, const std::wstring& manifest, const std::wstring& layer, bool turnOff) {
    if (xrcheck::Elevated())
        return 77;
    HKEY scratch = nullptr, machine = nullptr, user = nullptr, implicit = nullptr;
    const std::wstring key = ScratchKey(GetCurrentProcessId());
    if (RegCreateKeyExW(HKEY_CURRENT_USER, key.c_str(), 0, nullptr, 0, KEY_ALL_ACCESS, nullptr, &scratch, nullptr) != ERROR_SUCCESS ||
        RegCreateKeyExW(scratch, L"machine", 0, nullptr, 0, KEY_ALL_ACCESS, nullptr, &machine, nullptr) != ERROR_SUCCESS ||
        RegCreateKeyExW(scratch, L"user", 0, nullptr, 0, KEY_ALL_ACCESS, nullptr, &user, nullptr) != ERROR_SUCCESS ||
        RegOverridePredefKey(HKEY_LOCAL_MACHINE, machine) != ERROR_SUCCESS || RegOverridePredefKey(HKEY_CURRENT_USER, user) != ERROR_SUCCESS)
        return 78;
    const DWORD on = 0;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, L"SOFTWARE\\Khronos\\OpenXR\\1\\ApiLayers\\Implicit", 0, nullptr, 0, KEY_ALL_ACCESS, nullptr, &implicit,
                        nullptr) != ERROR_SUCCESS ||
        RegSetValueExW(implicit, layer.c_str(), 0, REG_DWORD, reinterpret_cast<const BYTE*>(&on), sizeof(on)) != ERROR_SUCCESS)
        return 79;
    RegCloseKey(implicit);
    SetEnvironmentVariableW(L"XR_LOADER_DEBUG", L"all");
    SetEnvironmentVariableW(L"XR_RUNTIME_JSON", manifest.c_str());
    SetEnvironmentVariableW(L"XR_API_LAYER_PATH", nullptr);
    SetEnvironmentVariableW(L"XR_ENABLE_API_LAYERS", nullptr);
    int seen = 0, off = 0;
    for (const xrcheck::Layer& l : xrcheck::ImplicitLayers()) {
        ++seen;
        if (turnOff && l.loads && !xrcheck::CheckLayer(l, false).ok)
            off += xrcheck::TurnOff(l) ? 1 : 0;
    }
    const bool caught = xrcheck::CaptureLoader(dir + L"\\loader.log");
    const XrResult result = CreateOnce();
    RegOverridePredefKey(HKEY_LOCAL_MACHINE, nullptr);
    RegOverridePredefKey(HKEY_CURRENT_USER, nullptr);
    RegCloseKey(machine);
    RegCloseKey(user);
    RegCloseKey(scratch);
    char text[96];
    std::snprintf(text, sizeof(text), "%d %d %d %d\n", static_cast<int>(result), caught ? 1 : 0, seen, off);
    Write(dir + L"\\result.txt", text);
    return 0;
}

// --switch: a start on one runtime that fails, then XR_RUNTIME_JSON pointed at another and a start again in the same process (as the VDXR
// start falls back to SteamVR's runtime): the loader reads the variable again.
int ChildSwitch(const std::wstring& dir, const std::wstring& first, const std::wstring& second) {
    if (xrcheck::Elevated())
        return 77;
    SetEnvironmentVariableW(L"XR_LOADER_DEBUG", L"all");
    SetEnvironmentVariableW(L"XR_RUNTIME_JSON", first.c_str());
    SetEnvironmentVariableW(L"XR_API_LAYER_PATH", nullptr);
    SetEnvironmentVariableW(L"XR_ENABLE_API_LAYERS", nullptr);
    for (const xrcheck::Layer& l : xrcheck::ImplicitLayers())
        xrcheck::TurnOff(l);
    const bool caught = xrcheck::CaptureLoader(dir + L"\\loader.log");
    const XrResult one = CreateOnce();
    SetEnvironmentVariableW(L"XR_RUNTIME_JSON", second.c_str());
    const XrResult two = CreateOnce();
    char text[96];
    std::snprintf(text, sizeof(text), "%d %d %d\n", static_cast<int>(one), caught ? 1 : 0, static_cast<int>(two));
    Write(dir + L"\\result.txt", text);
    return 0;
}

struct Ran {
    int code = -1000;     // xrCreateInstance's result (-1000: none)
    bool caught = false;  // CaptureLoader made its file
    bool skipped = false;
    int more[2] = {-1000, -1000};    // --implicit: the layers seen and turned off; --switch: the second start's result
    DWORD exit = 0;
    std::vector<std::string> lines;  // the loader's lines kept (LoaderLineKept)
    std::string all;                 // the whole file
};

// A child run with these arguments after the program's name ("--loader ..."), its results read back.
Ran RunMode(const std::wstring& self, const std::wstring& dir, const std::wstring& arguments) {
    Ran r;
    DeleteFileW((dir + L"\\result.txt").c_str());
    DeleteFileW((dir + L"\\loader.log").c_str());
    std::wstring line = L"\"" + self + L"\" " + arguments;
    STARTUPINFOW si{sizeof(si)};
    PROCESS_INFORMATION pi{};
    std::vector<wchar_t> buffer(line.begin(), line.end());
    buffer.push_back(0);
    // (Detached: no console, so no standard output or error at all, as in the game: the capture must give the loader's streams a place itself.)
    if (!CreateProcessW(self.c_str(), buffer.data(), nullptr, nullptr, FALSE, DETACHED_PROCESS, nullptr, dir.c_str(), &si, &pi))
        return r;
    if (WaitForSingleObject(pi.hProcess, 60000) != WAIT_OBJECT_0)
        TerminateProcess(pi.hProcess, 1);
    GetExitCodeProcess(pi.hProcess, &r.exit);
    RegDeleteTreeW(HKEY_CURRENT_USER, ScratchKey(pi.dwProcessId).c_str());  // (--implicit's private key, whatever became of the child)
    RegDeleteKeyW(HKEY_CURRENT_USER, ScratchKey(pi.dwProcessId).c_str());
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    if (r.exit == 77) {
        r.skipped = true;
        return r;
    }
    std::ifstream f(dir + L"\\result.txt");
    int caught = 0;
    f >> r.code >> caught >> r.more[0] >> r.more[1];
    r.caught = caught != 0;
    std::ifstream log(dir + L"\\loader.log", std::ios::binary);
    r.all.assign(std::istreambuf_iterator<char>(log), std::istreambuf_iterator<char>());
    for (size_t from = 0; from < r.all.size();) {
        size_t end = r.all.find('\n', from);
        if (end == std::string::npos)
            end = r.all.size();
        std::string one = r.all.substr(from, end - from);
        while (!one.empty() && one.back() == '\r')
            one.pop_back();
        if (xrcheck::LoaderLineKept(one))
            r.lines.push_back(one);
        from = end + 1;
    }
    return r;
}

Ran RunChild(const std::wstring& self, const std::wstring& dir, const std::wstring& manifest, const std::wstring& layerDir = L"",
             const std::wstring& layerName = L"") {
    return RunMode(self, dir, L"--loader \"" + dir + L"\" \"" + manifest + L"\" \"" + layerDir + L"\" \"" + layerName + L"\"");
}

std::string Joined(const std::vector<std::string>& lines, size_t most = 12) {
    std::string s;
    for (size_t i = 0; i < lines.size() && i < most; ++i)
        s += (i ? " || " : "") + lines[i];
    return s.size() > 1800 ? s.substr(0, 1800) + "..." : s;
}

bool AnyLine(const std::vector<std::string>& lines, const char* a, const char* b = nullptr) {
    for (const std::string& l : lines)
        if (Has(l, a) && (!b || Has(l, b)))
            return true;
    return false;
}

// The folder and all in it removed.
void Remove(const std::wstring& dir) {
    WIN32_FIND_DATAW d{};
    std::vector<std::wstring> stack{dir}, folders;
    while (!stack.empty()) {
        const std::wstring f = stack.back();
        stack.pop_back();
        folders.push_back(f);
        const HANDLE h = FindFirstFileW((f + L"\\*").c_str(), &d);
        if (h == INVALID_HANDLE_VALUE)
            continue;
        do {
            if (!wcscmp(d.cFileName, L".") || !wcscmp(d.cFileName, L".."))
                continue;
            const std::wstring p = f + L"\\" + d.cFileName;
            if (d.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
                stack.push_back(p);
            else
                DeleteFileW(p.c_str());
        } while (FindNextFileW(h, &d));
        FindClose(h);
    }
    for (size_t i = folders.size(); i-- > 0;)
        RemoveDirectoryW(folders[i].c_str());
}

int Checks(const std::wstring& dir, const std::wstring& here);

// x11: the mod's own wiring, read from src\xr_runtime.cpp of the folder this runs from (the project's or a worktree's): the loader's std::cout
// and std::cerr caught before its first call, the check made once before the loader's first start, the loader's lines and the after-check
// after every xrCreateInstance. SKIP from a folder without the sources.
bool Wiring() {
    std::ifstream f("src\\xr_runtime.cpp", std::ios::binary);
    if (!f) {
        Skip("x11", "the mod's wiring of the check (src\\xr_runtime.cpp)", "no src\\xr_runtime.cpp here: run from the project's folder or a worktree");
        return true;
    }
    const std::string s((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
    if (s.find("void CheckBeforeLoader()") == std::string::npos) {
        // (Sources older than this test: the project's own before the check is merged in.)
        Skip("x11", "the mod's wiring of the check (src\\xr_runtime.cpp)", "the source here is older than this test (no CheckBeforeLoader)");
        return true;
    }
    const size_t capture = s.find("xrcheck::CaptureLoader(path)"), debug = s.find("SetEnvironmentVariableA(\"XR_LOADER_DEBUG\", \"all\")", capture);
    const size_t prefer = s.find("        PreferSteamVr();"), before = s.find("        CheckBeforeLoader();", prefer);
    const size_t after = s.find("AfterLoader(made);"), made = after == std::string::npos ? after : s.rfind("xrCreateInstance(&ci, &g_instance);", after);
    // The fallbacks: VDXR to SteamVR's runtime once (before the first start on the check's reason, after a -51 on the loader's), the hints back to
    // SteamVR's; a layer that can't load turned off by its own switch.
    const bool vdxr = s.find("FallBackFromVdxr(f.what);") != std::string::npos && [&] {  // (the fallback after a start only under the loader's own failure: "if (loaderFailed)" just before it)
                          const size_t fall = s.find("FallBackFromVdxr(unavailable);");
                          const size_t cond = fall == std::string::npos ? fall : s.rfind("if (loaderFailed)", fall);
                          return cond != std::string::npos && fall - cond < 40;
                      }() &&
                      s.find("xrcheck::LoaderCouldntLoadRuntime(lines)") != std::string::npos &&
                      s.find("SetEnvironmentVariableW(L\"XR_RUNTIME_JSON\", steamVr.c_str());") != std::string::npos &&
                      s.find("launchreport::Vdxr(false);") != std::string::npos && s.find("g_vdxrFellBack = true;") != std::string::npos;
    const bool layers = s.find("xrcheck::TurnOff(layer)") != std::string::npos && s.find("const bool off = TurnLayerOff(layer);") != std::string::npos;
    const bool pass = capture != std::string::npos && debug != std::string::npos && prefer != std::string::npos && before != std::string::npos &&
                      before - prefer < 120 && made != std::string::npos && after != std::string::npos && after - made < 900 && vdxr && layers;
    Report("x11", "the mod's wiring (src\\xr_runtime.cpp): the loader's words caught with XR_LOADER_DEBUG=all, the check after PreferSteamVr, AfterLoader after xrCreateInstance, the fallbacks",
           pass, "capture %d, debug %d, check %d (%zu after PreferSteamVr), after-loader %d (%zu after the last xrCreateInstance), VDXR to SteamVR once %d, layers turned off %d",
           capture != std::string::npos, debug != std::string::npos, before != std::string::npos, before - prefer, after != std::string::npos, after - made,
           vdxr, layers);
    return pass;
}

}  // namespace

// The checks run from a copy of this program in a folder of its own under %TEMP%, that folder its current one: Windows looks for a DLL's
// own needs beside the program and in the current folder first, and build\ (beside this program) holds the fixtures a test DLL needs, so
// a missing one would be found there.
int wmain(int argc, wchar_t** argv) {
    if (argc >= 6 && !wcscmp(argv[1], L"--loader"))
        return Child(argv[2], argv[3], argv[4], argv[5]);
    if (argc >= 6 && !wcscmp(argv[1], L"--implicit"))
        return ChildImplicit(argv[2], argv[3], argv[4], !wcscmp(argv[5], L"1"));
    if (argc >= 5 && !wcscmp(argv[1], L"--switch"))
        return ChildSwitch(argv[2], argv[3], argv[4]);
    if (argc >= 4 && !wcscmp(argv[1], L"--in"))
        return Checks(argv[2], argv[3]);
    const int wiring = Wiring() ? 0 : 1;
    wchar_t selfPath[MAX_PATH];
    GetModuleFileNameW(nullptr, selfPath, MAX_PATH);
    wchar_t temp[MAX_PATH];
    GetTempPathW(MAX_PATH, temp);
    const std::wstring dir = std::wstring(temp) + L"xrchecktest_" + std::to_wstring(GetCurrentProcessId());
    CreateDirectoryW(dir.c_str(), nullptr);
    const std::wstring copy = dir + L"\\xrchecktest.exe";
    if (!CopyFileW(selfPath, copy.c_str(), FALSE)) {
        std::printf("x0    FAIL  a copy of this program in %ls | not made (error %lu)\n1 of 1 checks failed\n", dir.c_str(), GetLastError());
        return 1;
    }
    std::wstring line = L"\"" + copy + L"\" --in \"" + dir + L"\" \"" + Here() + L"\"";
    std::vector<wchar_t> buffer(line.begin(), line.end());
    buffer.push_back(0);
    STARTUPINFOW si{sizeof(si)};
    si.dwFlags = STARTF_USESTDHANDLES;
    si.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
    si.hStdOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    si.hStdError = GetStdHandle(STD_ERROR_HANDLE);
    for (HANDLE h : {si.hStdOutput, si.hStdError})
        if (h && h != INVALID_HANDLE_VALUE)
            SetHandleInformation(h, HANDLE_FLAG_INHERIT, HANDLE_FLAG_INHERIT);
    std::fflush(stdout);
    PROCESS_INFORMATION pi{};
    DWORD code = 1;
    if (CreateProcessW(copy.c_str(), buffer.data(), nullptr, nullptr, TRUE, 0, nullptr, dir.c_str(), &si, &pi)) {
        WaitForSingleObject(pi.hProcess, 600000);
        GetExitCodeProcess(pi.hProcess, &code);
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
    } else {
        std::printf("x0    FAIL  the checks' copy of this program | not started (error %lu)\n1 of 1 checks failed\n", GetLastError());
    }
    Remove(dir);
    if (wiring)
        std::printf("(and x11 above failed: %d more)\n", wiring);
    return static_cast<int>(code) + wiring;
}

namespace {

int Checks(const std::wstring& dir, const std::wstring& here) {
    using namespace xrcheck;
    const std::wstring self = dir + L"\\xrchecktest.exe";  // (this copy: the loader's children run it too)

    // x1: runtime manifests.
    {
        const char* steamvr = "{\n\t\"file_format_version\" : \"1.0.0\",\n\t\"runtime\" : \n\t{\n\t\t\"library_path\" : \"bin\\\\vrclient.dll\",\n\t\t\"name\": \"SteamVR\",\n\t\t\"VALVE_runtime_is_steamvr\" : true\n\t}\n}\n";
        const char* vdxr = "{\"file_format_version\":\"1.0.0\",\"runtime\":{\"name\":\"VirtualDesktopXR\",\"library_path\":\".\\\\virtualdesktop-openxr-32.dll\"}}";
        const char* meta = "{\n    \"file_format_version\": \"1.0.0\",\n    \"runtime\":\n    {\n        \"name\": \"Oculus OpenXR\",\n        \"library_path\": \".\\\\LibOVRRTImpl32_1.dll\"\n    }\n}\n";
        const std::string bom = "\xEF\xBB\xBF// made by hand\n{ /* the runtime */ \"file_format_version\": \"1.0.0\", \"runtime\": { \"library_path\": \"x.dll\" } } trailing";
        const Manifest a = RuntimeManifest(steamvr), b = RuntimeManifest(vdxr), c = RuntimeManifest(meta), d = RuntimeManifest(bom);
        const Manifest e = RuntimeManifest("{\"file_format_version\":\"1.0.0\",\"runtime\":{\"library_path\":\"C:\\Program Files\\x.dll\"}}");
        const Manifest f = RuntimeManifest("{\"file_format_version\":\"1.0.0\"}");
        const Manifest g = RuntimeManifest("{\"file_format_version\":\"1.0.0\",\"runtime\":{\"name\":\"x\"}}");
        const Manifest h = RuntimeManifest("{\"file_format_version\":\"1.0.1\",\"runtime\":{\"library_path\":\"x.dll\"}}");
        const Manifest i = RuntimeManifest("{\"file_format_version\":\"1.0.0\",\"runtime\":{\"library_path\":5}}");
        const bool good = a.valid && a.libraryPath == "bin\\vrclient.dll" && a.name == "SteamVR" && b.valid &&
                          b.libraryPath == ".\\virtualdesktop-openxr-32.dll" && c.valid && c.libraryPath == ".\\LibOVRRTImpl32_1.dll" && d.valid &&
                          d.libraryPath == "x.dll";
        const bool bad = !e.valid && Has(e.problem, "isn't valid JSON") && Has(e.problem, "backslash") && !f.valid && Has(f.problem, "no \"runtime\"") &&
                         !g.valid && Has(g.problem, "library_path") && !h.valid && Has(h.problem, "1.0.1") && !i.valid;
        Report("x1", "runtime manifests read as the loader reads them (SteamVR's, VDXR's, Meta's, a BOM and comments; the broken ones refused)",
               good && bad, "SteamVR %d %s, VDXR %d, Meta %d, BOM %d | single backslashes: %s | no runtime: %s | no library_path: %s | 1.0.1: %s | a number: %d",
               a.valid, a.libraryPath.c_str(), b.valid, c.valid, d.valid, e.problem.c_str(), f.problem.c_str(), g.problem.c_str(), h.problem.c_str(), i.valid);
    }

    // x2: implicit layers' manifests.
    {
        auto none = [](const std::string&) { return false; };
        auto set = [](const std::string& n) { return n == "DISABLE_XRCHECKTEST" || n == "ENABLE_XRCHECKTEST"; };
        const Manifest on = LayerManifest(LayerJson("XR_APILAYER_test", ".\\\\a.dll",",\"disable_environment\":\"DISABLE_XRCHECKTEST\""), true, none);
        const Manifest noDisable = LayerManifest(LayerJson("XR_APILAYER_test", ".\\\\a.dll",""), true, none);
        const Manifest noEnable = LayerManifest(LayerJson("XR_APILAYER_test", ".\\\\a.dll",",\"disable_environment\":\"D\",\"enable_environment\":\"ENABLE_XRCHECKTEST\""), true, none);
        const Manifest enabled = LayerManifest(LayerJson("XR_APILAYER_test", ".\\\\a.dll",",\"disable_environment\":\"D\",\"enable_environment\":\"ENABLE_XRCHECKTEST\""), true, set);
        const Manifest off = LayerManifest(LayerJson("XR_APILAYER_test", ".\\\\a.dll",",\"disable_environment\":\"DISABLE_XRCHECKTEST\""), true, set);
        std::string v2 = LayerJson("XR_APILAYER_test", ".\\\\a.dll",",\"disable_environment\":\"D\"");
        v2.replace(v2.find("\"1.0\""), 5, "\"2.0\"");
        const Manifest version = LayerManifest(v2, true, none);
        Report("x2", "implicit layers' manifests: on; passed over without disable_environment, with enable_environment unset, turned off, a 2.0 api_version",
               on.valid && on.disableEnv == "DISABLE_XRCHECKTEST" && !noDisable.valid && noDisable.skippedQuietly && !noEnable.valid &&
                   enabled.valid && !off.valid && Has(off.problem, "turned off in this game") && !version.valid && version.skippedQuietly,
               "on %d (%s) | no disable_environment: %s | enable unset: %s | enable set %d | off: %s | 2.0: %s", on.valid, on.disableEnv.c_str(),
               noDisable.problem.c_str(), noEnable.problem.c_str(), enabled.valid, off.problem.c_str(), version.problem.c_str());
    }

    // x3: where the library is looked for.
    {
        const Library a = ResolveLibrary(L"C:\\Steam\\SteamVR\\steamxr_win32.json", L"bin\\vrclient.dll");
        const Library b = ResolveLibrary(L"C:\\VD\\OpenXR\\virtualdesktop-openxr-32.json", L".\\virtualdesktop-openxr-32.dll");
        const Library c = ResolveLibrary(L"C:\\x\\m.json", L"D:\\y\\z.dll");
        const Library d = ResolveLibrary(L"C:\\x\\m.json", L"z.dll");
        Report("x3", "the library's place: beside the manifest, absolute, a name alone",
               a.path == L"C:\\Steam\\SteamVR\\bin\\vrclient.dll" && !a.bareName && b.path == L"C:\\VD\\OpenXR\\.\\virtualdesktop-openxr-32.dll" &&
                   c.path == L"D:\\y\\z.dll" && d.bareName && d.path == L"z.dll",
               "%s | %s | %s | %s (bare %d)", Utf8(a.path).c_str(), Utf8(b.path).c_str(), Utf8(c.path).c_str(), Utf8(d.path).c_str(), d.bareName);
    }

    // The fixtures, copied into the test's folder.
    const std::wstring needs = here + L"\\xrchecktest_needs.dll", dep = here + L"\\xrchecktest_dep.dll", depVc = here + L"\\msvcp140_xrchecktest.dll",
                       initFails = here + L"\\xrchecktest_initfails.dll", fake = here + L"\\xrchecktest_runtime.dll";
    const bool fixtures = There(needs) && There(dep) && There(depVc) && There(initFails) && There(fake);
    wchar_t windows[MAX_PATH] = {};
    GetWindowsDirectoryW(windows, MAX_PATH);
    const std::wstring native64 = std::wstring(windows) + L"\\Sysnative\\version.dll";
    const bool have64 = There(native64);
    const std::wstring lib64 = dir + L"\\lib64.dll", notProgram = dir + L"\\notaprogram.dll";
    if (have64)
        CopyFileW(native64.c_str(), lib64.c_str(), FALSE);
    Write(notProgram, "this is no program file, only some text where a DLL should be\n");

    // x4: program files' headers.
    {
        std::vector<unsigned char> a, b, c;
        auto read = [](const std::wstring& p, std::vector<unsigned char>& out) {
            std::ifstream f(p, std::ios::binary);
            out.assign(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
        };
        read(needs, a);
        if (have64)
            read(lib64, b);
        read(notProgram, c);
        const Pe pa = ReadPe(a.data(), a.size(), true), pb = ReadPe(b.data(), b.size(), false), pc = ReadPe(c.data(), c.size(), false);
        bool namesBoth = false, namesDep = false;
        for (const std::string& n : pa.imports) {
            namesDep |= _stricmp(n.c_str(), "xrchecktest_dep.dll") == 0;
            namesBoth |= _stricmp(n.c_str(), "msvcp140_xrchecktest.dll") == 0;
        }
        if (!fixtures)
            Skip("x4", "program files' headers", "the fixture DLLs aren't beside this program (build it)");
        else
            Report("x4", "program files' headers: 32-bit, 64-bit (Sysnative's), not a program; the DLLs one names",
                   pa.program && pa.machine == kMachineX86 && namesDep && namesBoth && (!have64 || (pb.program && pb.machine == kMachineX64)) &&
                       !pc.program,
                   "needs: program %d machine %04X, names %zu DLLs (dep %d, the VC-named %d) | Sysnative's: %s%04X | text: program %d", pa.program,
                   pa.machine, pa.imports.size(), namesDep, namesBoth, have64 ? "" : "(none) ", pb.machine, pc.program);
    }

    // x5: CheckRuntime without a test load.
    {
        const std::wstring m = dir + L"\\x5";
        CreateDirectoryW(m.c_str(), nullptr);
        const Finding missing = CheckRuntime(m + L"\\nothere.json", false);
        Write(m + L"\\held.json", RuntimeJson("held.dll"));
        const HANDLE held = CreateFileW((m + L"\\held.json").c_str(), GENERIC_READ, 0, nullptr, OPEN_EXISTING, 0, nullptr);
        const Finding locked = CheckRuntime(m + L"\\held.json", false);
        if (held != INVALID_HANDLE_VALUE)
            CloseHandle(held);
        Write(m + L"\\bad.json", "{\"file_format_version\":\"1.0.0\",\"runtime\":{\"library_path\":\"C:\\Program Files\\x.dll\"}}");
        const Finding bad = CheckRuntime(m + L"\\bad.json", false);
        Write(m + L"\\nolib.json", RuntimeJson(".\\\\gone.dll"));
        const Finding nolib = CheckRuntime(m + L"\\nolib.json", false);
        Write(m + L"\\sixtyfour.json", RuntimeJson(Json(lib64)));
        const Finding sixtyfour = have64 ? CheckRuntime(m + L"\\sixtyfour.json", false) : Finding{};
        Write(m + L"\\text.json", RuntimeJson(Json(notProgram)));
        const Finding text = CheckRuntime(m + L"\\text.json", false);
        CopyFileW(dep.c_str(), (m + L"\\good32.dll").c_str(), FALSE);
        Write(m + L"\\good.json", RuntimeJson(".\\\\good32.dll"));
        const Finding good = CheckRuntime(m + L"\\good.json", false);
        const bool pass = !missing.ok && Has(missing.what, "is missing") && !missing.todo.empty() && !locked.ok && Has(locked.what, "can't be read") &&
                          Has(locked.what, "error 32") && !bad.ok && Has(bad.what, "isn't valid JSON") && !nolib.ok && Has(nolib.what, "gone.dll is missing") &&
                          (!have64 || (!sixtyfour.ok && Has(sixtyfour.what, "64-bit (x64)") && Has(sixtyfour.what, "needs a 32-bit one"))) && !text.ok &&
                          Has(text.what, "isn't a program file") && good.ok && Has(good.what, "32-bit") && !good.loadTested && fixtures;
        Report("x5", "CheckRuntime, no test load: the manifest missing, held, not JSON; its library missing, 64-bit, not a program; a good one", pass,
               "%s || %s || %s || %s || %s || %s || good %d: %s", missing.what.c_str(), locked.what.c_str(), bad.what.c_str(), nolib.what.c_str(),
               have64 ? sixtyfour.what.c_str() : "(no Sysnative: the 64-bit one not tried)", text.what.c_str(), good.ok, good.what.c_str());
    }

    // x6: CheckRuntime with a test load.
    if (!fixtures) {
        Skip("x6", "CheckRuntime with a test load", "the fixture DLLs aren't beside this program (build it)");
    } else {
        const std::wstring m = dir + L"\\x6";
        CreateDirectoryW(m.c_str(), nullptr);
        CopyFileW(needs.c_str(), (m + L"\\needs.dll").c_str(), FALSE);
        Write(m + L"\\needs.json", RuntimeJson(".\\\\needs.dll"));
        const Finding both = CheckRuntime(m + L"\\needs.json", true);
        CopyFileW(depVc.c_str(), (m + L"\\msvcp140_xrchecktest.dll").c_str(), FALSE);
        const Finding one = CheckRuntime(m + L"\\needs.json", true);
        CopyFileW(dep.c_str(), (m + L"\\xrchecktest_dep.dll").c_str(), FALSE);
        const Finding loads = CheckRuntime(m + L"\\needs.json", true);
        CopyFileW(initFails.c_str(), (m + L"\\initfails.dll").c_str(), FALSE);
        Write(m + L"\\initfails.json", RuntimeJson(".\\\\initfails.dll"));
        const Finding refuses = CheckRuntime(m + L"\\initfails.json", true);
        wchar_t system[MAX_PATH] = {};
        GetSystemDirectoryW(system, MAX_PATH);
        Write(m + L"\\kernel.json", RuntimeJson(Json(std::wstring(system) + L"\\kernel32.dll")));
        const Finding already = CheckRuntime(m + L"\\kernel.json", true);
        const bool twoNamed = both.missing.size() == 2;
        const bool pass = !both.ok && both.loadTested && both.loadError == 126 && twoNamed && Has(both.what, "a file it needs is missing") &&
                          Has(both.todo, "Visual C++ Redistributable for x86") && Has(both.todo, "https://aka.ms/vs/17/release/vc_redist.x86.exe") &&
                          !one.ok && one.loadError == 126 && one.missing.size() == 1 && one.missing[0] == "xrchecktest_dep.dll" &&
                          !Has(one.todo, "Visual C++") && loads.ok && loads.loadTested &&
                          loads.loadError == 0 && Has(loads.what, "loads (a test load, freed at once)") && !GetModuleHandleW((m + L"\\needs.dll").c_str()) &&
                          !refuses.ok && refuses.loadError == 1114 && Has(refuses.what, "its own start-up failed") && already.ok &&
                          Has(already.what, "loaded in the game already");
        Report("x6", "CheckRuntime with a test load: DLLs it needs missing (126, named; the VC++ Redistributable x86), with them it loads and is freed, its start-up refusing (1114), one loaded already",
               pass, "%s [todo: %s] || %s [todo: %s] || %s || %s || %s", both.what.c_str(), both.todo.c_str(), one.what.c_str(), one.todo.c_str(),
               loads.what.c_str(), refuses.what.c_str(), already.what.c_str());
    }

    // x7: implicit layers.
    {
        const std::wstring m = dir + L"\\x7";
        CreateDirectoryW(m.c_str(), nullptr);
        if (have64)
            CopyFileW(lib64.c_str(), (m + L"\\layer64.dll").c_str(), FALSE);
        Write(m + L"\\broken.json", LayerJson("XR_APILAYER_XRCHECKTEST_broken", ".\\\\layer64.dll", ",\"disable_environment\":\"DISABLE_XR_APILAYER_XRCHECKTEST_broken\""));
        Write(m + L"\\gone.json", LayerJson("XR_APILAYER_XRCHECKTEST_gone", ".\\\\gone.dll", ",\"disable_environment\":\"DISABLE_XR_APILAYER_XRCHECKTEST_gone\""));
        SetEnvironmentVariableW(L"DISABLE_XR_APILAYER_XRCHECKTEST_broken", nullptr);
        const Layer broken = LayerFrom(m + L"\\broken.json", true);
        const Finding f = CheckLayer(broken, false);
        const bool turned = TurnOff(broken);
        const Layer after = LayerFrom(m + L"\\broken.json", true);
        const Layer gone = LayerFrom(m + L"\\gone.json", false);
        SetEnvironmentVariableW(L"DISABLE_XR_APILAYER_XRCHECKTEST_broken", nullptr);
        if (!have64)
            Skip("x7", "implicit layers", "no Sysnative (a 64-bit DLL to try isn't to be had)");
        else
            Report("x7", "implicit layers: a 64-bit one found with its words and what to do, turned off by its own disable_environment, one with no library passed over",
                   broken.loads && f.name == "XR_APILAYER_XRCHECKTEST_broken" && !f.ok && Has(f.what, "64-bit (x64)") && Has(f.todo, "update or uninstall the program") &&
                       turned && !after.loads && Has(after.skipped, "turned off in this game") && !gone.loads && Has(gone.skipped, "isn't there"),
                   "loads %d: %s [todo: %s] || turned off %d: %s || %s", broken.loads, f.what.c_str(), f.todo.c_str(), turned, after.skipped.c_str(),
                   gone.skipped.c_str());
    }

    // x8: the manifest the loader takes.
    {
        wchar_t was[MAX_PATH * 2] = {};
        const bool had = GetEnvironmentVariableW(L"XR_RUNTIME_JSON", was, MAX_PATH * 2) != 0;
        SetEnvironmentVariableW(L"XR_RUNTIME_JSON", L"C:\\VR\\some_runtime.json");
        const Target env = LoaderTarget();
        wchar_t cwd[MAX_PATH] = {};
        GetCurrentDirectoryW(MAX_PATH, cwd);
        SetEnvironmentVariableW(L"XR_RUNTIME_JSON", L"relative.json");
        const Target relative = LoaderTarget();
        SetEnvironmentVariableW(L"XR_RUNTIME_JSON", nullptr);
        const Target registry = LoaderTarget();
        SetEnvironmentVariableW(L"XR_RUNTIME_JSON", had ? was : nullptr);
        if (Elevated()) {
            Skip("x8", "the manifest the loader takes", "this test runs elevated: the loader would ignore XR_RUNTIME_JSON");
        } else {
            Report("x8", "the manifest the loader takes: XR_RUNTIME_JSON (a relative one made absolute), else the registry's 32-bit active runtime",
                   env.manifest == L"C:\\VR\\some_runtime.json" && !strcmp(env.from, "XR_RUNTIME_JSON") && relative.manifest == std::wstring(cwd) + L"\\relative.json" &&
                       Has(registry.from, "registry") && !registry.envIgnored,
                   "%s from %s | %s | the registry's: %s", Utf8(env.manifest).c_str(), env.from, Utf8(relative.manifest).c_str(),
                   registry.manifest.empty() ? "(none set)" : Utf8(registry.manifest).c_str());
        }
    }

    // x9: the loader's lines kept.
    {
        const bool kept = LoaderLineKept("Info [GENERAL | xrCreateInstance | OpenXR-Loader] : RuntimeManifestFile::FindManifestFiles - using environment variable override runtime file C:\\x.json") &&
                          LoaderLineKept("Error [GENERAL | xrCreateInstance | OpenXR-Loader] : RuntimeInterface::LoadRuntime skipping manifest file C:\\x.json, failed to load with message \"Failed to open dynamic library C:\\x.dll with error 126: x\"") &&
                          LoaderLineKept("Warning [GENERAL | xrCreateInstance | OpenXR-Loader] : ApiLayerInterface::LoadApiLayers skipping layer XR_APILAYER_x, failed to load with message \"x\"") &&
                          LoaderLineKept("Info [GENERAL |  | OpenXR-Loader] : Implicit layer C:\\x.json is disabled");
        const bool dropped = !LoaderLineKept("Verbose [GENERAL | xrCreateInstance | OpenXR-Loader] : Entering loader trampoline") &&
                             !LoaderLineKept("    Object[0] = 0x0") && !LoaderLineKept("");
        Report("x9", "the loader's lines about the runtime and the layers kept, its verbose ones not", kept && dropped, "kept %d, dropped %d", kept, dropped);
    }

    // x10: the real loader, in a child process each.
    if (!fixtures) {
        Skip("x10", "the real OpenXR loader", "the fixture DLLs aren't beside this program (build it)");
    } else {
        const std::wstring m = dir + L"\\x10";
        CreateDirectoryW(m.c_str(), nullptr);
        Write(m + L"\\missing.json", RuntimeJson(".\\\\nothere.dll"));
        const Ran missing = RunChild(self, m, m + L"\\missing.json");
        const Finding fMissing = CheckRuntime(m + L"\\missing.json", false);
        if (missing.skipped) {
            Skip("x10", "the real OpenXR loader", "this test runs elevated: the loader would take this PC's own runtime");
        } else {
            Report("x10a", "the loader, a runtime whose library is missing: -51, its own line with Windows' error (2, or 126 on older Windows); the check says the same",
                   missing.code == -51 && missing.caught &&
                       (AnyLine(missing.lines, "skipping manifest file", "with error 2:") || AnyLine(missing.lines, "skipping manifest file", "with error 126:")) &&
                       AnyLine(missing.lines, "using environment variable override runtime file") && !fMissing.ok && Has(fMissing.what, "is missing"),
                   "%d (%s), caught %d: %s || the check: %s", missing.code, ResultName(missing.code) ? ResultName(missing.code) : "?", missing.caught,
                   Joined(missing.lines).c_str(), fMissing.what.c_str());
            if (have64) {
                CopyFileW(lib64.c_str(), (m + L"\\rt64.dll").c_str(), FALSE);
                Write(m + L"\\rt64.json", RuntimeJson(".\\\\rt64.dll"));
                const Ran r64 = RunChild(self, m, m + L"\\rt64.json");
                const Finding f64 = CheckRuntime(m + L"\\rt64.json", false);
                Report("x10b", "the loader, a runtime whose library is 64-bit: -51, its own line with error 193; the check: a 64-bit program file",
                       r64.code == -51 && AnyLine(r64.lines, "skipping manifest file", "error 193") && !f64.ok && Has(f64.what, "64-bit"),
                       "%d: %s || the check: %s", r64.code, Joined(r64.lines).c_str(), f64.what.c_str());
            }
            CopyFileW(needs.c_str(), (m + L"\\needs.dll").c_str(), FALSE);
            Write(m + L"\\needs.json", RuntimeJson(".\\\\needs.dll"));
            const Ran rNeeds = RunChild(self, m, m + L"\\needs.json");
            const Finding fNeeds = CheckRuntime(m + L"\\needs.json", true);
            Report("x10c", "the loader, a runtime needing DLLs that aren't there: -51 with error 126; the check's test load: 126, both named",
                   rNeeds.code == -51 && AnyLine(rNeeds.lines, "skipping manifest file", "error 126") && fNeeds.loadError == 126 && fNeeds.missing.size() == 2,
                   "%d: %s || the check: %s", rNeeds.code, Joined(rNeeds.lines).c_str(), fNeeds.what.c_str());
            CopyFileW(fake.c_str(), (m + L"\\runtime.dll").c_str(), FALSE);
            Write(m + L"\\runtime.json", RuntimeJson(".\\\\runtime.dll"));
            const Ran plain = RunChild(self, m, m + L"\\runtime.json");
            Report("x10e", "the loader, a runtime that loads and refuses the instance, no layer: its own refusal (-2), the runtime said loaded",
                   plain.code == -2 && AnyLine(plain.lines, "succeeded loading runtime defined in manifest file"),
                   "%d (%s): %s", plain.code, ResultName(plain.code) ? ResultName(plain.code) : "?", Joined(plain.lines).c_str());
            if (have64) {
                const std::wstring layers = m + L"\\layers";
                CreateDirectoryW(layers.c_str(), nullptr);
                CopyFileW(lib64.c_str(), (layers + L"\\layer64.dll").c_str(), FALSE);
                Write(layers + L"\\broken.json", LayerJson("XR_APILAYER_XRCHECKTEST_broken", ".\\\\layer64.dll", ""));
                const Ran layer = RunChild(self, m, m + L"\\runtime.json", layers, L"XR_APILAYER_XRCHECKTEST_broken");
                Report("x10d", "the loader, a runtime that loads with a 64-bit API layer: -32 (what Luca72's -32 was), the runtime loaded and the layer skipped with error 193",
                       layer.code == -32 && AnyLine(layer.lines, "succeeded loading runtime defined in manifest file") &&
                           AnyLine(layer.lines, "skipping layer XR_APILAYER_XRCHECKTEST_broken", "error 193") && AnyLine(layer.lines, "Failed loading layer information"),
                       "%d (%s): %s", layer.code, ResultName(layer.code) ? ResultName(layer.code) : "?", Joined(layer.lines, 16).c_str());

                // x12: an IMPLICIT 64-bit layer, registered for the child alone (its own HKEY_LOCAL_MACHINE and HKEY_CURRENT_USER pointed at a private
                // key): -32 as it is; with the mod's way first (checked, turned off by its own switch) the loader passes it over and goes on to the runtime.
                Write(layers + L"\\implicit.json", LayerJson("XR_APILAYER_XRCHECKTEST_implicit", ".\\\\layer64.dll",
                                                             ",\"disable_environment\":\"DISABLE_XR_APILAYER_XRCHECKTEST_implicit\""));
                const std::wstring implicitArgs = L"\"" + m + L"\" \"" + m + L"\\runtime.json\" \"" + layers + L"\\implicit.json\" ";
                const Ran as = RunMode(self, m, L"--implicit " + implicitArgs + L"0");
                Report("x12a", "the loader, an implicit 64-bit layer registered for 32-bit programs: -32, the layer named and skipped with error 193",
                       as.code == -32 && as.more[0] == 1 && AnyLine(as.lines, "skipping layer XR_APILAYER_XRCHECKTEST_implicit", "error 193"),
                       "exit %lu, %d (%s), the check saw %d layer(s): %s", as.exit, as.code, ResultName(as.code) ? ResultName(as.code) : "?", as.more[0],
                       Joined(as.lines, 16).c_str());
                const Ran fixed = RunMode(self, m, L"--implicit " + implicitArgs + L"1");
                Report("x12b", "... the mod's way first: the layer turned off by its own switch, the loader passes it over and the runtime is reached (-2, not -32)",
                       fixed.code == -2 && fixed.more[0] == 1 && fixed.more[1] == 1 && AnyLine(fixed.lines, "Implicit layer", "is disabled") &&
                           !AnyLine(fixed.lines, "skipping layer XR_APILAYER_XRCHECKTEST_implicit"),
                       "exit %lu, %d (%s), seen %d, turned off %d: %s", fixed.exit, fixed.code, ResultName(fixed.code) ? ResultName(fixed.code) : "?",
                       fixed.more[0], fixed.more[1], Joined(fixed.lines, 16).c_str());
            }
            // x13: VDXR's manifest (by its name) whose library won't load, then XR_RUNTIME_JSON pointed at another runtime in the same process, as the
            // VDXR start falls back to SteamVR's: the loader takes the second at the next start.
            const std::wstring vd = m + L"\\vd";
            CreateDirectoryW(vd.c_str(), nullptr);
            Write(vd + L"\\virtualdesktop-openxr-32.json", RuntimeJson(".\\\\virtualdesktop-openxr-32.dll"));
            const Ran sw = RunMode(self, m, L"--switch \"" + m + L"\" \"" + vd + L"\\virtualdesktop-openxr-32.json\" \"" + m + L"\\runtime.json\"");
            const Finding vdF = CheckRuntime(vd + L"\\virtualdesktop-openxr-32.json", true);
            Report("x13", "the fallback's way: VDXR's runtime that can't load (-51), XR_RUNTIME_JSON pointed at another, the next start takes it (-2: it loaded); the check names VDXR's fix",
                   sw.code == -51 && sw.more[0] == -2 && AnyLine(sw.lines, "succeeded loading runtime defined in manifest file", "runtime.json") &&
                       RuntimeOf(vd + L"\\virtualdesktop-openxr-32.json") == Runtime::kVdxr && !vdF.ok && Has(vdF.todo, "Virtual Desktop Streamer"),
                   "exit %lu, first %d, then %d: %s || the check: %s [todo: %s]", sw.exit, sw.code, sw.more[0], Joined(sw.lines, 16).c_str(), vdF.what.c_str(),
                   vdF.todo.c_str());

            // x14: a -51 that is the runtime's own answer (loaded, not ready yet), told from the loader's (it couldn't load it) by the loader's lines:
            // the mod falls back from VDXR, and test-loads a runtime's library, only on the loader's.
            SetEnvironmentVariableW(L"XRCHECKTEST_UNAVAILABLE", L"1");
            const Ran own = RunChild(self, m, m + L"\\runtime.json");
            SetEnvironmentVariableW(L"XRCHECKTEST_UNAVAILABLE", nullptr);
            Report("x14", "a runtime that loads and answers -51 itself (not ready yet): -51, the loader's lines say it loaded and no failure to load it; "
                          "the loader's own -51s (library missing, a DLL it needs missing) say so",
                   own.code == -51 && own.caught && AnyLine(own.lines, "succeeded loading runtime defined in manifest file") &&
                       !LoaderCouldntLoadRuntime(own.lines) && LoaderCouldntLoadRuntime(missing.lines) && LoaderCouldntLoadRuntime(rNeeds.lines) &&
                       !LoaderCouldntLoadRuntime(plain.lines),
                   "exit %lu, %d (%s), the loader failed by its lines: own %d, missing %d, needs %d, refusing %d: %s", own.exit, own.code,
                   ResultName(own.code) ? ResultName(own.code) : "?", LoaderCouldntLoadRuntime(own.lines), LoaderCouldntLoadRuntime(missing.lines),
                   LoaderCouldntLoadRuntime(rNeeds.lines), LoaderCouldntLoadRuntime(plain.lines), Joined(own.lines, 16).c_str());
        }
    }

    std::printf("%d of %d checks failed\n", g_failed, g_counted);
    return g_failed;
}

}  // namespace
