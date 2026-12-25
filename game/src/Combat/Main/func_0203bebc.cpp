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
extern "C" void func_0205b36c(void* arg0, void* arg1, short arg2, int arg3, unsigned char arg4, unsigned char arg5);


// USA: func_0203bebc
extern "C" ARM void func_0203bebc(void* arg0, void* arg1, void* arg2)
{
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
}
