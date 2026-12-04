#pragma once

namespace exitguard {

// The game's exit caught where every ExitProcess goes (ntdll's RtlExitUserProcess; kernel32's ExitProcess if that isn't found): on Virtual
// Desktop's runtime the process ends at once, before any library's detach (exitrules.h says why). After hooks::Install (MinHook initialized).
// on: bf3vr.ini [general] vdxr_quick_exit. False if the hook couldn't be made (the exit as before).
bool Install(bool on);

}  // namespace exitguard
