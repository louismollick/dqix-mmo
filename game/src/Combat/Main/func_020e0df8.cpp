#include <globaldefs.h>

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
extern "C" int DrawCanvasText_0205b234(void*, short, short, int, unsigned char, unsigned char);

#if defined(jpn)
extern "C" int func_020d2ff0(const char*);
extern short data_020ee980[];
extern short data_020ee938[];
extern short data_020ee950[];
extern short data_020ee968[];
enum { Enum_020e0df8_7 = 12, Enum_020e0df8_2 = 7, Enum_020e0df8_15 = 10, Enum_020e0df8_0 = 15 };
#else
extern short gTreasureMapTitleRectXs_020ee82c[];
extern short gTreasureMapTitleRectYs_020ee848[];
extern short data_020ee856[];
extern short gTreasureMapTitleRectHeights_020ee83a[];
enum { Enum_020e0df8_7 = 7, Enum_020e0df8_2 = 2, Enum_020e0df8_15 = 15, Enum_020e0df8_0 = 0 };
#endif

// JPN: func_020e29f0
// USA: DrawTreasureMapTitle_020e0df8
extern "C" ARM void DrawTreasureMapTitle_020e0df8(void* display, int characterData, int characterDataOffset, int) {
    struct Struct_020200c0_3 rects[Enum_020e0df8_7];
#if defined(jpn)
    BuildCanvasRects_02023064(rects, Enum_020e0df8_7, data_020ee980, data_020ee938, data_020ee950, data_020ee968);
#else
    BuildCanvasRects_02023064(rects, Enum_020e0df8_7, gTreasureMapTitleRectXs_020ee82c, gTreasureMapTitleRectYs_020ee848, data_020ee856, gTreasureMapTitleRectHeights_020ee83a);
#endif
    struct Canvas_020200c0_4 canvas;
    InitCanvas_0205b20c(&canvas);
    SetCanvasCharacterData_0205b220(&canvas, characterData + characterDataOffset);
    SetCanvasRects_0205b228(&canvas, (int)rects, Enum_020e0df8_7);
#if defined(jpn)
    DrawCanvasText_0205b234((void*)&canvas, (short)6, (short)Enum_020e0df8_2, (int)((char*)display + 0x1b4 + 0x400), (unsigned char)Enum_020e0df8_15, (unsigned char)Enum_020e0df8_0);
    int var2 = func_020d2ff0((char*)display + 0x1b4 + 0x400);
    short levelX = (var2 / 2) * 10 + 7;
#else
    int titleWidth = DrawCanvasText_0205b234((void*)&canvas, (short)6, (short)Enum_020e0df8_2, (int)((char*)display + 0x1b4 + 0x400), (unsigned char)Enum_020e0df8_15, (unsigned char)Enum_020e0df8_0);
    short levelX = titleWidth + 9;
#endif
    DrawCanvasText_0205b234((void*)&canvas, levelX, (short)Enum_020e0df8_2, (int)((char*)display + 0x1f4 + 0x400), (unsigned char)Enum_020e0df8_15, (unsigned char)Enum_020e0df8_0);
}
