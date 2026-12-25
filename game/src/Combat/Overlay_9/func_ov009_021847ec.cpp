#define LOW_REGION(j, u) (u)
#include <globaldefs.h>

#include "std_library_functions.h"

struct Struct_ov009_0218aafc { char unknown_0_[5]; };
extern struct Struct_ov009_0218aafc gNamePatternSymbols_ov009_0218aafc[];
extern "C" int FindFontGlyphIndex_020424e4(int text, int font);

struct Struct_ov009_021847ec {
    char unknown_0_[0x18];
    char unknown_18_[0xc];
    int unknown_24_;
    short unknown_28_;
    unsigned char unknown_2a_[15];
};


// USA: func_ov009_021847ec
extern "C" ARM void func_ov009_021847ec(struct Struct_ov009_021847ec* arg0) {
    memset(arg0->unknown_18_, 0, 0xc);
    arg0->unknown_24_ = 0;
    arg0->unknown_28_ = 0;
    unsigned char* var0 = arg0->unknown_2a_;
    int var1;
    for (var1 = 0; var1 < 15; var1++) {
        *var0++ = (unsigned char)FindFontGlyphIndex_020424e4((int)&gNamePatternSymbols_ov009_0218aafc[var1], 1);
    }
}
