#include <globaldefs.h>
#include "Combat/MapDisplay.h"
#include "std_library_functions.h"

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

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

extern "C" void BuildCanvasRects_02023064(struct Struct_020200c0_3* rects, unsigned int rectCount, short* rectXs, short* rectYs, short* rectWidths, short* rectHeights);
extern "C" void InitCanvas_0205b20c(struct Canvas_020200c0_4* canvas);
extern "C" void SetCanvasCharacterData_0205b220(void* canvas, int characterData);
extern "C" void SetCanvasRects_0205b228(void* canvas, int rects, unsigned char rectCount);
extern "C" ARM void* __clear(void* arg0, int arg1);
extern char gSubScreenMapTitleFormat_020ef6b6;
extern "C" int DrawCanvasText_0205b234(void* canvas, int x, int y, char* text, int arg4, int arg5);

#if defined(jpn)
extern short data_020e790a[6], data_020e7916[6], data_020e78f2[6], data_020e78fe[6];
extern "C" int func_020d2ff0(const char* arg0);

extern "C" ARM void func_02023218(Struct_02020554* arg0, char* arg1, int arg2, unsigned int arg3) {
    Struct_020200c0_3 var0[6];
    Canvas_020200c0_4 var1;
    BuildCanvasRects_02023064(var0, 6, data_020e790a, data_020e7916, data_020e78f2, data_020e78fe);
    InitCanvas_0205b20c(&var1);
    SetCanvasCharacterData_0205b220(&var1, (int)(arg1 + arg2));
    SetCanvasRects_0205b228(&var1, (int)var0, 6);
    DrawCanvasText_0205b234(&var1, 14, 3, arg0->inline_02023218(), 10, 15);
    DrawCanvasText_0205b234(&var1, (short)(func_020d2ff0(arg0->inline_02023218()) / 2 * 10 + 15), 3, arg0->inline_02023218_2(), 10, 15);
}
#else
// USA: func_02023218
extern "C" ARM void func_02023218(char* arg0, char* arg1, int arg2) {
    short var2[21];
    short var3[21];
    short var4[21];
    short var5[21];
    struct Struct_020200c0_3 var6[21];
    struct Canvas_020200c0_4 var7;
    char var8[0x100];
    int var9;
    int var10;
    int var11;

    __clear(var3, 0x2a);
    for (var9 = 0; var9 < 0x15; var9++) {
        var2[var9] = var9 * 8;
        var4[var9] = 8;
        var5[var9] = 0x10;
    }
    BuildCanvasRects_02023064(var6, 0x15, var2, var3, var4, var5);

    var11 = *(int*)(arg0 + 0xbe4);
    if (var11 > 0x98) {
        var10 = -*(int*)(arg0 + 0xbe8);
    } else {
        var10 = (0x98 - var11) >> 1;
    }

    InitCanvas_0205b20c(&var7);
    SetCanvasCharacterData_0205b220(&var7, (int)(arg1 + arg2));
    SetCanvasRects_0205b228(&var7, (int)var6, 0x15);

    __clear(var8, 0x100);
    sprintf(var8, &gSubScreenMapTitleFormat_020ef6b6, arg0 + 0x5b4, arg0 + 0x5f4);

    DrawCanvasText_0205b234(&var7, (short)var10, 3, var8, 0xf, 0);
}

#endif
