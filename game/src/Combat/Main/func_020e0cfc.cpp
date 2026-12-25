#include <globaldefs.h>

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
extern "C" int func_020420e8(char*, int);
extern "C" int DrawCanvasText_0205b234(void*, short, short, int, unsigned char, unsigned char);

#if defined(jpn)
extern short data_020ee908[];
extern short data_020ee926[];
extern short data_020ee90e[];
extern short data_020ee932[];
enum { Enum_020e0cfc_4 = 3 };
#else
extern short gTreasureMapDiscoveredAndClearedByRectXs_020ee818[];
extern short gTreasureMapDiscoveredAndClearedByRectYs_020ee800[];
extern short data_020ee810[];
extern short data_020ee808[];
enum { Enum_020e0cfc_4 = 4 };
#endif

// JPN: func_020e292c
// USA: DrawTreasureMapDiscoveredAndClearedBy_020e0cfc
extern "C" ARM void DrawTreasureMapDiscoveredAndClearedBy_020e0cfc(void* display, int characterData, int characterDataOffset, int) {
    struct Struct_020200c0_3 rects[Enum_020e0cfc_4];
#if defined(jpn)
    BuildCanvasRects_02023064(rects, Enum_020e0cfc_4, data_020ee908, data_020ee926, data_020ee90e, data_020ee932);
#else
    BuildCanvasRects_02023064(rects, Enum_020e0cfc_4, gTreasureMapDiscoveredAndClearedByRectXs_020ee818, gTreasureMapDiscoveredAndClearedByRectYs_020ee800, data_020ee810, data_020ee808);

    int discoveredByWidth = func_020420e8((char*)display + 0x2f4 + 0x400, 0);
    int clearedByWidth = func_020420e8((char*)display + 0x324 + 0x400, 0);

#endif
    struct Canvas_020200c0_4 canvas;
    InitCanvas_0205b20c(&canvas);
    SetCanvasCharacterData_0205b220(&canvas, characterData + characterDataOffset);
    SetCanvasRects_0205b228(&canvas, (int)rects, Enum_020e0cfc_4);

#if defined(jpn)
    DrawCanvasText_0205b234(&canvas, (short)45, (short)5, (int)((char*)display + 0x288 + 0x400), (unsigned char)10, (unsigned char)15);
    DrawCanvasText_0205b234(&canvas, (short)45, (short)17, (int)((char*)display + 0x298 + 0x400), (unsigned char)10, (unsigned char)15);
#else
    DrawCanvasText_0205b234(&canvas, (short)(0x5f - discoveredByWidth), (short)0x14, (int)((char*)display + 0x2f4 + 0x400), (unsigned char)0xf, (unsigned char)0);
    DrawCanvasText_0205b234(&canvas, (short)(0x5f - clearedByWidth), (short)0x2c, (int)((char*)display + 0x324 + 0x400), (unsigned char)0xf, (unsigned char)0);
#endif
}
