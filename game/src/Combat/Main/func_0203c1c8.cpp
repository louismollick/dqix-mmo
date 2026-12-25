#include <globaldefs.h>

struct Struct_0203bdf4;
extern Struct_0203bdf4* gSpriteTextManager_02105244;

struct Struct_0203c1c8 {
    int unknown1_0_;
    int unknown_4_;
    int unknown_8_;
    int unknown_c_;
    int unknown_10_;
    short unknown_14_;
};

extern "C" ARM unsigned char func_0203c284(char* arg0);
extern "C" void func_0203c4d0(void*, short, int, int, int, int);

// USA: func_0203c1c8
// JPN: func_0203bd44
extern "C" ARM void func_0203c1c8(Struct_0203c1c8* arg0) {
    if (gSpriteTextManager_02105244 == NULL) return;

    unsigned char var0 = func_0203c284((char*)arg0);
    int var1 = var0 >> 1;
    int var2 = arg0->unknown1_0_;
    int var3 = arg0->unknown_4_;
    int var4 = arg0->unknown_c_;

    switch (var4) {
        case 1: var2 -= var0; break;
        case 2: var2 -= var1; break;
        case 3: var2 = 0x80 - var1; break;
    }

    func_0203c4d0(gSpriteTextManager_02105244, arg0->unknown_14_, arg0->unknown_10_, var2, var3, arg0->unknown_8_);
}
