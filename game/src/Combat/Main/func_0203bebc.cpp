#include <globaldefs.h>
#include "std_library_functions.h"
#include "NitroSDK/Cache.h"

struct Struct_020200c0_3 {
    int characterOffset_0_;
    short x_4_;
    short y_6_;
    short width_8_;
    short height_a_;
};

struct Canvas_020200c0_4 {
    int pCharacterData_0_;
    int pRects_4_;
    unsigned char rectCount_8_;
};

struct Struct_0203bebc_4 {
    int unknown_0_;
    signed char unknown_4_;
};

extern "C" void InitCanvas_0205b20c(struct Canvas_020200c0_4* canvas);
extern "C" void SetCanvasCharacterData_0205b220(void* canvas, int characterData);
extern "C" void SetCanvasRects_0205b228(void* canvas, int rects, unsigned char rectCount);
extern "C" void* GetMessageWindow_020421a0(void);
extern "C" void* GetFontGlyph_020425b4(int glyphIndex, int font);
extern "C" int GetFontKerning_020425e4(int previousGlyphIndex, int glyphIndex, int font);
extern "C" int GetFontDefaultWidth_02042648(int font);
extern "C" void LoadToSubObjVRAM(const void* data, unsigned int offset, unsigned int length);
extern "C" int func_0205b36c(void* arg0, void* arg1, short arg2, int arg3, unsigned char arg4, unsigned char arg5);

#if defined(jpn)
#include "Resource/FontGlyphTable.h"
#include "NitroSDK/Graphics.h"
#include "NitroSDK/Cache.h"
#include "NitroSDK/LoadToVRAM.h"

struct Struct_0203bebc_2 {
    short unknown_0_;
    short unknown_2_;
    char unknown_4_[10];
    unsigned char unknown_e_;
    unsigned char unknown_f_;
};

struct Struct_0203bebc_3 {
    void* unknown_0_;
    Struct_0203bebc_2 unknown_4_[96];
    int unknown_604_;
    char* unknown_608_;
    unsigned int unknown_60c_;
    unsigned short unknown_610_;
    unsigned short unknown_612_;
    unsigned char unknown_614_[256];
};

struct Struct_020e8200 {
    unsigned int unknown_0_[8];
};

extern Struct_0203bebc_3* gSpriteTextManager_02105244;
extern const Struct_020e8200 data_020e8200;
extern "C" void __clear(void*, int);
#endif

// USA: func_0203bebc
#if defined(jpn)
extern "C" ARM void func_0203bebc(void* arg0, int arg1, char* arg2, char** arg3,
                                int arg4, void* arg5)
