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
extern "C" int func_020d2ff0(const char* arg0);
extern "C" int DrawCanvasText_0205b234(void*, short, short, int, unsigned char, unsigned char);

#if defined(jpn)
extern short data_020ee9e6[];
extern short data_020ee998[];
extern short data_020ee9b2[];
#else
extern short gTreasureMapTreasureListRectXs_020ee864[];
extern short gTreasureMapTreasureListRectYs_020ee87e[];
extern short data_020ee898[];
#endif
extern short data_020ee8b2[];

#if defined(jpn)
enum {
    Enum_020e0b4c_72 = 0x24, Enum_020e0b4c_1748 = 0x668,
    Enum_020e0b4c_116 = 100, Enum_020e0b4c_120 = 110, Enum_020e0b4c_125 = 120, Enum_020e0b4c_15 = 16,
    Enum_020e0b4c_15_2 = 10, Enum_020e0b4c_0 = 15
};
#else
enum {
    Enum_020e0b4c_72 = 0x48, Enum_020e0b4c_1748 = 0x6d4,
    Enum_020e0b4c_116 = 116, Enum_020e0b4c_120 = 120, Enum_020e0b4c_125 = 125, Enum_020e0b4c_15 = 15,
    Enum_020e0b4c_15_2 = 15, Enum_020e0b4c_0 = 0
};
#endif

// JPN: func_020e2788
// USA: DrawTreasureMapTreasureList_020e0b4c
extern "C" ARM void DrawTreasureMapTreasureList_020e0b4c(void* display, void* characterData, int characterDataOffset, int) {
    struct Struct_020200c0_3 rects[13];
#if defined(jpn)
    BuildCanvasRects_02023064(rects, 13, data_020ee9e6, data_020ee998, data_020ee9b2, data_020ee8b2);
#else
    BuildCanvasRects_02023064(rects, 13, gTreasureMapTreasureListRectXs_020ee864, gTreasureMapTreasureListRectYs_020ee87e, data_020ee898, data_020ee8b2);
#endif
    struct Canvas_020200c0_4 canvas;
    InitCanvas_0205b20c(&canvas);
    SetCanvasCharacterData_0205b220(&canvas, (int)characterData + characterDataOffset);
    SetCanvasRects_0205b228(&canvas, (int)rects, 13);
    for (int row = 0; row < 3; row++) {
        DrawCanvasText_0205b234(&canvas, (short)0xa, (short)(row * 13 + 0x10), (int)((char*)display + 0x1fc + 0x400 + row * Enum_020e0b4c_72), (unsigned char)Enum_020e0b4c_15_2, (unsigned char)Enum_020e0b4c_0);
        char* dropRateText = (char*)display + Enum_020e0b4c_1748 + row * 8;
        if (func_020d2ff0(dropRateText) == 3) {
            DrawCanvasText_0205b234(&canvas, (short)Enum_020e0b4c_116, (short)(row * 13 + 0x10), (int)dropRateText, (unsigned char)Enum_020e0b4c_15_2, (unsigned char)Enum_020e0b4c_0);
        } else if (func_020d2ff0(dropRateText) == 2) {
            DrawCanvasText_0205b234(&canvas, (short)Enum_020e0b4c_120, (short)(row * 13 + 0x10), (int)dropRateText, (unsigned char)Enum_020e0b4c_15_2, (unsigned char)Enum_020e0b4c_0);
        } else if (func_020d2ff0(dropRateText) == 1) {
            DrawCanvasText_0205b234(&canvas, (short)Enum_020e0b4c_125, (short)(row * 13 + Enum_020e0b4c_15), (int)dropRateText, (unsigned char)Enum_020e0b4c_15_2, (unsigned char)Enum_020e0b4c_0);
        } else {
            DrawCanvasText_0205b234(&canvas, (short)Enum_020e0b4c_116, (short)(row * 13 + 0x10), (int)dropRateText, (unsigned char)Enum_020e0b4c_15_2, (unsigned char)Enum_020e0b4c_0);
        }
    }
}
