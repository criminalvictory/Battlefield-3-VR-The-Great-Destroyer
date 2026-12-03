#pragma once

// The OpenXR runtime and API layers checked before the OpenXR loader takes them (a player's report, 2026-12-03: Luca72 on a
// Quest 3 through Virtual Desktop got "xrCreateInstance failed: ? (-32)" every 5 s and nothing said why; the owner: "Make the
// mod check itself"). This header holds the parts that need nothing of Windows, so tools/xrchecktest.cpp runs them offline:
//   - a JSON reader, as lenient as the loader's own (jsoncpp's defaults: a byte-order mark, comments, anything after the root);
//   - a runtime's and an API layer's manifest read by the loader's own rules (build\_deps\openxr-src\src\loader\manifest_file.cpp,
//     release 1.1.38, the loader linked into the mod);
//   - where the loader looks for the library a manifest names;
//   - a program file's header: whether it's a 32-bit one, and the DLLs it needs (its import table);
//   - what the loader's results and Windows' load errors mean, in plain words;
//   - which of the loader's own lines (XR_LOADER_DEBUG=all) are about finding and loading the runtime and the layers.
// What the loader does, read from its source (it decides what the words here say):
//   - xrCreateInstance's XR_ERROR_RUNTIME_UNAVAILABLE (-51): no runtime loaded: its manifest missing, unreadable or invalid, or its
//     library wouldn't load (RuntimeInterface::LoadRuntime turns every failure into -51, and says "failed to load a runtime"). Or the
//     runtime loaded and answered -51 itself (passed through: not ready yet), with no such line (LoaderCouldntLoadRuntime tells which).
//   - XR_ERROR_FILE_ACCESS_ERROR (-32): the runtime DID load, and then an API layer's library (another program's OpenXR add-on,
//     registered for every OpenXR program of this bitness) failed to load, with no layer loaded after it
//     (ApiLayerInterface::LoadApiLayers). Its line about it is a warning, which went only to std::cout: lost in a game, until the mod
//     caught std::cout too (xrcheck.cpp CaptureLoader).

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <string>
#include <utility>
#include <vector>

namespace xrcheck {

// ---------------------------------------------------------------------------------------------------------- JSON

struct Json {
    enum Kind { kNull, kBool, kNumber, kString, kArray, kObject } kind = kNull;
    bool boolean = false;
    double number = 0.0;
    std::string text;  // a string's, UTF-8
    std::vector<Json> items;
    std::vector<std::pair<std::string, Json>> members;
    // A member by its name (the last of that name, as jsoncpp keeps it); null when there's none or this isn't an object.
    const Json* Member(const char* name) const {
        if (kind != kObject)
            return nullptr;
        for (size_t i = members.size(); i-- > 0;)
            if (members[i].first == name)
                return &members[i].second;
        return nullptr;
    }
    bool IsString() const { return kind == kString; }
};

class JsonReader {
public:
    explicit JsonReader(const std::string& text) : s_(text) {}
    // The root value; error says where it went wrong ("line 3: a string isn't closed").
    bool Read(Json& out, std::string& error) {
        if (s_.size() >= 3 && static_cast<unsigned char>(s_[0]) == 0xEF && static_cast<unsigned char>(s_[1]) == 0xBB &&
            static_cast<unsigned char>(s_[2]) == 0xBF)
            at_ = 3;
        if (!Value(out, 0)) {
            error = "line " + std::to_string(Line()) + ": " + error_;
            return false;
        }
        return true;  // (anything after the root value is let be, as jsoncpp's defaults do)
    }

private:
    const std::string& s_;
    size_t at_ = 0;
    std::string error_;

