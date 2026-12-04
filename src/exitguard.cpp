#include "exitguard.h"

#include <windows.h>

#include <atomic>

#include <MinHook.h>

#include "exitrules.h"
#include "input.h"
#include "launchreport.h"
#include "log.h"

namespace exitguard {
namespace {

// RtlExitUserProcess(NTSTATUS) and ExitProcess(UINT): one argument, the exit code, __stdcall; neither returns.
using ExitFunction = void(WINAPI*)(UINT);
ExitFunction g_original = nullptr;
std::atomic<bool> g_on{false};
std::atomic<LONG> g_calls{0};

// The library whose detach ends the exit with 0xC0000409 (exitrules.h).
constexpr wchar_t kVdLibrary[] = L"VirtualDesktop.LibOVRRT32_1.dll";

void WINAPI HookedExit(UINT code) {
    const bool first = g_calls.fetch_add(1) == 0;
    const bool vdLibrary = GetModuleHandleW(kVdLibrary) != nullptr;
    if (exitrules::QuickExit(g_on.load(), first, vdLibrary, launchreport::IsVdxr())) {
        // The keys and buttons the mod holds down for the game let go first, as the detach does (Windows keeps an injected key down after the
        // process is gone); the log's lines are on the disk already (each line flushed as it's written).
        input::LetGoAtExit();
        Log("Exit: the game is closing on Virtual Desktop (exit code %u%s): the process ends now, before the libraries' own clean-up (Virtual "
            "Desktop's 32-bit library crashes in its own at the exit, 0xC0000409); bf3vr.ini [general] vdxr_quick_exit=0 lets the exit run as "
            "before",
            code, vdLibrary ? "" : ", its 32-bit library not loaded");
        TerminateProcess(GetCurrentProcess(), code);
    }
    // (Anything else, or a TerminateProcess that came back: Windows' own exit, as before.)
    g_original(code);
}

}  // namespace

bool Install(bool on) {
    g_on = on;
    // Where every ExitProcess ends up (kernel32's and kernelbase's call it); kernel32's own if ntdll's isn't found.
    void* target = nullptr;
    const char* name = "ntdll's RtlExitUserProcess";
    if (HMODULE ntdll = GetModuleHandleW(L"ntdll.dll"))
        target = reinterpret_cast<void*>(GetProcAddress(ntdll, "RtlExitUserProcess"));
    if (!target) {
        name = "kernel32's ExitProcess";
        if (HMODULE kernel32 = GetModuleHandleW(L"kernel32.dll"))
            target = reinterpret_cast<void*>(GetProcAddress(kernel32, "ExitProcess"));
    }
    if (!target) {
        Log("Exit: no exit function found to watch: the exit as before");
        return false;
    }
    if (MH_CreateHook(target, reinterpret_cast<void*>(&HookedExit), reinterpret_cast<void**>(&g_original)) != MH_OK || !g_original ||
        MH_EnableHook(target) != MH_OK) {
        Log("Exit: %s couldn't be watched: the exit as before", name);
        return false;
    }
    Log("Exit: %s watched: %s", name,
        on ? "on Virtual Desktop's runtime the game's exit ends the process at once, before the libraries' own clean-up (vdxr_quick_exit)"
           : "the exit as before everywhere (bf3vr.ini [general] vdxr_quick_exit=0)");
    return true;
}

}  // namespace exitguard
