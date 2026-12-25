#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_02000c9c_8;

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
extern "C" int func_0200fb08(Struct_02000c9c_8*);
extern "C" int DrawCanvasText_0205b234(void*, short, short, int, unsigned char, unsigned char);

#if defined(jpn)
extern short data_020ee91a[];
extern short data_020ee92c[];
extern short data_020ee914[];
enum { Enum_020e0ec4_14 = 3 };
#else
extern short gTreasureMapMinTurnsRectWidths_020ee8e8[];
extern short gTreasureMapMinTurnsRectYs_020ee8cc[];
extern short gTreasureMapMinTurnsRectHeights_020ee904[];
extern const short data_020ee820[];
enum { Enum_020e0ec4_14 = 14 };
#endif
extern short data_020ee920[];

// JPN: func_020e2ad4
// USA: func_020e0ec4
extern "C" ARM void func_020e0ec4(void* arg0, void* arg1, int arg2, int) {
    struct Struct_020200c0_3 var0[Enum_020e0ec4_14];
#if defined(jpn)
    BuildCanvasRects_02023064(var0, Enum_020e0ec4_14, data_020ee920, data_020ee91a, data_020ee92c, data_020ee914);
#else
    BuildCanvasRects_02023064(var0, Enum_020e0ec4_14, data_020ee920, gTreasureMapMinTurnsRectYs_020ee8cc, gTreasureMapMinTurnsRectWidths_020ee8e8, gTreasureMapMinTurnsRectHeights_020ee904);
#endif
    struct Canvas_020200c0_4 var1;
    InitCanvas_0205b20c(&var1);
    SetCanvasCharacterData_0205b220(&var1, (int)arg1 + arg2);
    SetCanvasRects_0205b228(&var1, (int)var0, Enum_020e0ec4_14);

#if defined(jpn)
    DrawCanvasText_0205b234(&var1, (short)44, (short)18, (int)((char*)arg0 + 0x680), (unsigned char)10, (unsigned char)15);
#else
    int var2 = func_0200fb08((Struct_02000c9c_8*)GameState::GetInstance());
    DrawCanvasText_0205b234(&var1, data_020ee820[var2], (short)6, (int)((char*)arg0 + 0x2ec + 0x400), (unsigned char)0xf, (unsigned char)0);
#endif
}
