// The game's exit on Virtual Desktop's OpenXR runtime (VDXR): whether the process ends at once, before any library's own clean-up.
// Header only, no Windows calls, so tools/exitguardtest.cpp runs it as exitguard.cpp does.
//
// Why: Windows' exit (ExitProcess, then ntdll's RtlExitUserProcess) first ends every other thread, the graphics driver's own workers among them,
// and only then runs each library's DLL_PROCESS_DETACH. Virtual Desktop's 32-bit library (VirtualDesktop.LibOVRRT32_1.dll) destroys its texture
// swap chains there: the first Direct3D call at that point finds the driver's workers gone, the driver fills its tables with 0xDE, and the next call
// jumps to 0xDEDEDEDE; the library's terminate ends the game with 0xC0000409 (the owner's Quest Pro, 2026-12-03 18:44:24, and a player's with the
// same signature: build/logs/bf3_vdxr_exit_1203.dmp). Nothing the mod does in its own detach can come first: Virtual Desktop's libraries load
// after the mod, so they are let go before it. So on VDXR the exit ends the process right away (TerminateProcess with the game's own exit
// code): no library's detach runs, the keys the mod holds down are let go first (input::LetGoAtExit, as the detach did). The game's own
// shutdown is over by then (its atexit work runs before ExitProcess). SteamVR's and every other runtime's exit are as before.
#pragma once

namespace exitrules {

// The exit call now: on (bf3vr.ini [general] vdxr_quick_exit, on by default), the first exit call of the process (a second, on another thread,
// goes on as Windows has it), and Virtual Desktop's 32-bit library in the process or the mod's VR started on VDXR.
inline bool QuickExit(bool on, bool firstCall, bool vdLibraryLoaded, bool vdxrStart) {
    return on && firstCall && (vdLibraryLoaded || vdxrStart);
}

}  // namespace exitrules
