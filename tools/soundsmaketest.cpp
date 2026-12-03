// The mod's own making and playing of its sounds (src/sounds.cpp's MakeMissing, as dllmain.cpp runs it; src/soundsdir.h's rules, which
// tools/gamesounds.cpp writes by), without the game and without a sound played: a copy of this program and of gamesounds.exe (beside this program,
// or "--gamesounds <path>") in a folder of their own under the temp folder, so the "mod's folder" is that one and its sounds folder holds stand-ins;
// the Windows user's own folder (%LOCALAPPDATA%\BF3 VR\sounds) is one under it too (LOCALAPPDATA pointed there for the copies: the real one is never
// touched). Every way a player's clips could end up not made or not played (the owner, 2026-12-03: "I want those sounds to work for everyone"):
//   1  every clip there: one line saying so, at once; gamesounds.exe only asked for its list, no clip touched
//   1b ... split between build\sounds and the user's own folder, or all in the user's own: all there, said where
//   2  an update of the mod in place (two of this version's clips not there): a line naming the two and that only those are made, the rest left
//      as they are; with no game in "the game's folder" the making fails: a problem line naming the two and that the game's sound files weren't
//      found, with what to do
//   2b a clip cut short (its wave header says more than the file holds: the game closed, or a disk full, as it was written) counts as not there
//   3  no clip at all (a first start without the launcher): the line that all are being made, then the problem line
//   4  gamesounds.exe not there: with clips a line (not checked for new ones), with none the problem line with what to do
//   4b gamesounds.exe damaged (not a program): Windows' error said, unzip again; 4c refused by Windows (access denied, as an antivirus does): allow it
//   4d the maker stopped from outside (an antivirus' kill, a crash: a stand-in maker ending 0xC0000005), and one with nowhere to write (exit 4)
//   5  the start never waits: MakeMissing is back in under 50 ms each time
//   6  (only with "--game <Battlefield 3's folder>") the real thing: two clips gone are made from the game's own files, the rest left as they were;
//      6b a folder in the way of one clip in build\sounds: that one and the rest go to the user's own folder, said so, and play from there
//   7  the mod's folder inside the game's folder (a made-up game's: Data\cas.cat): the clips go into the mod's own build\sounds there (never refused,
//      nothing else of the game's folder touched); 7b gamesounds.exe in the game's own top folder, 7c in a folder of the game's without bf3vr.dll:
//      the user's own folder
//   8  the mod beside the game in a folder whose name holds the game's ("Battlefield 3 VR" beside "Battlefield 3"): not inside it (before
//      2026-12-03 the maker refused it)
//   9  build\sounds that can't be written (a file in its place; Windows refusing writes to it, as under Program Files): the user's own folder
//   10 OneDrive syncing build\sounds: the user's own folder
//   11 nowhere to write (neither can be): exit 4, both reasons said
//   12 soundsdir.h itself: whole folder names, a clip written whole or not at all (no .part left), one cut short not whole
//   13 the DLL plays from whichever folder holds a clip: Have and Count over both
// Usage: soundsmaketest [--gamesounds <path>] [--game <folder>]
// The exit code is the number of failed checks.
#include <windows.h>
#include <aclapi.h>
#include <sddl.h>

#include <algorithm>
#include <chrono>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <mutex>
#include <sstream>
#include <string>
#include <vector>

#include "../src/sounds.h"
#include "../src/soundsdir.h"

namespace logx {
void Write(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    std::printf("LOG: ");
    std::vprintf(fmt, args);
    va_end(args);
    std::printf("\n");
}
}

