#include <globaldefs.h>
#include "std_library_functions.h"

struct FontGlyph_0204254c {
    int unknown_0_;
    char width_4_;
    signed char codeLength_5_0_ : 6;
    signed char unknown_5_6_ : 2;
    char unknown_6_[2];
};

extern "C" bool IsControlCode_02044494(void* window, void* text);
extern "C" bool IsControlCode_0206ac6c(void* window, void* text);
extern "C" int GetControlCodeParamCount_0206abf8(void* window, void* text);
extern "C" struct FontGlyph_0204254c* FindFontGlyph_0204254c(int text, int font);

// USA: FindControlCode_0206ac94
extern "C" ARM int FindControlCode_0206ac94(void* window, unsigned short code, unsigned char* text) {
    unsigned int offset;
    unsigned char* cursor = text;
    if (!cursor) {
        return 0;
    }
    if (!IsControlCode_02044494(window, &code)) {
        return 0;
    }
    offset = 0;
    for (;;) {
        if (!*cursor) {
            break;
        }
        if (IsControlCode_0206ac6c(window, cursor)) {
            int byteCount;
            if (!memcmp((unsigned char*)&code, cursor, 2)) {
                return (int)cursor;
            }
            byteCount = GetControlCodeParamCount_0206abf8(window, cursor) * 2 + 2;
            cursor += byteCount;
            offset += byteCount;
        } else {
            struct FontGlyph_0204254c* glyph;
            int codeLength = 1;
            glyph = FindFontGlyph_0204254c((int)cursor, *(unsigned char*)((char*)window + 0x19dc));
            if (glyph) {
                codeLength = glyph->codeLength_5_0_;
            }
            cursor += codeLength;
            offset += codeLength;
            if (*(unsigned int*)((char*)window + 0x68) >= offset) {
                continue;
            }
            break;
        }
    }
    return 0;
}

