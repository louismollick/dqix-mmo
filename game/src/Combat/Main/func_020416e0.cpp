#include <globaldefs.h>

struct Struct_0204166c {
    int unknown_0_;
    int textureVRAMOffset_4_;
    int bitmapIndex_8_;
    int x_c_;
    int y_10_;
    unsigned short z_14_;
    unsigned char isUploadPending_16_0_ : 1;
    unsigned char unknown_16_1_ : 1;
    unsigned char unknown_16_2_ : 1;
    unsigned char unknown_16_3_ : 1;
    unsigned char unknown_16_4_ : 4;
    unsigned char unknown_17_;
    int unknown_18_;
};

extern "C" void ClearGlyphEntry_0204166c(struct Struct_0204166c* arg0);

// USA: SetGlyphEntry_020416e0
extern "C" ARM void SetGlyphEntry_020416e0(struct Struct_0204166c* arg0, unsigned char arg1, int arg2, int arg3, int arg4, int arg5, unsigned char arg6) {
    if (arg3 == 0) return;
    ClearGlyphEntry_0204166c(arg0);
    arg0->unknown_17_ = arg1;
    arg0->unknown_18_ = arg2;
    arg0->bitmapIndex_8_ = arg4;
    arg0->unknown_0_ = arg3;
    arg0->textureVRAMOffset_4_ = arg5;
    arg0->isUploadPending_16_0_ = 1;
    arg0->unknown_16_1_ = 0;
    arg0->unknown_16_2_ = 0;
    arg0->unknown_16_3_ = arg6;
}