namespace {

int g_failed = 0, g_counted = 0;

void Report(const char* id, const char* what, bool pass, const char* format, ...) {
    char numbers[6000];
    va_list args;
    va_start(args, format);
    std::vsnprintf(numbers, sizeof(numbers), format, args);
    va_end(args);
    std::printf("%-4s %-5s %s | %s\n", id, pass ? "PASS" : "FAIL", what, numbers);
    std::fflush(stdout);
    ++g_counted;
    g_failed += !pass;
}

std::wstring SelfPath() {
    wchar_t path[MAX_PATH];
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    return path;
}

std::string Narrow(const std::wstring& w) {
    std::string s;
    for (wchar_t c : w)
        s += c < 128 ? static_cast<char>(c) : '?';
    return s;
}

std::string OneLine(std::string s) {
    for (char& c : s)
        if (c == '\r' || c == '\n')
            c = ' ';
    return s.size() > 1400 ? s.substr(0, 1400) + "..." : s;
}

struct Ran {
    DWORD code = 0xFFFF;
    std::string out;
};

// A program run hidden, its words read, ended after `seconds`.
Ran Run(const std::wstring& exe, const std::wstring& line, const std::wstring& folder, unsigned seconds) {
    Ran r;
    SECURITY_ATTRIBUTES inherit{sizeof(inherit), nullptr, TRUE};
    HANDLE readEnd = nullptr, writeEnd = nullptr;
    if (!CreatePipe(&readEnd, &writeEnd, &inherit, 1 << 16))
        return r;
    SetHandleInformation(readEnd, HANDLE_FLAG_INHERIT, 0);
    STARTUPINFOW si{sizeof(si)};
    si.dwFlags = STARTF_USESTDHANDLES;
    si.hStdOutput = si.hStdError = writeEnd;
    PROCESS_INFORMATION pi{};
    std::vector<wchar_t> buffer(line.begin(), line.end());
    buffer.push_back(0);
    const bool ok = CreateProcessW(exe.c_str(), buffer.data(), nullptr, nullptr, TRUE, CREATE_NO_WINDOW, nullptr, folder.c_str(), &si, &pi) != 0;
    CloseHandle(writeEnd);
    if (!ok) {
        r.out = "(not started: error " + std::to_string(GetLastError()) + ")";
        CloseHandle(readEnd);
        return r;
    }
    const ULONGLONG until = GetTickCount64() + seconds * 1000ull;
    auto drain = [&] {
        DWORD avail = 0;
        while (PeekNamedPipe(readEnd, nullptr, 0, nullptr, &avail, nullptr) && avail) {
            char chunk[4096];
            DWORD got = 0;
            if (!ReadFile(readEnd, chunk, std::min<DWORD>(avail, sizeof(chunk)), &got, nullptr) || !got)
                break;
            r.out.append(chunk, got);
        }
    };
    for (;;) {
        drain();
        if (WaitForSingleObject(pi.hProcess, 50) == WAIT_OBJECT_0 || GetTickCount64() > until)
            break;
    }
    if (WaitForSingleObject(pi.hProcess, 0) != WAIT_OBJECT_0) {
        TerminateProcess(pi.hProcess, 0xDEAD);
        WaitForSingleObject(pi.hProcess, 5000);
    }
    drain();
    GetExitCodeProcess(pi.hProcess, &r.code);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    CloseHandle(readEnd);
    return r;
}

// ---- the copy's side: MakeMissing as the mod's start runs it, its lines printed, until the last one came ----
std::mutex g_lock;
bool g_done = false;

void Said(const char* kind, const char* text) {
    std::lock_guard lock(g_lock);
    std::printf("%s: %s\n", kind, text);
    std::fflush(stdout);
    // (The lines that something is being made now are followed by another; every other line is the last.)
    if (!std::strstr(text, " now from your game's own files"))
        g_done = true;
}

int Child(const wchar_t* game, int seconds) {
    const auto t0 = std::chrono::steady_clock::now();
    sounds::MakeMissing([](const char* text) { Said("LINE", text); }, [](const char* text) { Said("WARN", text); }, game);
    const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    for (int i = 0; i < seconds * 20; ++i, Sleep(50)) {
        std::lock_guard lock(g_lock);
        if (g_done)
            break;
    }
    std::lock_guard lock(g_lock);
    std::printf("BACK: %.1f ms\n%s\n", ms, g_done ? "DONE" : "NOT DONE");
    return g_done ? 0 : 1;
}

// --have: the DLL's own question, from the copy (its folder is the mod's): whether each clip plays, and how many there are.
int ChildHave(int argc, wchar_t** argv) {
    std::printf("COUNT %d\n", sounds::Count());
    for (int i = 2; i < argc; ++i) {
        std::string name = Narrow(argv[i]);
        std::printf("HAVE %s %d\n", name.c_str(), sounds::Have(name.c_str()) ? 1 : 0);
    }
    return 0;
}

// A stand-in gamesounds.exe (this program, copied by that name; SOUNDSMAKETEST_FAKE says how it ends): its list, then the making stopped from
// outside ("crash": as an antivirus' kill or a crash, 0xC0000005) or nowhere to write ("nowhere": its own line, exit 4).
int Fake(int argc, wchar_t** argv) {
    wchar_t how[64] = {};
    GetEnvironmentVariableW(L"SOUNDSMAKETEST_FAKE", how, 64);
    for (int i = 1; i < argc; ++i)
        if (!wcscmp(argv[i], L"--list")) {
            std::printf("fake_one\nfake_two\n");
            return 0;
        }
    if (!wcscmp(how, L"nowhere")) {
        std::printf("--missing: 2 of the 2 clips the mod plays aren't there yet: fake_one fake_two\n");
        std::printf("sounds folder: nowhere to write: build\\sounds can't be used (its disk is full), nor %%LOCALAPPDATA%%\\BF3 VR\\sounds (its disk is full)\n");
        return 4;
    }
    return static_cast<int>(0xC0000005);
}

struct Stamp {
    FILETIME written{};
    DWORD size = 0;
    bool there = false;
    bool operator==(const Stamp& o) const { return there == o.there && size == o.size && CompareFileTime(&written, &o.written) == 0; }
};

int Count(const std::string& text, const char* what) {
    int n = 0;
    for (size_t at = text.find(what); at != std::string::npos; at = text.find(what, at + 1))
        ++n;
    return n;
}

double BackMs(const std::string& out) {
    const size_t at = out.find("BACK: ");
    return at == std::string::npos ? 1e9 : std::atof(out.c_str() + at + 6);
}

bool Has(const std::string& text, const std::string& what) { return text.find(what) != std::string::npos; }

// A stand-in clip: a wave file's header whose size is the file's (soundsdir::Whole's), 200 bytes. cut: its header says 10,000 (cut short).
void WriteStandIn(const std::wstring& path, const std::string& name, bool cut = false) {
    std::string body(200, '\0');
    std::memcpy(body.data(), "RIFF", 4);
    const unsigned riff = cut ? 10000u : 192u;
    std::memcpy(body.data() + 4, &riff, 4);
    std::memcpy(body.data() + 8, "WAVEfmt ", 8);
    const std::string say = "a stand-in for " + name;
    std::memcpy(body.data() + 16, say.data(), std::min<size_t>(say.size(), 150));
    std::ofstream f(path, std::ios::binary);
    f.write(body.data(), static_cast<std::streamsize>(body.size()));
}

// Windows' access to a file or folder for everyone set by a security descriptor's words (SDDL), "" for the folder's own again.
bool SetAccess(const std::wstring& path, const wchar_t* sddl) {
    PSECURITY_DESCRIPTOR sd = nullptr;
    if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(sddl, SDDL_REVISION_1, &sd, nullptr))
        return false;
    BOOL present = FALSE, defaulted = FALSE;
    PACL dacl = nullptr;
    GetSecurityDescriptorDacl(sd, &present, &dacl, &defaulted);
    const DWORD e = SetNamedSecurityInfoW(const_cast<LPWSTR>(path.c_str()), SE_FILE_OBJECT, DACL_SECURITY_INFORMATION | PROTECTED_DACL_SECURITY_INFORMATION,
                                          nullptr, nullptr, dacl, nullptr);
    LocalFree(sd);
    return e == ERROR_SUCCESS;
}

