#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" void __clear(void* arg0, int arg1);
extern "C" int func_020426bc(void* text, void* outGlyphIndices, int font);
extern "C" void func_0203bebc(void* arg0, void* arg1, void* arg2);

struct Struct_0203c5a8 {
    char unknown_0_[0x20];
    unsigned char unknown_20_;
    char unknown_21_[3];
    unsigned char unknown_24_;
    char unknown_25_[3];
};

// USA: func_0203c5a8

extern "C" ARM void func_0203c5a8(void* arg0, void* arg1, short* arg2)
{
    if (arg1 == 0) return;
    char var16[0x100];
    __clear(var16, 0x100);
    int var17 = func_020426bc(arg1, var16, 0);

    struct Struct_0203c5a8* var18 = (struct Struct_0203c5a8*)((char*)arg0 + 4);
    for (short var19 = 0; var19 < 0x20; var18 = (struct Struct_0203c5a8*)((char*)var18 + 0x28), var19++) {
        if (var18->unknown_24_ != 0 && var18->unknown_20_ == var17) {
            if (memcmp(var18, var16, var17) == 0) {
                var18->unknown_24_ = var18->unknown_24_ + 1;
                *arg2 = var19;
                return;
            }
        }
    }

    var18 = (struct Struct_0203c5a8*)((char*)arg0 + 4);
    for (short var20 = 0; var20 < 0x20; var18 = (struct Struct_0203c5a8*)((char*)var18 + 0x28), var20++) {
        if (var18->unknown_24_ == 0) {
            unsigned short var21 = *(unsigned short*)((char*)arg0 + 0x512);
            void* var22 = *(void**)((char*)arg0 + 0x508);
            var21 = var21 + 1;
            *(unsigned short*)((char*)arg0 + 0x512) = var21;
            var18->unknown_24_ = 1;
            var18->unknown_20_ = (unsigned char)var17;
            func_0203bebc(var18, var16, (char*)var22 + var20 * 0x400);
            *arg2 = var20;
            return;
        }
    }
}