#else
extern "C" ARM void func_0203bebc(void* arg0, void* arg1, void* arg2)
#endif
{
#if defined(jpn)
    Struct_0203bebc_2* var0 = static_cast<Struct_0203bebc_2*>(arg0);
    if (arg2 == NULL) return;
    memset(var0->unknown_4_, 0, 10);
    memcpy(var0->unknown_4_, arg2, 6);
    var0->unknown_4_[6] = 0;

    switch (DISPCNTSUB & 0x300010) {
    case 0x10:
        var0->unknown_2_ = (unsigned int)arg5 >> 5;
        break;
    case 0x100010:
        var0->unknown_2_ = (unsigned int)arg5 >> 6;
        break;
    case 0x200010:
        var0->unknown_2_ = (unsigned int)arg5 >> 7;
        break;
    }
    var0->unknown_0_ = arg4;
    Struct_0203bebc* var1 = GetFontSetForFontSize_020429bc(10);
    if (var1 == NULL) return;
    int var2 = var1->unknown_3_;
    unsigned char var3[256];
    __clear(var3, 256);
    for (unsigned char var4 = 0; var4 < 3; ++var4) {
        unsigned char var5 = 0;
        const unsigned char* var6 = reinterpret_cast<const unsigned char*>(arg3[var4]);
        if (var6 == NULL) continue;
        unsigned char* var7 = var3 + var4 * 5;
        for (int var8 = 0; var8 < var2; ++var8) {
            for (int var9 = 0; var9 < 10; ++var9) {
                if (*var6 & (1 << var5)) {
                    if (var9 & 1) {
                        var7[var9 >> 1] = (var7[var9 >> 1] & 0xf) | 0xf0;
                    } else {
                        var7[var9 >> 1] &= 0xf0;
                        var7[var9 >> 1] |= 0xf;
                    }
                }
                ++var5;
                if (var5 >= 8) {
                    var5 = 0;
                    ++var6;
                }
            }
            var7 += 16;
        }
    }

    unsigned int var10;
    unsigned int var11;
    unsigned int var12;
    unsigned int var13;
    unsigned char* const var14 = gSpriteTextManager_02105244->unknown_614_;
    memset(var14, 0, 256);
    Struct_020e8200 var15 = data_020e8200;
    var11 = 0;
    for (var12 = 0; var12 < 8; ++var12) {
        var10 = 0;
        for (var13 = 0; var13 < 8; ++var13) {
            memcpy(var14 + var11, var3 + var15.unknown_0_[var12] + var10, 4);
            var10 += 16;
            var11 += 4;
        }
    }
    CleanInvalidateCacheRange((const void*)(var14), 256);
    if (arg1 == 0) {
        LoadToMainObjVRAM(var14, (unsigned int)arg5, 256);
    } else if (arg1 == 1) {
        LoadToSubObjVRAM(var14, (unsigned int)arg5, 256);
    }
#else
    int var16;
    char* var17 = (char*)GetMessageWindow_020421a0();
    void* var18 = *(void**)(var17 + 0x60);
    memset(var18, 0, 0x400);

    struct Struct_020200c0_3 var19[4];
    int var20 = 0;
    int var21 = 0;
    for (int var22 = 0; var22 < 4; var22++) {
        struct Struct_020200c0_3* var23 = &var19[var22];
        var23->characterOffset_0_ = var20;
        var23->x_4_ = var21;
        var23->y_6_ = 0;
        var23->width_8_ = 0x20;
        var23->height_a_ = 0x10;
        var20 += 0x100;
        var21 += var23->width_8_;
    }

    struct Canvas_020200c0_4 var24;
    InitCanvas_0205b20c(&var24);
    SetCanvasCharacterData_0205b220(&var24, (int)var18);
    SetCanvasRects_0205b228(&var24, (int)var19, 4);

    *(short*)((char*)arg0 + 0x22) = (short)((unsigned int)arg2 >> 7);
    memset(arg0, 0, 0x20);
    memcpy(arg0, arg1, ((unsigned char*)arg0)[0x20]);

    int var25 = 0;
    var16 = ((unsigned char*)arg0)[0x20];
    int var26 = 0xff;
    int var27 = GetFontDefaultWidth_02042648(0);
    unsigned char var28;
    int var29 = 0;
    unsigned char* var30 = (unsigned char*)arg1;
    for (; var29 < var16; var29++) {
        var28 = *var30;
        if (var28 == 0) break;
        int var31 = var27;
        struct Struct_0203bebc_4* var32 = (struct Struct_0203bebc_4*)GetFontGlyph_020425b4(var28, 0);
        if (var32 != 0) {
            var31 = var32->unknown_4_;
            func_0205b36c(&var24, var32, (short)var25, 0, 0xf, 0);
        }
        int var33 = var25 + GetFontKerning_020425e4(var26, var28, 0);
        var25 = var33 + (var31 + 1);
        var26 = var28;
        var30++;
    }

    CleanInvalidateCacheRange((const void*)(var18), 0x400);
    LoadToSubObjVRAM(var18, (unsigned int)arg2, 0x400);
    ((unsigned char*)arg0)[0x21] = var25 - 1;
#endif
}
