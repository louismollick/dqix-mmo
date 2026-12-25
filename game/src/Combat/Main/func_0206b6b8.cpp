#include <globaldefs.h>
#include "std_library_functions.h"

struct Struct_0206b6b8 {
    int unknown_0_;
    char unknown_4_;
    signed char unknown_5_0_ : 6;
    signed char unknown_5_6_ : 2;
    char unknown_6_[2];
};

extern "C" struct Struct_0206b6b8* FindFontGlyph_0204254c(int text, int font);
extern "C" void SetMessageWindowRect_02042b98(unsigned char* window, int x, int y, int width, int height);

// USA: func_0206b6b8
extern "C" ARM void func_0206b6b8(unsigned char* arg0) {
    unsigned char* var0 = *(unsigned char**)(arg0 + 0x50);
    int var1 = 0;

    for (;;) {
        if (*var0 == 0) break;

        unsigned short var2, var3;
        memcpy(&var3, var0, 2);
        if ((var3 & 0xff00) == 0xff00) {
            memcpy(&var2, var0, 2);
            if (var2 == 0xff01 || var2 == 0xff0c || var2 == 0xff0d) break;
            if (var2 == 0xff18) var1++;
            var0 += 2;
        } else {
            int var4 = (arg0 + 0x1000)[0x9dc];
            int var5 = 1;
            struct Struct_0206b6b8* var6 = FindFontGlyph_0204254c((int)var0, var4);
            if (var6) var5 = var6->unknown_5_0_;
            var0 += var5;
        }
    }

    int var7 = *(int*)(arg0 + 0x1000 + 0x864);
    int var8 = (var1 - 1) * var7 + 8;
    var8 = (0xc0 - var8) >> 1;
    int var9 = var8 - 0x10;
    int var10 = 0xc0 - var9;
    SetMessageWindowRect_02042b98(arg0, 2, var9, 0xfc, var10);
}

