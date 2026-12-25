#if defined(jpn)
#define func_02045f3c func_02046c78
#define LOW_REGION(j, u) (j)
#else
#define LOW_REGION(j, u) (u)
#endif
#include <globaldefs.h>

#if defined(jpn)
#define func_ov005_0215aa44 func_ov005_0215bf64
#endif

#define GXFIFO_MATRIX_PUSH (*(volatile unsigned int*)0x04000444)
#define GXFIFO_MATRIX_POP (*(volatile unsigned int*)0x04000448)
#define GXFIFO_MATRIX_TRANSLATE (*(volatile unsigned int*)0x04000470)
#define GXFIFO_BEGIN_VTXS (*(volatile unsigned int*)0x04000500)
#define GXFIFO_END_VTXS (*(volatile unsigned int*)0x04000504)

struct MessageWindow_02021b84;

struct Struct_ov005_02153954
{
    char unknown_0_[LOW_REGION(0x3d34, 0x3dbc)];
    unsigned char unknown_3dbc_;
    signed char unknown_3dbd_;
    char unknown_3dbe_[LOW_REGION(0x3d6c, 0x3df4) - LOW_REGION(0x3d36, 0x3dbe)];
    unsigned char unknown_3df4_[8];
    unsigned char unknown_3dfc_[8];
    char unknown_3e04_[LOW_REGION(0x3d84, 0x3e0c) - LOW_REGION(0x3d7c, 0x3e04)];
    unsigned short digitGlyphs_3e0c_[20][3];
};

extern "C" MessageWindow_02021b84* GetMessageWindow_020421a0();
#if defined(jpn)
extern "C" void func_02045f3c(MessageWindow_02021b84* arg0, unsigned short* arg1, int arg2, int arg3, int arg4, int, int, int);
#else
extern "C" void func_02045f3c(MessageWindow_02021b84* arg0, unsigned short* arg1, int arg2, int arg3, int arg4, int, int, int, int, int);
#endif

// USA: func_ov005_0215aa44
extern "C" ARM void func_ov005_0215aa44(Struct_ov005_02153954* arg0)
{
    MessageWindow_02021b84* var0 = GetMessageWindow_020421a0();
    int var1 = arg0->unknown_3dbd_ + 1;
    int var2 = arg0->unknown_3df4_[arg0->unknown_3dbc_];
    GXFIFO_MATRIX_PUSH = 0;
    GXFIFO_BEGIN_VTXS = 1;
    GXFIFO_MATRIX_TRANSLATE = 0;
    GXFIFO_MATRIX_TRANSLATE = 0;
    GXFIFO_MATRIX_TRANSLATE = -0x3ff000;
    int var3 = var2 / 10;
    if (var3 != 0)
    {
#if defined(jpn)
        func_02045f3c(var0, arg0->digitGlyphs_3e0c_[var3], 0xc8, 0xa1, 0x7fff, 8, 0, 0);
#else
        func_02045f3c(var0, arg0->digitGlyphs_3e0c_[var3], 0xc8, 0x9e, 0x7fff, 8, 0, 0, 0, 0x11);
#endif
#if defined(jpn)
        func_02045f3c(var0, arg0->digitGlyphs_3e0c_[var2 % 10], 0xd0, 0xa1, 0x7fff, 8, 0, 0);
#else
        func_02045f3c(var0, arg0->digitGlyphs_3e0c_[var2 % 10], 0xd0, 0x9e, 0x7fff, 8, 0, 0, 0, 0x11);
#endif
    }
    else
    {
#if defined(jpn)
        func_02045f3c(var0, arg0->digitGlyphs_3e0c_[var2], 0xcc, 0xa1, 0x7fff, 8, 0, 0);
#else
        func_02045f3c(var0, arg0->digitGlyphs_3e0c_[var2], 0xcc, 0x9e, 0x7fff, 8, 0, 0, 0, 0x11);
#endif
    }
    var3 = var1 / 10;
    if (var3 != 0)
    {
#if defined(jpn)
        func_02045f3c(var0, arg0->digitGlyphs_3e0c_[var3], 0xa8, 0xa1, 0x7fff, 8, 0, 0);
#else
        func_02045f3c(var0, arg0->digitGlyphs_3e0c_[var3], 0xa8, 0x9e, 0x7fff, 8, 0, 0, 0, 0x11);
#endif
#if defined(jpn)
        func_02045f3c(var0, arg0->digitGlyphs_3e0c_[var1 % 10], 0xb0, 0xa1, 0x7fff, 8, 0, 0);
#else
        func_02045f3c(var0, arg0->digitGlyphs_3e0c_[var1 % 10], 0xb0, 0x9e, 0x7fff, 8, 0, 0, 0, 0x11);
#endif
    }
    else
    {
#if defined(jpn)
        func_02045f3c(var0, arg0->digitGlyphs_3e0c_[var1], 0xac, 0xa1, 0x7fff, 8, 0, 0);
#else
        func_02045f3c(var0, arg0->digitGlyphs_3e0c_[var1], 0xac, 0x9e, 0x7fff, 8, 0, 0, 0, 0x11);
#endif
    }
    GXFIFO_END_VTXS = 0;
    GXFIFO_MATRIX_POP = 1;
}
