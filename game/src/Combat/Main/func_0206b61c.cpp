#include <globaldefs.h>

extern "C" int IsLineEndCode_02067ad8(int window, void* text);
extern "C" bool IsControlCode_02044494(void* window, void* text);
extern "C" int GetControlCodeParamCount_02044420(void* arg0, void* arg1);

struct Struct_0204500c_4;
extern "C" void ReleaseMessageTextGlyph_0206b198(struct Struct_0204500c_4* window, unsigned short code);

struct Struct_02065990 {
    unsigned char unknown1_0_[0x4c];
    unsigned short* unknown_4c_;
    unsigned char unknown_50_[0x74 - 0x50];
    int unknown_74_;
    int unknown_78_;
};

// USA: func_0206b61c
extern "C" ARM void func_0206b61c(struct Struct_02065990* arg0) {
    int var0 = 1;
    int var1 = 0;
    int var2 = var1;
    unsigned short* var3 = arg0->unknown_4c_ + arg0->unknown_74_;
    while (var0) {
        int var4;
        if (IsLineEndCode_02067ad8((int)arg0, var3)) {
            var0 = var2;
        }
        if (IsControlCode_02044494(arg0, var3)) {
            var4 = GetControlCodeParamCount_02044420(arg0, var3);
            var3 += var4;
            var1 += var4;
        } else {
            ReleaseMessageTextGlyph_0206b198((struct Struct_0204500c_4*)arg0, *var3);
        }
        var3 += 1;
        var1 += 1;
    }
    arg0->unknown_74_ += var1;
    arg0->unknown_78_ += 1;
}
