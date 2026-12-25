#include <globaldefs.h>
#include <GameState/GameState.h>
#include <std_library_functions.h>

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif
struct Struct_02000c9c_8;
extern "C" int func_0200fb08(Struct_02000c9c_8*);
extern "C" int func_020d2ff0(const char*);
extern char gSibilantEndingLetters_020e7e35[7];
extern char gSharpSTag_020e7e30[5];
// USA: EndsInGermanSibilant_020680cc
extern "C" ARM int EndsInGermanSibilant_020680cc(const char* text) {
    if (func_0200fb08((Struct_02000c9c_8*)GameState::GetInstance()) == 3) {
        char sibilantLetters[7];
        char sharpSTag[5];
        INLINE_MEMCPY(sibilantLetters, gSibilantEndingLetters_020e7e35, 7);
        INLINE_MEMCPY(sharpSTag, gSharpSTag_020e7e30, 5);
        int length = func_020d2ff0(text);
        if (length) {
            char lastLetter = text[length - 1];
            for (char* sibilantLetter = sibilantLetters; *sibilantLetter; sibilantLetter++) {
                if (!*sibilantLetter) break;
                if (*sibilantLetter == lastLetter) return 1;
            }
            if (length >= 4 && memcmp(text + (length - 4), sharpSTag, 4) == 0) return 1;
        }
    }
    return 0;
}