    int Line() const {
        int line = 1;
        for (size_t i = 0; i < at_ && i < s_.size(); ++i)
            line += s_[i] == '\n';
        return line;
    }
    bool Fail(const char* why) {
        error_ = why;
        return false;
    }
    void Space() {
        for (;;) {
            while (at_ < s_.size() && (s_[at_] == ' ' || s_[at_] == '\t' || s_[at_] == '\r' || s_[at_] == '\n'))
                ++at_;
            if (at_ + 1 < s_.size() && s_[at_] == '/' && s_[at_ + 1] == '/') {
                while (at_ < s_.size() && s_[at_] != '\n')
                    ++at_;
                continue;
            }
            if (at_ + 1 < s_.size() && s_[at_] == '/' && s_[at_ + 1] == '*') {
                const size_t end = s_.find("*/", at_ + 2);
                at_ = end == std::string::npos ? s_.size() : end + 2;
                continue;
            }
            return;
        }
    }
    static void Utf8(uint32_t c, std::string& out) {
        if (c < 0x80) {
            out += static_cast<char>(c);
        } else if (c < 0x800) {
            out += static_cast<char>(0xC0 | (c >> 6));
            out += static_cast<char>(0x80 | (c & 0x3F));
        } else if (c < 0x10000) {
            out += static_cast<char>(0xE0 | (c >> 12));
            out += static_cast<char>(0x80 | ((c >> 6) & 0x3F));
            out += static_cast<char>(0x80 | (c & 0x3F));
        } else {
            out += static_cast<char>(0xF0 | (c >> 18));
            out += static_cast<char>(0x80 | ((c >> 12) & 0x3F));
            out += static_cast<char>(0x80 | ((c >> 6) & 0x3F));
            out += static_cast<char>(0x80 | (c & 0x3F));
        }
    }
    bool Hex4(uint32_t& v) {
        if (at_ + 4 > s_.size())
            return false;
        v = 0;
        for (int i = 0; i < 4; ++i) {
            const char c = s_[at_++];
            v <<= 4;
            if (c >= '0' && c <= '9')
                v |= static_cast<uint32_t>(c - '0');
            else if (c >= 'a' && c <= 'f')
                v |= static_cast<uint32_t>(c - 'a' + 10);
            else if (c >= 'A' && c <= 'F')
                v |= static_cast<uint32_t>(c - 'A' + 10);
            else
                return false;
        }
        return true;
    }
    bool String(std::string& out) {
        ++at_;  // the opening quote
        for (;;) {
            if (at_ >= s_.size())
                return Fail("a string isn't closed");
            const char c = s_[at_++];
            if (c == '"')
                return true;
            if (c != '\\') {
                out += c;
                continue;
            }
            if (at_ >= s_.size())
                return Fail("a string isn't closed");
            const char e = s_[at_++];
            switch (e) {
            case '"': out += '"'; break;
            case '\\': out += '\\'; break;
            case '/': out += '/'; break;
            case 'b': out += '\b'; break;
            case 'f': out += '\f'; break;
            case 'n': out += '\n'; break;
            case 'r': out += '\r'; break;
            case 't': out += '\t'; break;
            case 'u': {
                uint32_t c1 = 0;
                if (!Hex4(c1))
                    return Fail("a \\u in a string isn't followed by four hex digits");
                if (c1 >= 0xD800 && c1 <= 0xDBFF && at_ + 1 < s_.size() && s_[at_] == '\\' && s_[at_ + 1] == 'u') {
                    at_ += 2;
                    uint32_t c2 = 0;
                    if (!Hex4(c2))
                        return Fail("a \\u in a string isn't followed by four hex digits");
                    if (c2 >= 0xDC00 && c2 <= 0xDFFF)
                        c1 = 0x10000 + ((c1 - 0xD800) << 10) + (c2 - 0xDC00);
                }
                Utf8(c1, out);
                break;
            }
            default:
                // (Most often a Windows path written with single backslashes: "C:\Program Files\..." is no valid manifest.)
                return Fail("a backslash in a string isn't one of JSON's escapes (a path needs \\\\ for each \\)");
            }
        }
    }
    bool Word(const char* word) {
        const size_t n = std::strlen(word);
        if (s_.compare(at_, n, word) != 0)
            return false;
        at_ += n;
        return true;
    }
    bool Value(Json& v, int depth) {
        if (depth > 256)
            return Fail("nested too deep");
        Space();
        if (at_ >= s_.size())
            return Fail("it ends where a value was expected");
        const char c = s_[at_];
        if (c == '{') {
            ++at_;
            v.kind = Json::kObject;
            Space();
            if (at_ < s_.size() && s_[at_] == '}') {
                ++at_;
                return true;
            }
            for (;;) {
                Space();
                if (at_ >= s_.size() || s_[at_] != '"')
                    return Fail("a member's name isn't a string in quotes");
                std::string name;
                if (!String(name))
                    return false;
                Space();
                if (at_ >= s_.size() || s_[at_] != ':')
                    return Fail("a ':' is missing after a member's name");
                ++at_;
                Json member;
                if (!Value(member, depth + 1))
                    return false;
                v.members.emplace_back(std::move(name), std::move(member));
                Space();
                if (at_ < s_.size() && s_[at_] == ',') {
                    ++at_;
                    continue;
                }
                if (at_ < s_.size() && s_[at_] == '}') {
                    ++at_;
                    return true;
                }
                return Fail("a ',' or '}' is missing between an object's members");
            }
        }
        if (c == '[') {
            ++at_;
            v.kind = Json::kArray;
            Space();
            if (at_ < s_.size() && s_[at_] == ']') {
                ++at_;
                return true;
            }
            for (;;) {
                Json item;
                if (!Value(item, depth + 1))
                    return false;
                v.items.push_back(std::move(item));
                Space();
                if (at_ < s_.size() && s_[at_] == ',') {
                    ++at_;
                    continue;
                }
                if (at_ < s_.size() && s_[at_] == ']') {
                    ++at_;
                    return true;
                }
                return Fail("a ',' or ']' is missing between an array's items");
            }
        }
        if (c == '"') {
            v.kind = Json::kString;
            return String(v.text);
        }
        if (Word("true")) {
            v.kind = Json::kBool;
            v.boolean = true;
            return true;
        }
        if (Word("false")) {
            v.kind = Json::kBool;
            return true;
        }
        if (Word("null"))
            return true;
        if (c == '-' || (c >= '0' && c <= '9')) {
            const size_t from = at_;
            if (s_[at_] == '-')
                ++at_;
            while (at_ < s_.size() && ((s_[at_] >= '0' && s_[at_] <= '9') || s_[at_] == '.' || s_[at_] == 'e' || s_[at_] == 'E' ||
                                      s_[at_] == '+' || s_[at_] == '-'))
                ++at_;
            v.kind = Json::kNumber;
            v.number = std::strtod(s_.substr(from, at_ - from).c_str(), nullptr);
            return true;
        }
        return Fail("a value isn't JSON (an object, an array, a string in quotes, a number, true, false or null)");
    }
};

inline bool ParseJson(const std::string& text, Json& out, std::string& error) {
    out = Json{};
    return JsonReader(text).Read(out, error);
}

// ---------------------------------------------------------------------------------------------------------- manifests

// "%u.%u.%u" as the loader reads file_format_version (sscanf: leading digits only, anything after the third number let be).
inline int ReadVersion(const std::string& text, unsigned v[3], int most) {
    int fields = 0;
    size_t at = 0;
    while (at < text.size() && (text[at] == ' ' || text[at] == '\t'))
        ++at;
    for (; fields < most; ++fields) {
        if (at >= text.size() || text[at] < '0' || text[at] > '9')
            break;
        unsigned n = 0;
        while (at < text.size() && text[at] >= '0' && text[at] <= '9')
            n = n * 10 + static_cast<unsigned>(text[at++] - '0');
        v[fields] = n;
        if (fields + 1 < most) {
            if (at >= text.size() || text[at] != '.') {
                ++fields;
                break;
            }
            ++at;
        }
    }
    return fields;
}

struct Manifest {
    bool valid = false;        // the loader takes it
    std::string problem;       // why not, in plain words
    bool skippedQuietly = false;  // a layer the loader passes over without failing (turned off, a version it doesn't know)
    std::string name;          // runtime.name, or api_layer.name
    std::string libraryPath;   // as written (UTF-8)
    std::string disableEnv, enableEnv;  // an implicit layer's
};

inline bool ValidFormat(const Json& root, Manifest& m) {
    const Json* format = root.Member("file_format_version");
    if (!format || !format->IsString()) {
        m.problem = "it has no \"file_format_version\" (it isn't an OpenXR manifest)";
        return false;
    }
    unsigned v[3] = {};
    if (ReadVersion(format->text, v, 3) != 3 || v[0] != 1 || v[1] != 0 || v[2] != 0) {
        m.problem = "its \"file_format_version\" is \"" + format->text + "\", and the OpenXR loader reads only 1.0.0";
        return false;
    }
    return true;
}

// A runtime's manifest (steamxr_win32.json, virtualdesktop-openxr-32.json...) as RuntimeManifestFile::CreateIfValid takes it.
inline Manifest RuntimeManifest(const std::string& text) {
    Manifest m;
    Json root;
    std::string error;
    if (!ParseJson(text, root, error)) {
        m.problem = "it isn't valid JSON (" + error + ")";
        return m;
    }
    if (root.kind != Json::kObject) {
        m.problem = "it isn't a JSON object";
        return m;
    }
    if (!ValidFormat(root, m))
        return m;
    const Json* runtime = root.Member("runtime");
    if (!runtime || runtime->kind != Json::kObject) {
        m.problem = "it has no \"runtime\" part";
        return m;
    }
    const Json* library = runtime->Member("library_path");
    if (!library || !library->IsString()) {
        m.problem = "its \"runtime\" names no \"library_path\" (the program file the runtime is)";
        return m;
    }
    if (const Json* name = runtime->Member("name"); name && name->IsString())
        m.name = name->text;
    m.libraryPath = library->text;
    m.valid = true;
    return m;
}

// An API layer's manifest as ApiLayerManifestFile::CreateIfValid takes it. envSet: whether an environment variable is set (the
// game's own environment), for an implicit layer's enable_environment and disable_environment.
template <class EnvSet>
Manifest LayerManifest(const std::string& text, bool implicit, EnvSet envSet) {
    Manifest m;
    Json root;
    std::string error;
    if (!ParseJson(text, root, error)) {
        m.problem = "it isn't valid JSON (" + error + "): the OpenXR loader passes it over";
        m.skippedQuietly = true;
        return m;
    }
    if (root.kind != Json::kObject || !ValidFormat(root, m)) {
        if (m.problem.empty())
            m.problem = "it isn't a JSON object";
        m.problem += ": the OpenXR loader passes it over";
        m.skippedQuietly = true;
        return m;
    }
    const Json* layer = root.Member("api_layer");
    const Json *name = layer ? layer->Member("name") : nullptr, *api = layer ? layer->Member("api_version") : nullptr,
               *library = layer ? layer->Member("library_path") : nullptr,
               *impl = layer ? layer->Member("implementation_version") : nullptr;
    if (!layer || layer->kind != Json::kObject || !name || !name->IsString() || !api || !api->IsString() || !library ||
        !library->IsString() || !impl || !impl->IsString()) {
        m.problem = "its \"api_layer\" part lacks a name, api_version, library_path or implementation_version: the OpenXR loader passes it over";
        m.skippedQuietly = true;
        return m;
    }
    m.name = name->text;
    m.libraryPath = library->text;
    if (implicit) {
        const Json* disable = layer->Member("disable_environment");
        if (!disable || !disable->IsString()) {
            m.problem = "it names no \"disable_environment\", which an implicit layer must: the OpenXR loader passes it over";
            m.skippedQuietly = true;
            return m;
        }
        m.disableEnv = disable->text;
        if (const Json* enable = layer->Member("enable_environment"); enable && enable->IsString())
            m.enableEnv = enable->text;
        if (!m.enableEnv.empty() && !envSet(m.enableEnv)) {
            m.problem = "it's on only with " + m.enableEnv + " set, and it isn't here: the OpenXR loader passes it over";
            m.skippedQuietly = true;
            return m;
        }
        if (envSet(m.disableEnv)) {
            m.problem = "turned off in this game (" + m.disableEnv + " is set): the OpenXR loader passes it over";
            m.skippedQuietly = true;
            return m;
        }
    }
    unsigned v[3] = {};
    if (ReadVersion(api->text, v, 2) != 2 || (v[0] == 0 && v[1] == 0) || v[0] > 1) {
        m.problem = "its api_version \"" + api->text + "\" isn't one the OpenXR loader takes: it passes it over";
        m.skippedQuietly = true;
        return m;
    }
    m.valid = true;
    return m;
}

// ---------------------------------------------------------------------------------------------------------- the library's place

struct Library {
    std::wstring path;      // where the loader looks for it
    bool bareName = false;  // a name alone: Windows' usual search for DLLs finds it (or not)
};

// The loader's own rule: a library_path with no \ or / is a file's name alone; an absolute one is taken as it is; any other is
// relative to the manifest's own folder.
inline Library ResolveLibrary(const std::wstring& manifest, const std::wstring& libraryPath) {
    Library l;
    if (libraryPath.find_first_of(L"\\/") == std::wstring::npos) {
        l.path = libraryPath;
        l.bareName = true;
        return l;
    }
    const std::filesystem::path lib(libraryPath);
    if (lib.is_absolute()) {
        l.path = libraryPath;
        return l;
    }
    l.path = (std::filesystem::path(manifest).parent_path() / lib).wstring();
    return l;
}

// ---------------------------------------------------------------------------------------------------------- program files

constexpr uint16_t kMachineX86 = 0x014C, kMachineX64 = 0x8664, kMachineArm64 = 0xAA64, kMachineArm = 0x01C4;

struct Pe {
    bool program = false;   // an MZ file with a PE header
    uint16_t machine = 0;   // what it's built for
    std::vector<std::string> imports;  // the DLLs its import table names (with wantImports)
};

inline uint16_t Le16(const unsigned char* p) { return static_cast<uint16_t>(p[0] | (p[1] << 8)); }
inline uint32_t Le32(const unsigned char* p) {
    return static_cast<uint32_t>(p[0]) | (static_cast<uint32_t>(p[1]) << 8) | (static_cast<uint32_t>(p[2]) << 16) |
           (static_cast<uint32_t>(p[3]) << 24);
}

// A program file's header from its first bytes (4 KB hold it); with wantImports the whole file, for its import table.
inline Pe ReadPe(const unsigned char* data, size_t size, bool wantImports) {
    Pe pe;
    if (!data || size < 0x40 || data[0] != 'M' || data[1] != 'Z')
        return pe;
    const uint32_t nt = Le32(data + 0x3C);
    if (nt > size || size - nt < 24 || std::memcmp(data + nt, "PE\0\0", 4) != 0)
        return pe;
    pe.program = true;
    pe.machine = Le16(data + nt + 4);
    if (!wantImports)
        return pe;
    const uint16_t sections = Le16(data + nt + 6), optionalSize = Le16(data + nt + 20);
    const size_t optional = nt + 24;
    if (optional + 2 > size)
        return pe;
    const uint16_t magic = Le16(data + optional);
    const size_t countAt = optional + (magic == 0x20B ? 108 : 92), dirs = optional + (magic == 0x20B ? 112 : 96);
    if (countAt + 4 > size || Le32(data + countAt) < 2 || dirs + 16 > size)
        return pe;
    const uint32_t importRva = Le32(data + dirs + 8);
    const size_t table = optional + optionalSize;
    auto offsetOf = [&](uint32_t rva, size_t& out) {
        for (uint16_t i = 0; i < sections; ++i) {
            const size_t s = table + static_cast<size_t>(i) * 40;
            if (s + 40 > size)
                return false;
            const uint32_t va = Le32(data + s + 12), vsize = Le32(data + s + 8), raw = Le32(data + s + 16), rawAt = Le32(data + s + 20);
            const uint32_t span = vsize > raw ? vsize : raw;
            if (rva >= va && rva - va < span) {
                out = static_cast<size_t>(rawAt) + (rva - va);
                return out < size;
            }
        }
        return false;
    };
    size_t at = 0;
    if (!importRva || !offsetOf(importRva, at))
        return pe;
    for (int n = 0; n < 512 && at + 20 <= size; ++n, at += 20) {
        const uint32_t nameRva = Le32(data + at + 12);
        if (!nameRva && !Le32(data + at) && !Le32(data + at + 16))
            break;
        size_t nameAt = 0;
        if (!nameRva || !offsetOf(nameRva, nameAt))
            continue;
        std::string name;
        while (nameAt < size && data[nameAt] && name.size() < 260)
            name += static_cast<char>(data[nameAt++]);
        if (!name.empty())
            pe.imports.push_back(std::move(name));
    }
    return pe;
}

inline const char* MachineWords(uint16_t machine) {
    switch (machine) {
    case kMachineX86: return "32-bit (x86)";
    case kMachineX64: return "64-bit (x64)";
    case kMachineArm64: return "64-bit ARM (ARM64)";
    case kMachineArm: return "32-bit ARM";
    default: return "for another kind of processor";
    }
}

// Whether an import is one Windows provides by an API set's name (api-ms-win-..., ext-ms-...): never a file to be found.
inline bool ApiSet(const std::string& name) {
    auto starts = [&](const char* p) {
        const size_t n = std::strlen(p);
        if (name.size() < n)
            return false;
        for (size_t i = 0; i < n; ++i)
            if ((name[i] | 0x20) != p[i])
                return false;
        return true;
    };
    return starts("api-ms-") || starts("ext-ms-");
}

// The Microsoft Visual C++ runtime's own DLLs (the Redistributable installs them, 32-bit ones in SysWOW64).
inline bool VcRuntime(const std::string& name) {
    std::string low;
    for (char c : name)
        low += static_cast<char>(c >= 'A' && c <= 'Z' ? c + 32 : c);
    return low.rfind("vcruntime14", 0) == 0 || low.rfind("msvcp14", 0) == 0 || low.rfind("concrt14", 0) == 0 ||
           low.rfind("vccorlib14", 0) == 0 || low.rfind("vcomp14", 0) == 0 || low.rfind("vcamp14", 0) == 0;
}

// ---------------------------------------------------------------------------------------------------------- words

// The OpenXR results the loader and a runtime give at the start, by name (xrResultToString needs an instance, which there isn't
// when xrCreateInstance failed: "?" was all the log said).
inline const char* ResultName(int result) {
    switch (result) {
    case 0: return "XR_SUCCESS";
    case -1: return "XR_ERROR_VALIDATION_FAILURE";
    case -2: return "XR_ERROR_RUNTIME_FAILURE";
    case -3: return "XR_ERROR_OUT_OF_MEMORY";
    case -4: return "XR_ERROR_API_VERSION_UNSUPPORTED";
    case -6: return "XR_ERROR_INITIALIZATION_FAILED";
    case -7: return "XR_ERROR_FUNCTION_UNSUPPORTED";
    case -9: return "XR_ERROR_EXTENSION_NOT_PRESENT";
    case -10: return "XR_ERROR_LIMIT_REACHED";
    case -13: return "XR_ERROR_INSTANCE_LOST";
    case -17: return "XR_ERROR_SESSION_LOST";
    case -32: return "XR_ERROR_FILE_ACCESS_ERROR";
    case -33: return "XR_ERROR_FILE_CONTENTS_INVALID";
    case -34: return "XR_ERROR_FORM_FACTOR_UNSUPPORTED";
    case -35: return "XR_ERROR_FORM_FACTOR_UNAVAILABLE";
    case -36: return "XR_ERROR_API_LAYER_NOT_PRESENT";
    case -51: return "XR_ERROR_RUNTIME_UNAVAILABLE";
    default: return nullptr;
    }
}

// What xrCreateInstance's failure means, from the loader's own source (release 1.1.38).
inline const char* CreateInstanceWords(int result) {
    switch (result) {
    case -51:
        return "no OpenXR runtime could be loaded: its manifest is missing or unreadable, or its library wouldn't load";
    case -32:
        return "the runtime loaded, but an OpenXR API layer (another program's add-on, loaded into every OpenXR game of this "
               "bitness) couldn't be loaded";
    case -36:
        return "an OpenXR API layer asked for (XR_ENABLE_API_LAYERS) isn't on this PC";
    case -2:
        return "the runtime itself refused to start (it's installed, but not ready: its program not running, or no headset)";
    case -6:
        return "the runtime couldn't start";
    case -9:
        return "the runtime lacks something the mod needs (Direct3D 11)";
    case -10:
        return "an OpenXR instance is already open in this game";
    default:
        return "the OpenXR runtime wouldn't start";
    }
}

// Windows' error loading a library (LoadLibrary's GetLastError), in plain words, without the fix (the caller adds it). system:
// Windows' own text for the code (FormatMessage), for codes not named here.
inline std::string LoadErrorWords(unsigned long code, const std::string& system) {
    char n[48];
    std::snprintf(n, sizeof(n), " (error %lu)", code);
    switch (code) {
    case 0: return "it loads";
    case 2:
    case 3: return std::string("the file isn't there") + n;
    case 5: return std::string("Windows refused to open it: access denied, most often an antivirus or the folder's permissions") + n;
    case 126: return std::string("a file it needs is missing") + n;
    case 193: return std::string("it isn't a 32-bit program file (a 64-bit one, or damaged)") + n;
    case 225: return std::string("Windows Security says it holds a virus and blocks it") + n;
    case 1114: return std::string("it loaded, but its own start-up failed") + n;
    case 1260: return std::string("a policy on this PC blocks it") + n;
    case 4551: return std::string("Windows' application control (Smart App Control, or a policy) blocks it") + n;
    case 1455:
    case 8:
    case 14: return std::string("there wasn't enough memory to load it") + n;
    default: {
        std::string s = system;
        while (!s.empty() && (s.back() == '\n' || s.back() == '\r' || s.back() == ' ' || s.back() == '.'))
            s.pop_back();
        return (s.empty() ? std::string("Windows couldn't load it") : s) + n;
    }
    }
}

// ---------------------------------------------------------------------------------------------------------- the loader's lines

// A line the OpenXR loader wrote ("Info [GENERAL | xrCreateInstance | OpenXR-Loader] : RuntimeInterface::LoadRuntime succeeded ...")
// about finding and loading the runtime and the API layers, or about the environment it went by: worth the mod's own log. Its verbose
// ones ("Entering loader trampoline") aren't.
inline bool LoaderLineKept(const std::string& line) {
    if (line.rfind("Error [", 0) != 0 && line.rfind("Warning [", 0) != 0 && line.rfind("Info [", 0) != 0 &&
        line.find("!!! WARNING !!!") == std::string::npos)
        return false;
    static const char* const kAbout[] = {"RuntimeManifestFile", "RuntimeInterface", "ApiLayerInterface", "ApiLayerManifestFile",
                                         "ManifestFile::", "ReadRuntimeDataFilesInRegistry", "ReadLayerDataFilesInRegistry",
                                         "Implicit layer", "Environment variable", "elevated", "Failed loading", "xrCreateInstance failed",
                                         "failed to load", "Failed to open dynamic library", "layer", "runtime"};
    for (const char* about : kAbout)
        if (line.find(about) != std::string::npos)
            return true;
    return false;
}

// Whether the loader's lines from a start (LoaderLines) say it couldn't load the runtime itself: its own words when no runtime loaded
// (RuntimeInterface::LoadRuntimes - failed to load a runtime; a manifest skipped; its search failed). A -51 without them is the runtime's own
// answer, passed through by the loader (a runtime installed and loaded, not ready yet: its program not running, the headset not connected),
// never a reason to test-load its library or to give up on it.
inline bool LoaderCouldntLoadRuntime(const std::vector<std::string>& lines) {
    for (const std::string& l : lines)
        if (l.find("LoadRuntimes - failed to load a runtime") != std::string::npos || l.find("LoadRuntimes - unknown error") != std::string::npos ||
            l.find("LoadRuntime skipping manifest file") != std::string::npos)
            return true;
    return false;
}

// ---------------------------------------------------------------------------------------------------------- the Windows side
// (xrcheck.cpp: this PC's registry, files and DLL loading; tools/xrchecktest.cpp runs it on made-up manifests and DLLs.)

// What a check found.
struct Finding {
    bool ok = true;              // nothing found that stops it
    std::string what;            // in plain words: the problem (not ok), or what was found
    std::string todo;            // the one thing the player can do (not ok)
    std::string name;            // the manifest's own name for it (runtime.name or api_layer.name), else its file's
    std::wstring library;        // its library's path, as the loader looks for it
    bool loadTested = false;     // a test load was made (LoadLibrary, freed at once)
    unsigned long loadError = 0;  // its error (0: it loaded)
    std::vector<std::string> missing;  // the DLLs it names that weren't found (with a test load's error 126)
};

enum class Runtime { kSteamVr, kVdxr, kMeta, kOther };
// Whose runtime a manifest is, by its file's name.
Runtime RuntimeOf(const std::wstring& manifest);
const char* RuntimeName(Runtime runtime);

// Whether the game runs elevated (as administrator): the loader then ignores XR_RUNTIME_JSON and per-user API layers.
bool Elevated();

// The manifest the loader will take for the runtime, as it will: XR_RUNTIME_JSON unless the game runs elevated, else the 32-bit
// ActiveRuntime in the registry.
struct Target {
    std::wstring manifest;      // empty: none at all
    const char* from = "";      // "XR_RUNTIME_JSON" or "the registry's 32-bit active runtime"
    bool envIgnored = false;    // XR_RUNTIME_JSON is set, but the loader won't use it (the game elevated)
    std::wstring env;           // XR_RUNTIME_JSON as set
};
Target LoaderTarget();

// A runtime's manifest checked as the loader will take it: read, its library found and a 32-bit program file; with testLoad a real
// load of the library (LoadLibrary as the loader calls it, freed at once: the loader itself loads and frees it at every failed or
// closed start; one already in the game is left as it is) tells Windows' own error, and the DLLs it names that aren't found.
Finding CheckRuntime(const std::wstring& manifest, bool testLoad);

struct Layer {
    std::wstring manifest;   // its JSON, as registered
    bool user = false;       // registered for this Windows user (HKEY_CURRENT_USER: seen by 32- and 64-bit programs alike)
    Manifest m;              // as read (LayerManifest)
    std::wstring library;    // where the loader looks for its library
    bool loads = false;      // the loader will load it into this game (valid, on, its library there or a name alone)
    std::string skipped;     // why the loader passes it over, when it won't
};
// The implicit API layers registered for 32-bit OpenXR programs on this PC (HKEY_LOCAL_MACHINE's 32-bit view, and HKEY_CURRENT_USER
// unless elevated), read as the loader reads them (only those registered with 0, its "on"; a name ending in .json).
std::vector<Layer> ImplicitLayers();
// The same from manifests given by hand (tools/xrchecktest.cpp).
Layer LayerFrom(const std::wstring& manifest, bool user);
// A layer the loader will load, checked as CheckRuntime checks a runtime.
Finding CheckLayer(const Layer& layer, bool testLoad);
// The layer turned off in this game alone: its own disable_environment variable set in the game's environment, which the loader
// honours (nothing on the PC is changed). False when it has none.
bool TurnOff(const Layer& layer);

// The loader's own words: its std::cout (every line with XR_LOADER_DEBUG=all) and its std::cerr (its errors) both into `file`, which
// is made new. A game has neither (its standard output goes nowhere): the loader's lines about which runtime and layers it loaded,
// and why one failed, were lost. False when the file can't be made (nothing changed then).
bool CaptureLoader(const std::wstring& file);
// The loader's lines about the runtime and the layers (LoaderLineKept) written since the last call, whole lines only. Past 4 MB the
// file keeps only its errors (std::cout no longer caught), said once in the lines.
std::vector<std::string> LoaderLines();
// The loader's words are caught (CaptureLoader made its file): without them, LoaderCouldntLoadRuntime can't tell.
bool Capturing();

// UTF-8 to UTF-16 and back.
std::wstring Wide(const std::string& utf8);
std::string Utf8(const std::wstring& wide);

}  // namespace xrcheck
