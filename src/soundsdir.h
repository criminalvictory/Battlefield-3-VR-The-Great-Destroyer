#pragma once

// Where the mod's own clips (its sounds, made from the player's own copy of the game) are made and played from. The owner, 2026-12-03, after a
// player's sounds all stayed silent because the mod sat inside the game's folder and the maker refused to write there: "I want those sounds to work
// for everyone". One set of rules for tools/gamesounds.cpp (which makes them) and src/sounds.cpp (which plays them), and in the same words for
// tools/launch_vr.ps1 and tools/report.ps1:
//   1. the mod's own build\sounds, beside gamesounds.exe and bf3vr.dll, first. Inside the game's folder too, when the mod was unzipped there: the
//      mod's own build folder (bf3vr.dll in it) is no folder of the game's, and nothing else of the game's folder is ever written. Not when the
//      maker's folder is the game's own top folder (the mod's files beside bf3.exe) or one of its folders without bf3vr.dll: not the mod's own.
//   2. else the Windows user's own folder, %LOCALAPPDATA%\BF3 VR\sounds: when build\sounds can't be written (the mod under Program Files without
//      administrator rights, a read-only folder, Windows Security's Controlled folder access, a full disk), or OneDrive syncs it (its files can be
//      kept online only, and fail to open with no connection).
// A clip plays from whichever holds it whole (build\sounds first). One cut short (the game closed, or a disk full, as it was written) counts as not
// there, and is made again; each clip is written whole or not at all (a .part file, moved into place).

#include <windows.h>

#include <cstring>
#include <cwctype>
#include <string>
#include <vector>

namespace soundsdir {

// The bytes the clips may take, with room to spare (the whole set: about 7 MB).
constexpr unsigned long long kNeed = 32ull << 20;

inline std::wstring Lower(std::wstring s) {
    for (wchar_t& c : s)
        c = static_cast<wchar_t>(std::towlower(c));
    return s;
}

// The path made full, with \ only, and no \ at its end (but a drive's own, "C:\").
inline std::wstring Full(const std::wstring& path) {
    if (path.empty())
        return {};
    std::vector<wchar_t> buffer(32768);
    const DWORD n = GetFullPathNameW(path.c_str(), static_cast<DWORD>(buffer.size()), buffer.data(), nullptr);
    std::wstring s = n && n < buffer.size() ? std::wstring(buffer.data(), n) : path;
    for (wchar_t& c : s)
        if (c == L'/')
            c = L'\\';
    while (s.size() > 3 && s.back() == L'\\')
        s.pop_back();
    return s;
}

// Whether path is root itself or inside it, by whole folder names: "D:\Games\Battlefield 3 VR" isn't inside "D:\Games\Battlefield 3" (before
// 2026-12-03 gamesounds.exe took it for so, a name holding the other's, and refused to make a clip).
inline bool Inside(const std::wstring& path, const std::wstring& root) {
    if (path.empty() || root.empty())
        return false;
    const std::wstring p = Lower(Full(path)), r = Lower(Full(root));
    if (p.size() < r.size() || p.compare(0, r.size(), r) != 0)
        return false;
    return p.size() == r.size() || p[r.size()] == L'\\' || r.back() == L'\\';
}

inline std::wstring Env(const wchar_t* name) {
    std::vector<wchar_t> value(32768);
    const DWORD n = GetEnvironmentVariableW(name, value.data(), static_cast<DWORD>(value.size()));
    return n && n < value.size() ? std::wstring(value.data(), n) : std::wstring();
}

// The Windows user's own folder of the mod's: %LOCALAPPDATA%\BF3 VR (from %USERPROFILE%\AppData\Local without it); empty without either.
inline std::wstring UserRoot() {
    std::wstring base = Env(L"LOCALAPPDATA");
    if (base.empty()) {
        const std::wstring home = Env(L"USERPROFILE");
        if (!home.empty())
            base = home + L"\\AppData\\Local";
    }
    return base.empty() ? std::wstring() : Full(base) + L"\\BF3 VR";
}
inline std::wstring UserFolder() {
    const std::wstring root = UserRoot();
    return root.empty() ? root : root + L"\\sounds";
}

// The OneDrive folder the path lies in (OneDrive's own variables: OneDrive, OneDriveConsumer, OneDriveCommercial), or empty.
inline std::wstring OneDriveOf(const std::wstring& path) {
    for (const wchar_t* name : {L"OneDrive", L"OneDriveConsumer", L"OneDriveCommercial"}) {
        const std::wstring root = Env(name);
        if (root.size() > 3 && Inside(path, root))
            return root;
    }
    return {};
}

// Windows' own words for an error, one line, no full stop, with its number.
inline std::string ErrorWords(DWORD code) {
    char text[512] = {};
    const DWORD n = FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, nullptr, code, MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US), text,
                                   sizeof(text), nullptr);
    std::string s(text, n);
    while (!s.empty() && (s.back() == '\n' || s.back() == '\r' || s.back() == ' ' || s.back() == '.'))
        s.pop_back();
    return "error " + std::to_string(code) + (s.empty() ? std::string() : ": " + s);
}

