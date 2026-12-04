// The game's exit on Virtual Desktop's runtime (src/exitrules.h, header only, as src/exitguard.cpp runs it), and its wiring read from src.
//   1  QuickExit: the process ends at once only with the setting on, at the first exit call, and with Virtual Desktop's 32-bit library loaded or the
//      mod's VR started on VDXR; every other case the exit as before (SteamVR's above all: nothing of it changes)
//   2  exitguard.cpp: the hook on ntdll's RtlExitUserProcess (kernel32's ExitProcess if not found), the keys let go before TerminateProcess, the
//      game's own exit code given to it, Windows' own exit after (anything else, or a TerminateProcess that came back), the library by its name
//   3  dllmain.cpp installs it after the game's hooks (MinHook initialized there), with bf3vr.ini [general] vdxr_quick_exit, read with its default on
// Usage: exitguardtest (from the project's folder or a worktree: row 2 and 3 read src)
// The exit code is the number of failed checks.

#include <cstdarg>
#include <cstdio>
#include <string>

#include "../src/exitrules.h"

namespace {

int g_failed = 0, g_counted = 0;

void Report(const char* id, const char* what, bool pass, const char* format, ...) {
    char numbers[1024];
    va_list args;
    va_start(args, format);
    std::vsnprintf(numbers, sizeof(numbers), format, args);
    va_end(args);
    std::printf("%-4s %-5s %s | %s\n", id, pass ? "PASS" : "FAIL", what, numbers);
    ++g_counted;
    g_failed += !pass;
}

std::string ReadSource(const char* path) {
    std::string s;
    FILE* f = nullptr;
    if (fopen_s(&f, path, "rb") != 0 || !f)
        return s;
    char buffer[65536];
    for (size_t n; (n = std::fread(buffer, 1, sizeof(buffer), f)) > 0;)
        s.append(buffer, n);
    std::fclose(f);
    std::string out;
    out.reserve(s.size());
    for (char c : s)
        if (c != '\r')
            out += c;
    return out;
}

bool Has(const std::string& text, const char* what) {
    return text.find(what) != std::string::npos;
}

// Where what first comes in text (npos: never).
size_t At(const std::string& text, const char* what) {
    return text.find(what);
}

}  // namespace

int main() {
    // 1: every combination of the four.
    {
        int wrong = 0;
        for (int on = 0; on < 2; ++on)
            for (int first = 0; first < 2; ++first)
                for (int lib = 0; lib < 2; ++lib)
                    for (int start = 0; start < 2; ++start) {
                        const bool got = exitrules::QuickExit(on != 0, first != 0, lib != 0, start != 0);
                        const bool want = on && first && (lib || start);
                        wrong += got != want;
                    }
        const bool steamVr = !exitrules::QuickExit(true, true, false, false);
        Report("1", "the process ends at once only on VDXR, at the first exit call, with the setting on; SteamVR's exit as before", wrong == 0 && steamVr,
               "%d of 16 wrong, SteamVR's as before %d", wrong, steamVr);
    }
    // 2: exitguard.cpp's hook.
    {
        const std::string guard = ReadSource("src\\exitguard.cpp");
        const bool hook = Has(guard, "GetProcAddress(ntdll, \"RtlExitUserProcess\")") && Has(guard, "GetProcAddress(kernel32, \"ExitProcess\")") &&
                          Has(guard, "MH_CreateHook(target, reinterpret_cast<void*>(&HookedExit)") && Has(guard, "MH_EnableHook(target)");
        const size_t keys = At(guard, "input::LetGoAtExit();"), end = At(guard, "TerminateProcess(GetCurrentProcess(), code);"),
                     original = At(guard, "g_original(code);");
        const bool order = keys != std::string::npos && end != std::string::npos && original != std::string::npos && keys < end && end < original;
        const bool rule = Has(guard, "exitrules::QuickExit(g_on.load(), first, vdLibrary, launchreport::IsVdxr())") &&
                          Has(guard, "L\"VirtualDesktop.LibOVRRT32_1.dll\"") && Has(guard, "g_calls.fetch_add(1) == 0");
        Report("2", "exitguard.cpp: RtlExitUserProcess watched, the keys let go, then TerminateProcess with the game's exit code, Windows' exit after",
               !guard.empty() && hook && order && rule, "hook %d, order %d, rule %d%s", hook, order, rule,
               guard.empty() ? " (src\\exitguard.cpp not read: run from the project's folder)" : "");
    }
    // 3: dllmain.cpp and the setting.
    {
        const std::string dll = ReadSource("src\\dllmain.cpp"), config = ReadSource("src\\config.cpp"), header = ReadSource("src\\config.h");
        const size_t hooks = At(dll, "if (!hooks::Install()) {"), guard = At(dll, "exitguard::Install(config::Get().vdxrQuickExit);");
        const bool after = hooks != std::string::npos && guard != std::string::npos && hooks < guard;
        const bool setting = Has(config, "s.vdxrQuickExit = ReadBool(L\"general\", L\"vdxr_quick_exit\", true);") && Has(header, "bool vdxrQuickExit = true;");
        Report("3", "dllmain.cpp installs the exit guard after the game's hooks; vdxr_quick_exit read, on by default",
               !dll.empty() && !config.empty() && after && setting, "after the hooks %d, the setting %d%s", after, setting,
               dll.empty() ? " (src not read: run from the project's folder)" : "");
    }
    std::printf("%d of %d checks failed\n", g_failed, g_counted);
    return g_failed;
}
