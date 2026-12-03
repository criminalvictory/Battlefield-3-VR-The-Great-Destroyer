#pragma once
// weapon.txt's reader (skin.cpp's ReadWeaponSelection) gives each line to the first word of its chain found in it, std::strstr's way: a word inside
// another word is found there too. The test word "xhold" (a test's X held) is inside "fxhold" (the per-eye effects' A/B): early in the chain, it took
// every "fxhold 1" as a test's X held, and fxhold stayed off (the review of 2026-11-25). WordAt finds a word only where it stands alone: at the line's
// start or after a character that is neither a letter, a digit nor an underscore, and followed by one that is neither (or the line's end). The
// underscore since the review of 2026-12-02: a clip's name glues its gun's word on with one ("sound bolt_up_m98b", the line that plays the M98B's clip),
// and the gun's word "m98b", early in the chain, took that line as "m98b 1" (the M98B made the mod's, the clip never played; "scarh" the same with
// "sound bolt_scarh"). Header only: tools/weaponwordstest.cpp runs it, and checks that every word of the reader's chain is taken by its own handler
// and that no clip's "sound" line is taken by a word read standing alone.

#include <cstring>

namespace weaponwords {

inline bool WordChar(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_';
}

// Where word stands alone in line, or null (null line or an empty word: null).
inline const char* WordAt(const char* line, const char* word) {
    if (!line || !word || !*word)
        return nullptr;
    const size_t n = std::strlen(word);
    for (const char* at = std::strstr(line, word); at; at = std::strstr(at + 1, word))
        if ((at == line || !WordChar(at[-1])) && !WordChar(at[n]))
            return at;
    return nullptr;
}

}  // namespace weaponwords