// A clip's file in a folder.
inline std::wstring ClipFile(const std::wstring& folder, const std::string& name) {
    std::wstring w = folder + L"\\";
    for (char c : name)
        w += static_cast<wchar_t>(static_cast<unsigned char>(c));
    return w + L".wav";
}

// A clip there and whole: a wave file whose RIFF header's size the file holds, more than a header.
inline bool Whole(const std::wstring& file) {
    const HANDLE h = CreateFileW(file.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING,
                                 FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE)
        return false;
    LARGE_INTEGER size{};
    GetFileSizeEx(h, &size);
    unsigned char head[12] = {};
    DWORD got = 0;
    const bool read = ReadFile(h, head, sizeof(head), &got, nullptr) && got == sizeof(head);
    CloseHandle(h);
    if (!read || size.QuadPart <= 44 || std::memcmp(head, "RIFF", 4) != 0 || std::memcmp(head + 8, "WAVE", 4) != 0)
        return false;
    const unsigned long long riff = static_cast<unsigned long long>(head[4]) | (static_cast<unsigned long long>(head[5]) << 8) |
                                    (static_cast<unsigned long long>(head[6]) << 16) | (static_cast<unsigned long long>(head[7]) << 24);
    return riff + 8 <= static_cast<unsigned long long>(size.QuadPart);
}

// The clip's file: build\sounds's (modSounds) when whole there, else the user folder's when whole there; empty: in neither.
inline std::wstring Find(const std::wstring& modSounds, const std::string& name) {
    const std::wstring a = ClipFile(modSounds, name);
    if (Whole(a))
        return a;
    const std::wstring user = UserFolder();
    if (!user.empty() && Lower(Full(user)) != Lower(Full(modSounds))) {
        const std::wstring b = ClipFile(user, name);
        if (Whole(b))
            return b;
    }
    return {};
}