void RemoveTree(const std::wstring& dir) {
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
            else {
                SetFileAttributesW(p.c_str(), FILE_ATTRIBUTE_NORMAL);
                DeleteFileW(p.c_str());
            }
        } while (FindNextFileW(h, &d));
        FindClose(h);
    }
    for (size_t i = folders.size(); i-- > 0;)
        RemoveDirectoryW(folders[i].c_str());
}

std::string FirstLine(const std::string& out, const char* begins) {
    const size_t at = out.find(begins);
    if (at == std::string::npos)
        return {};
    const size_t end = out.find_first_of("\r\n", at);
    return out.substr(at, end == std::string::npos ? std::string::npos : end - at);
}

}  // namespace

int wmain(int argc, wchar_t** argv) {
    {
        const std::wstring me = SelfPath();
        if (soundsdir::Lower(me.substr(me.find_last_of(L'\\') + 1)) == L"gamesounds.exe")
            return Fake(argc, argv);  // (this program standing in for the maker)
    }
    if (argc > 2 && wcscmp(argv[1], L"--child") == 0)
        return Child(argv[2], argc > 3 ? _wtoi(argv[3]) : 60);
    if (argc > 1 && wcscmp(argv[1], L"--have") == 0)
        return ChildHave(argc, argv);
    const std::wstring self = SelfPath();
    std::wstring cutter = self.substr(0, self.find_last_of(L'\\') + 1) + L"gamesounds.exe", realGame;
    for (int i = 1; i + 1 < argc; ++i) {
        if (wcscmp(argv[i], L"--gamesounds") == 0)
            cutter = argv[i + 1];
        else if (wcscmp(argv[i], L"--game") == 0)
            realGame = argv[i + 1];
    }
    if (GetFileAttributesW(cutter.c_str()) == INVALID_FILE_ATTRIBUTES) {
        Report("0", "gamesounds.exe to test with", false, "%s isn't there (build it, or give --gamesounds <path>)", Narrow(cutter).c_str());
        std::printf("%d of %d checks failed\n", g_failed, g_counted);
        return g_failed;
    }
    wchar_t temp[MAX_PATH];
    GetTempPathW(MAX_PATH, temp);
    const std::wstring folder = std::wstring(temp) + L"soundsmaketest_" + std::to_wstring(GetCurrentProcessId());
    const std::wstring sounds = folder + L"\\sounds", copy = folder + L"\\soundsmaketest.exe", cut = folder + L"\\gamesounds.exe";
    // The Windows user's own folder for the copies: one under the test's (never the real %LOCALAPPDATA%), OneDrive's variables none.
    const std::wstring local = folder + L"\\local", user = local + L"\\BF3 VR\\sounds";
    SetEnvironmentVariableW(L"LOCALAPPDATA", local.c_str());
    for (const wchar_t* name : {L"OneDrive", L"OneDriveConsumer", L"OneDriveCommercial", L"SOUNDSMAKETEST_FAKE"})
        SetEnvironmentVariableW(name, nullptr);
    CreateDirectoryW(folder.c_str(), nullptr);
    CreateDirectoryW(sounds.c_str(), nullptr);
    const bool copied = CopyFileW(self.c_str(), copy.c_str(), FALSE) && CopyFileW(cutter.c_str(), cut.c_str(), FALSE);
    const Ran list = Run(cut, L"\"" + cut + L"\" --list", folder, 20);
    std::vector<std::string> names;
    {
        std::stringstream ss(list.out);
        for (std::string line; std::getline(ss, line);) {
            while (!line.empty() && (line.back() == '\r' || line.back() == ' '))
                line.pop_back();
            if (!line.empty())
                names.push_back(line);
        }
    }
    Report("0", "a copy of this program and gamesounds.exe in a folder of their own, its list", copied && list.code == 0 && names.size() >= 100,
           "copied %d, --list exit %lu, %zu names", copied, list.code, names.size());
    const int all = static_cast<int>(names.size());
    auto path = [&](const std::string& name) { return sounds + L"\\" + std::wstring(name.begin(), name.end()) + L".wav"; };
    auto userPath = [&](const std::string& name) { return user + L"\\" + std::wstring(name.begin(), name.end()) + L".wav"; };
    auto write = [&](const std::string& name) { WriteStandIn(path(name), name); };
    auto stamp = [&](const std::string& name) {
        Stamp s;
        WIN32_FILE_ATTRIBUTE_DATA info;
        if (GetFileAttributesExW(path(name).c_str(), GetFileExInfoStandard, &info)) {
            s.there = true;
            s.size = info.nFileSizeLow;
            s.written = info.ftLastWriteTime;
        }
        return s;
    };
    auto stamps = [&] {
        std::vector<Stamp> v;
        for (const std::string& n : names)
            v.push_back(stamp(n));
        return v;
    };
    auto same = [&](const std::vector<Stamp>& before, size_t skipA, size_t skipB) {
        int n = 0;
        for (size_t i = 0; i < names.size(); ++i)
            n += i != skipA && i != skipB && stamp(names[i]) == before[i];
        return n;
    };
    auto child = [&](const std::wstring& game, int seconds) {
        return Run(copy, L"\"" + copy + L"\" --child \"" + game + L"\" " + std::to_wstring(seconds), folder, seconds + 10);
    };
    auto logThere = [&] { return GetFileAttributesW((folder + L"\\gamesounds.log").c_str()) != INVALID_FILE_ATTRIBUTES; };
    auto where = [&](const std::wstring& exe, const std::wstring& game) {
        return Run(exe, L"\"" + exe + L"\" --where" + (game.empty() ? std::wstring() : L" --game \"" + game + L"\""), folder, 20);
    };
    double slowest = 0;
    if (copied && all >= 100) {
        const size_t none = names.size(), a = names.size() / 3, b = names.size() - 2;
        const std::string allText = "all " + std::to_string(all) + " in build\\sounds";
        const std::string two = "2 of " + std::to_string(all) + " aren't there yet";
        const std::string pair = names[a] + ", " + names[b];

        // 1: every clip there.
        for (const std::string& n : names)
            write(n);
        std::vector<Stamp> before = stamps();
        Sleep(50);
        Ran r = child(folder, 30);
        slowest = std::max(slowest, BackMs(r.out));
        int kept = same(before, none, none);
        Report("1", "every clip there: one line saying so, nothing made, no clip touched",
               r.code == 0 && Count(r.out, "LINE: ") == 1 && Count(r.out, "WARN: ") == 0 && Has(r.out, allText) && kept == all && !logThere(),
               "exit %lu, %d of %d clips as they were, gamesounds.log written %d: %s", r.code, kept, all, logThere(), OneLine(r.out).c_str());

        // 1b: split between the two folders, then all in the user's own.
        soundsdir::MakeFolder(user);
        for (size_t i = 0; i < names.size(); i += 2) {
            DeleteFileW(path(names[i]).c_str());
            WriteStandIn(userPath(names[i]), names[i]);
        }
        const size_t inUser = (names.size() + 1) / 2;
        const Ran split = child(folder, 30);
        for (size_t i = 1; i < names.size(); i += 2) {
            DeleteFileW(path(names[i]).c_str());
            WriteStandIn(userPath(names[i]), names[i]);
        }
        const Ran allUser = child(folder, 30);
        const std::string splitText = "all " + std::to_string(all) + " there: " + std::to_string(all - static_cast<int>(inUser)) + " in build\\sounds, " +
                                      std::to_string(inUser) + " in %LOCALAPPDATA%\\BF3 VR\\sounds";
        Report("1b", "split between build\\sounds and the user's own folder, then all in the user's own: all there, said where, nothing made",
               Has(split.out, "LINE: the mod's sounds: " + splitText) && Count(split.out, "WARN: ") == 0 &&
                   Has(allUser.out, "LINE: the mod's sounds: all " + std::to_string(all) + " in %LOCALAPPDATA%\\BF3 VR\\sounds") && Count(allUser.out, "WARN: ") == 0 &&
                   !logThere(),
               "%s || %s", OneLine(split.out).c_str(), OneLine(allUser.out).c_str());
        RemoveTree(local);
        for (const std::string& n : names)
            write(n);
        before = stamps();
        Sleep(50);

        // 2: an update in place: two of this version's clips aren't there. No game in "the game's folder": the making fails.
        DeleteFileW(path(names[a]).c_str());
        DeleteFileW(path(names[b]).c_str());
        r = child(folder, 60);
        slowest = std::max(slowest, BackMs(r.out));
        kept = same(before, a, b);
        const bool told = Has(r.out, "LINE: the mod's sounds: " + two) && Has(r.out, pair) && Has(r.out, "making only those now from your game's own files") &&
                          Has(r.out, "the " + std::to_string(all - 2) + " there are left as they are");
        const bool warned = Has(r.out, "WARN: 2 of the mod's sounds couldn't be made (" + pair) && Has(r.out, "didn't find the game's own sound files in") &&
                            Has(r.out, "What to do: have the game's files checked");
        Report("2", "two of this version's clips not there: only those made, the rest left; no game: the problem line names them, why and what to do",
               r.code == 0 && told && warned && kept == all - 2 && logThere() && !stamp(names[a]).there && !stamp(names[b]).there,
               "exit %lu, told %d, warned %d, %d of %d other clips as they were, gamesounds.log written %d: %s", r.code, told, warned, kept, all - 2,
               logThere(), OneLine(r.out).c_str());

        // 2b: a clip cut short counts as not there.
        WriteStandIn(path(names[a]), names[a], true);
        write(names[b]);
        r = child(folder, 60);
        Report("2b", "a clip cut short (its header says more than the file holds) counts as not there, and is named to be made again",
               Has(r.out, "LINE: the mod's sounds: 1 of " + std::to_string(all) + " aren't there yet") && Has(r.out, "(" + names[a] + ")"),
               "%s", OneLine(r.out).c_str());
        write(names[a]);
        DeleteFileW(path(names[a]).c_str());
        DeleteFileW(path(names[b]).c_str());

        // 6: the real thing, with the game's own files (only when asked: it reads them, some seconds).
        if (!realGame.empty()) {
            const auto t0 = std::chrono::steady_clock::now();
            r = child(realGame, 300);
            const double s = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
            kept = same(before, a, b);
            const bool made = Has(r.out, "LINE: the mod's sounds: 2 made from your game's own files") &&
                              Has(r.out, std::to_string(all) + " of " + std::to_string(all) + " now in build\\sounds");
            Report("6", "the real thing: the two made from the game's own files, the rest left as they were",
                   r.code == 0 && made && Count(r.out, "WARN: ") == 0 && kept == all - 2 && stamp(names[a]).size > 1000 && stamp(names[b]).size > 1000 &&
                       soundsdir::Whole(path(names[a])),
                   "exit %lu in %.1f s, made %d, %d of %d other clips as they were, the two's sizes %lu and %lu bytes: %s", r.code, s, made, kept, all - 2,
                   stamp(names[a]).size, stamp(names[b]).size, OneLine(r.out).c_str());
            // 6b: a folder in the way of one clip: that one goes to the user's own folder, and plays from there.
            DeleteFileW(path(names[a]).c_str());
            CreateDirectoryW(path(names[a]).c_str(), nullptr);
            r = child(realGame, 300);
            const Ran have = Run(copy, L"\"" + copy + L"\" --have " + std::wstring(names[a].begin(), names[a].end()), folder, 20);
            Report("6b", "the real thing, a folder in the way of one clip in build\\sounds: it goes to the user's own folder, said so, and plays from there",
                   Has(r.out, "LINE: the mod's sounds: 1 made") && soundsdir::Whole(userPath(names[a])) && Has(have.out, "HAVE " + names[a] + " 1") &&
                       Count(r.out, "WARN: ") == 0,
                   "%s || %s", OneLine(r.out).c_str(), OneLine(have.out).c_str());
            RemoveDirectoryW(path(names[a]).c_str());
            RemoveTree(local);
            DeleteFileW(path(names[a]).c_str());
            DeleteFileW(path(names[b]).c_str());
        }

        // 3: no clip at all.
        for (const std::string& n : names)
            DeleteFileW(path(n).c_str());
        r = child(folder, 60);
        slowest = std::max(slowest, BackMs(r.out));
        Report("3", "no clip at all: all are made, said so; no game: the problem line",
               r.code == 0 && Has(r.out, "LINE: the mod's sounds weren't made yet") && Has(r.out, "WARN: " + std::to_string(all) + " of the mod's sounds couldn't be made"),
               "exit %lu: %s", r.code, OneLine(r.out).c_str());

        // 4: gamesounds.exe not there.
        DeleteFileW(cut.c_str());
        r = child(folder, 30);
        slowest = std::max(slowest, BackMs(r.out));
        const bool noneWarn = r.code == 0 && Has(r.out, "WARN: the mod's sounds aren't there, and build\\gamesounds.exe, which makes them from your game, is missing") &&
                              Has(r.out, "What to do: unzip the release again");
        write(names[0]);
        write(names[1]);
        const Ran q = child(folder, 30);
        slowest = std::max(slowest, BackMs(q.out));
        const bool someLine = q.code == 0 && Has(q.out, "LINE: the mod's sounds: 2 in build\\sounds; build\\gamesounds.exe") && Count(q.out, "WARN: ") == 0;
        Report("4", "gamesounds.exe not there: with no clips the problem line and what to do, with clips a line", noneWarn && someLine, "%s || %s",
               OneLine(r.out).c_str(), OneLine(q.out).c_str());
        DeleteFileW(path(names[0]).c_str());
        DeleteFileW(path(names[1]).c_str());

        // 4b: damaged (not a program); 4c: refused by Windows (access denied).
        {
            std::ofstream f(cut, std::ios::binary);
            f << "this is no program: a download cut short";
        }
        const Ran damaged = child(folder, 30);
        CopyFileW(cutter.c_str(), cut.c_str(), FALSE);
        const bool denied = SetAccess(cut, L"D:P(D;;0x20;;;WD)(A;;FA;;;WD)");  // (running it denied: FILE_EXECUTE)
        const Ran refused = child(folder, 30);
        SetAccess(cut, L"D:P(A;;FA;;;WD)");
        Report("4b", "gamesounds.exe damaged: Windows' error said, and to unzip again; refused by Windows (access denied): to allow it",
               Has(damaged.out, "WARN: the mod's sounds aren't there, and build\\gamesounds.exe, which makes them from your game, couldn't be started: it isn't a program Windows can run") &&
                   Has(damaged.out, "unzip the release again") && denied &&
                   Has(refused.out, "couldn't be started: Windows refused to start it (access denied") && Has(refused.out, "allow build\\gamesounds.exe in your antivirus"),
               "denied set %d | %s || %s", denied, OneLine(damaged.out).c_str(), OneLine(refused.out).c_str());

        // 4d: the maker stopped from outside, and one with nowhere to write (a stand-in maker: this program by that name).
        CopyFileW(self.c_str(), cut.c_str(), FALSE);
        SetEnvironmentVariableW(L"SOUNDSMAKETEST_FAKE", L"crash");
        const Ran crashed = child(folder, 30);
        SetEnvironmentVariableW(L"SOUNDSMAKETEST_FAKE", L"nowhere");
        const Ran nowhere = child(folder, 30);
        SetEnvironmentVariableW(L"SOUNDSMAKETEST_FAKE", nullptr);
        CopyFileW(cutter.c_str(), cut.c_str(), FALSE);
        Report("4d", "the maker stopped from outside (0xC0000005): an antivirus most likely, allow it; nowhere to write (its exit 4): its own words, free space or move the folder",
               Has(crashed.out, "WARN: 2 of the mod's sounds couldn't be made (fake_one, fake_two): build\\gamesounds.exe stopped before it finished (exit code 0xC0000005)") &&
                   Has(crashed.out, "allow build\\gamesounds.exe") &&
                   Has(nowhere.out, "there's nowhere to write them (sounds folder: nowhere to write: build\\sounds can't be used (its disk is full)") &&
                   Has(nowhere.out, "free some space on the disk"),
               "%s || %s", OneLine(crashed.out).c_str(), OneLine(nowhere.out).c_str());

        Report("5", "the start never waits: MakeMissing back at once", slowest < 50.0, "%.1f ms at the most", slowest);
    }

    // 7-11: where the maker writes (gamesounds --where, the real maker's own choice; a made-up game's folder with Data\cas.cat).
    if (copied) {
        auto makeGame = [&](const std::wstring& game) {
            soundsdir::MakeFolder(game + L"\\Data");
            std::ofstream(game + L"\\Data\\cas.cat", std::ios::binary) << "made up";
            std::ofstream(game + L"\\bf3.exe", std::ios::binary) << "made up";
        };
        auto makeMod = [&](const std::wstring& build, bool dll) {
            soundsdir::MakeFolder(build);
            CopyFileW(cutter.c_str(), (build + L"\\gamesounds.exe").c_str(), FALSE);
            if (dll)
                std::ofstream(build + L"\\bf3vr.dll", std::ios::binary) << "a stand-in";
        };
        const std::wstring games = folder + L"\\games", game = games + L"\\Battlefield 3", inner = game + L"\\mod\\build";
        makeGame(game);
        makeMod(inner, true);
        const Ran in = where(inner + L"\\gamesounds.exe", game);
        // ... and the maker run as the mod runs it (--missing, none there): never refused, it goes on to the game's (made-up) files.
        const Ran inMake = Run(inner + L"\\gamesounds.exe", L"\"" + inner + L"\\gamesounds.exe\" --missing --game \"" + game + L"\"", inner, 120);
        Report("7", "the mod's folder inside the game's folder: its own build\\sounds there, never refused, nothing else of the game's folder written",
               in.code == 0 && Has(in.out, "sounds folder: " + Narrow(inner) + "\\sounds (build\\sounds, the mod's own folder inside the game's folder") &&
                   !Has(inMake.out, "refusing") && Has(inMake.out, "sounds folder: " + Narrow(inner) + "\\sounds") &&
                   GetFileAttributesW((game + L"\\sounds").c_str()) == INVALID_FILE_ATTRIBUTES,
               "%s || the maker (exit %lu): %s", OneLine(in.out).c_str(), inMake.code, OneLine(FirstLine(inMake.out, "sounds folder:")).c_str());
        makeMod(game, false);
        const Ran top = where(game + L"\\gamesounds.exe", game);
        const std::wstring data = game + L"\\Data\\tools";
        makeMod(data, false);
        const Ran noDll = where(data + L"\\gamesounds.exe", game);
        Report("7b", "the maker in the game's own top folder, or in a folder of the game's without bf3vr.dll: the user's own folder, never the game's",
               Has(top.out, "sounds folder: " + Narrow(user) + " (%LOCALAPPDATA%\\BF3 VR\\sounds, the Windows user's own folder: build\\sounds can't be used (the mod's files lie in the game's own top folder") &&
                   Has(noDll.out, "isn't the mod's build folder (no bf3vr.dll in it)") && GetFileAttributesW((game + L"\\sounds").c_str()) == INVALID_FILE_ATTRIBUTES,
               "%s || %s", OneLine(top.out).c_str(), OneLine(noDll.out).c_str());

        // 8: beside the game, its name holding the game's.
        const std::wstring beside = games + L"\\Battlefield 3 VR\\build";
        makeMod(beside, true);
        const Ran besideRan = where(beside + L"\\gamesounds.exe", game);
        Report("8", "the mod beside the game in \"Battlefield 3 VR\": not inside \"Battlefield 3\", its own build\\sounds",
               besideRan.code == 0 && Has(besideRan.out, "sounds folder: " + Narrow(beside) + "\\sounds (build\\sounds, the mod's own)") &&
                   !soundsdir::Inside(beside, game) && soundsdir::Inside(inner, game),
               "%s", OneLine(besideRan.out).c_str());

        // 9: build\sounds that can't be written.
        const std::wstring fileMod = folder + L"\\filemod";
        makeMod(fileMod, true);
        std::ofstream(fileMod + L"\\sounds", std::ios::binary) << "a file where the folder should be";
        const Ran fileWay = where(fileMod + L"\\gamesounds.exe", L"");
        const std::wstring lockedMod = folder + L"\\lockedmod";
        makeMod(lockedMod, true);
        soundsdir::MakeFolder(lockedMod + L"\\sounds");
        const bool locked = SetAccess(lockedMod + L"\\sounds", L"D:P(D;OICI;0x6;;;WD)(A;OICI;FA;;;WD)");  // (no file or folder made in it)
        const Ran lockedWay = where(lockedMod + L"\\gamesounds.exe", L"");
        SetAccess(lockedMod + L"\\sounds", L"D:P(A;OICI;FA;;;WD)");
        Report("9", "build\\sounds that can't be written (a file in its place; Windows refusing writes, as under Program Files): the user's own folder, Windows' error said",
               Has(fileWay.out, "sounds folder: " + Narrow(user) + " (%LOCALAPPDATA%\\BF3 VR\\sounds") && Has(fileWay.out, "Windows won't let it be written") && locked &&
                   Has(lockedWay.out, "sounds folder: " + Narrow(user)) && Has(lockedWay.out, "error 5"),
               "%s || locked %d: %s", OneLine(fileWay.out).c_str(), locked, OneLine(lockedWay.out).c_str());

        // 10: OneDrive syncing it.
        SetEnvironmentVariableW(L"OneDrive", folder.c_str());
        const Ran oneDrive = where(inner + L"\\gamesounds.exe", L"");
        SetEnvironmentVariableW(L"OneDrive", nullptr);
        Report("10", "OneDrive syncing build\\sounds: the user's own folder", Has(oneDrive.out, "sounds folder: " + Narrow(user)) && Has(oneDrive.out, "OneDrive syncs it"),
               "%s", OneLine(oneDrive.out).c_str());

        // 11: nowhere to write.
        const std::wstring blocked = folder + L"\\local2";
        CreateDirectoryW(blocked.c_str(), nullptr);
        std::ofstream(blocked + L"\\BF3 VR", std::ios::binary) << "a file where the folder should be";
        SetEnvironmentVariableW(L"LOCALAPPDATA", blocked.c_str());
        const Ran nowhereRan = where(fileMod + L"\\gamesounds.exe", L"");
        SetEnvironmentVariableW(L"LOCALAPPDATA", local.c_str());
        Report("11", "nowhere to write (build\\sounds a file, the user's folder a file): exit 4, both reasons said",
               nowhereRan.code == 4 && Has(nowhereRan.out, "sounds folder: nowhere to write: build\\sounds can't be used (Windows won't let it be written") &&
                   Has(nowhereRan.out, "nor %LOCALAPPDATA%\\BF3 VR\\sounds (Windows won't let it be written"),
               "exit %lu: %s", nowhereRan.code, OneLine(nowhereRan.out).c_str());
    }

    // 12: soundsdir.h itself.
    {
        const bool names = soundsdir::Inside(L"C:\\Games\\Battlefield 3\\build", L"C:\\Games\\Battlefield 3") &&
                           soundsdir::Inside(L"c:\\games\\BATTLEFIELD 3", L"C:\\Games\\Battlefield 3\\") &&
                           !soundsdir::Inside(L"C:\\Games\\Battlefield 3 VR\\build", L"C:\\Games\\Battlefield 3") &&
                           !soundsdir::Inside(L"D:\\Games\\Battlefield 3", L"C:\\Games\\Battlefield 3") && !soundsdir::Inside(L"C:\\Games", L"C:\\Games\\Battlefield 3");
        const std::wstring w = folder + L"\\whole";
        soundsdir::MakeFolder(w);
        std::string body(300, 'x');
        std::memcpy(body.data(), "RIFF", 4);
        const unsigned riff = 292;
        std::memcpy(body.data() + 4, &riff, 4);
        std::memcpy(body.data() + 8, "WAVE", 4);
        const DWORD ok = soundsdir::WriteWhole(w + L"\\a.wav", body.data(), body.size());
        const DWORD again = soundsdir::WriteWhole(w + L"\\a.wav", body.data(), body.size());
        CreateDirectoryW((w + L"\\b.wav").c_str(), nullptr);
        const DWORD blocked = soundsdir::WriteWhole(w + L"\\b.wav", body.data(), body.size());
        const bool noPart = GetFileAttributesW((w + L"\\b.wav.part").c_str()) == INVALID_FILE_ATTRIBUTES;
        WriteStandIn(w + L"\\c.wav", "c", true);
        const soundsdir::Choice full = soundsdir::Choose(w, L"", ~0ull);
        Report("12", "soundsdir.h: whole folder names; a clip written whole (and again over itself), or not at all with no .part left; one cut short not whole; a full disk",
               names && !ok && !again && soundsdir::Whole(w + L"\\a.wav") && blocked && noPart && !soundsdir::Whole(w + L"\\c.wav") && full.folder.empty() &&
                   Has(full.why, "its disk is full"),
               "names %d, written %lu, again %lu, blocked %lu (no .part %d), cut short whole %d, full: %s", names, ok, again, blocked, noPart,
               soundsdir::Whole(w + L"\\c.wav"), full.why.c_str());
    }

    // 13: the DLL plays from whichever folder holds a clip.
    if (copied && all >= 2) {
        soundsdir::MakeFolder(user);
        WriteStandIn(path(names[0]), names[0]);
        WriteStandIn(userPath(names[1]), names[1]);
        WriteStandIn(userPath(names[0]), names[0]);  // (in both: counted once)
        const Ran have = Run(copy, L"\"" + copy + L"\" --have " + std::wstring(names[0].begin(), names[0].end()) + L" " + std::wstring(names[1].begin(), names[1].end()) + L" nothere",
                             folder, 20);
        Report("13", "the DLL plays from whichever folder holds a clip: Have from build\\sounds and from the user's own folder, Count over both, once each",
               Has(have.out, "COUNT 2") && Has(have.out, "HAVE " + names[0] + " 1") && Has(have.out, "HAVE " + names[1] + " 1") && Has(have.out, "HAVE nothere 0"),
               "%s", OneLine(have.out).c_str());
    }

    // 13b: a clip cut short in build\sounds (an older maker's, a full disk) and made whole again in the user's own folder: the whole one plays;
    // whole in both, build\sounds's; cut short in both, build\sounds's (made again at the next start); in one alone, that one.
    if (all >= 4) {
        soundsdir::MakeFolder(user);
        WriteStandIn(path(names[2]), names[2], true);
        WriteStandIn(userPath(names[2]), names[2]);
        WriteStandIn(path(names[3]), names[3]);
        WriteStandIn(userPath(names[3]), names[3]);
        const std::wstring cutPlays = soundsdir::FindQuick(sounds, names[2]), wholePlays = soundsdir::FindQuick(sounds, names[3]);
        WriteStandIn(userPath(names[2]), names[2], true);
        const std::wstring bothCut = soundsdir::FindQuick(sounds, names[2]);
        DeleteFileW(path(names[3]).c_str());
        const std::wstring userAlone = soundsdir::FindQuick(sounds, names[3]);
        Report("13b", "a clip cut short in build\\sounds and whole in the user's own folder: the whole one plays; whole in both, build\\sounds's",
               cutPlays == userPath(names[2]) && wholePlays == path(names[3]) && bothCut == path(names[2]) && userAlone == userPath(names[3]),
               "cut short: %s; whole in both: %s; cut in both: %s; user's alone: %s", Narrow(cutPlays).c_str(), Narrow(wholePlays).c_str(),
               Narrow(bothCut).c_str(), Narrow(userAlone).c_str());
    }

    RemoveTree(folder);
    std::printf("%d of %d checks failed\n", g_failed, g_counted);
    return g_failed;
}