// The same by Windows' file records alone, no file opened (cheap enough for the game's frame, where the hands ask whether a clip is there at a
// landing or a reload): there and more than a wave file's header, build\sounds's first. A clip cut short passes this one; the maker's --missing
// (Whole) finds it and makes it again at the next start. Held in both folders (an older maker's clip cut short in build\sounds, made whole again
// in the user's folder when build\sounds couldn't be written): build\sounds's is opened and read (Whole), and the user folder's played when
// build\sounds's is cut short. Only then: a clip in one folder costs no file opened.
inline std::wstring FindQuick(const std::wstring& modSounds, const std::string& name) {
    auto there = [](const std::wstring& file) {
        WIN32_FILE_ATTRIBUTE_DATA info;
        return GetFileAttributesExW(file.c_str(), GetFileExInfoStandard, &info) && !(info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
               (info.nFileSizeHigh || info.nFileSizeLow > 44);
    };
    const std::wstring a = ClipFile(modSounds, name);
    const bool inMod = there(a);
    const std::wstring user = UserFolder();
    if (!user.empty() && Lower(Full(user)) != Lower(Full(modSounds))) {
        const std::wstring b = ClipFile(user, name);
        if (there(b)) {
            if (inMod && Whole(a))
                return a;
            if (!inMod || Whole(b))
                return b;
        }
    }
    return inMod ? a : std::wstring();
}

// The clips whole in a folder: their names, lower case, without .wav.
inline std::vector<std::string> WholeIn(const std::wstring& folder) {
    std::vector<std::string> names;
    WIN32_FIND_DATAW d{};
    const HANDLE h = FindFirstFileW((folder + L"\\*.wav").c_str(), &d);
    if (h == INVALID_HANDLE_VALUE)
        return names;
    do {
        if (d.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
            continue;
        std::wstring n = d.cFileName;
        if (n.size() < 5 || Lower(n.substr(n.size() - 4)) != L".wav" || !Whole(folder + L"\\" + n))
            continue;
        std::string name;
        for (wchar_t c : Lower(n.substr(0, n.size() - 4)))
            name += c < 128 ? static_cast<char>(c) : '?';
        names.push_back(name);
    } while (FindNextFileW(h, &d));
    FindClose(h);
    return names;
}

// The folder made, with the ones above it. 0, or Windows' error.
inline DWORD MakeFolder(const std::wstring& folder) {
    const std::wstring f = Full(folder);
    for (size_t at = f.find(L'\\', 3); ; at = f.find(L'\\', at + 1)) {
        const std::wstring part = at == std::wstring::npos ? f : f.substr(0, at);
        if (!CreateDirectoryW(part.c_str(), nullptr)) {
            const DWORD e = GetLastError();
            const DWORD a = GetFileAttributesW(part.c_str());
            if (e != ERROR_ALREADY_EXISTS || a == INVALID_FILE_ATTRIBUTES || !(a & FILE_ATTRIBUTE_DIRECTORY))
                if (at == std::wstring::npos || e != ERROR_ACCESS_DENIED)  // (a drive's top folders may refuse to be made again)
                    return e == ERROR_ALREADY_EXISTS ? ERROR_DIRECTORY : e;
        }
        if (at == std::wstring::npos)
            return 0;
    }
}

// Whether the folder can be written: made, a small file written in it and removed. 0, or Windows' error.
inline DWORD CanWrite(const std::wstring& folder) {
    if (const DWORD e = MakeFolder(folder))
        return e;
    const std::wstring probe = Full(folder) + L"\\.bf3vr-write-test";
    const HANDLE h = CreateFileW(probe.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_TEMPORARY | FILE_FLAG_DELETE_ON_CLOSE, nullptr);
    if (h == INVALID_HANDLE_VALUE)
        return GetLastError();
    static const char kBytes[4096] = {};
    DWORD wrote = 0;
    const bool ok = WriteFile(h, kBytes, sizeof(kBytes), &wrote, nullptr) && wrote == sizeof(kBytes);
    const DWORD e = ok ? 0 : GetLastError();
    CloseHandle(h);
    return e;
}

// The bytes free on the folder's disk (asked of the folder, or of the nearest one above it that's there); ~0 when Windows doesn't say.
inline unsigned long long FreeBytes(const std::wstring& folder) {
    std::wstring f = Full(folder);
    for (;;) {
        ULARGE_INTEGER free{};
        if (GetDiskFreeSpaceExW((f + L"\\").c_str(), &free, nullptr, nullptr))
            return free.QuadPart;
        const size_t at = f.find_last_of(L'\\');
        if (at == std::wstring::npos || at < 3)
            return ~0ull;
        f.resize(at);
    }
}

struct Choice {
    std::wstring folder;    // where to write the clips (empty: nowhere)
    bool user = false;      // the Windows user's own folder
    std::string why;        // in plain words
    std::string modNo;      // why build\sounds isn't used (empty: it is)
    std::string userNo;     // why the user's folder can't be either (with nowhere)
};

// Where gamesounds.exe writes: modDir its own folder (the mod's build folder), game the game's top folder (empty: not known), need the bytes
// the clips may take.
inline Choice Choose(const std::wstring& modDir, const std::wstring& game, unsigned long long need = kNeed) {
    Choice c;
    const std::wstring mod = Full(modDir), primary = mod + L"\\sounds";
    const bool inGame = !game.empty() && Inside(mod, game);
    if (inGame && Lower(mod) == Lower(Full(game)))
        c.modNo = "the mod's files lie in the game's own top folder, beside bf3.exe, so it has no folder of its own there";
    else if (inGame && GetFileAttributesW((mod + L"\\bf3vr.dll").c_str()) == INVALID_FILE_ATTRIBUTES)
        c.modNo = "this folder inside the game's folder isn't the mod's build folder (no bf3vr.dll in it)";
    else if (!OneDriveOf(primary).empty())
        c.modNo = "OneDrive syncs it, and can keep its files online only";
    else if (FreeBytes(primary) < need)
        c.modNo = "its disk is full";
    else if (const DWORD e = CanWrite(primary))
        c.modNo = "Windows won't let it be written: " + ErrorWords(e);
    if (c.modNo.empty()) {
        c.folder = primary;
        c.why = inGame ? "build\\sounds, the mod's own folder inside the game's folder (nothing else of the game's folder is touched)" : "build\\sounds, the mod's own";
        return c;
    }
    const std::wstring user = UserFolder();
    if (user.empty())
        c.userNo = "the Windows user's folder isn't known (no LOCALAPPDATA)";
    else if (!game.empty() && Inside(user, game))
        c.userNo = "it's inside the game's folder";
    else if (FreeBytes(user) < need)
        c.userNo = "its disk is full";
    else if (const DWORD e = CanWrite(user))
        c.userNo = "Windows won't let it be written: " + ErrorWords(e);
    if (c.userNo.empty()) {
        c.folder = user;
        c.user = true;
        c.why = "%LOCALAPPDATA%\\BF3 VR\\sounds, the Windows user's own folder: build\\sounds can't be used (" + c.modNo + ")";
        return c;
    }
    c.why = "nowhere to write: build\\sounds can't be used (" + c.modNo + "), nor %LOCALAPPDATA%\\BF3 VR\\sounds (" + c.userNo + ")";
    return c;
}

// A clip written whole or not at all: into <file>.part, then moved over <file> (an antivirus' brief hold of a new file waited out, up to 2 s);
// the .part removed on any failure, so a clip is never there half written. 0, or Windows' error.
inline DWORD WriteWhole(const std::wstring& file, const void* data, size_t size) {
    const std::wstring part = file + L".part";
    const HANDLE h = CreateFileW(part.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE)
        return GetLastError();
    DWORD wrote = 0;
    bool ok = WriteFile(h, data, static_cast<DWORD>(size), &wrote, nullptr) && wrote == size;
    DWORD e = ok ? 0 : GetLastError();
    if (ok && !FlushFileBuffers(h)) {
        ok = false;
        e = GetLastError();
    }
    CloseHandle(h);
    for (int i = 0; ok && i < 40; ++i) {
        if (MoveFileExW(part.c_str(), file.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
            return 0;
        e = GetLastError();
        if (e != ERROR_ACCESS_DENIED && e != ERROR_SHARING_VIOLATION && e != ERROR_LOCK_VIOLATION)
            break;
        Sleep(50);
    }
    DeleteFileW(part.c_str());
    return e ? e : ERROR_WRITE_FAULT;
}

}  // namespace soundsdir
