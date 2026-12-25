#include <globaldefs.h>
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "Combat/MapDisplay.h"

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

extern "C" void* GetZone3D_02012fe4(void);
extern "C" int func_020d2ff0(const char* arg0);
extern "C" void* __clear(void* arg0, int arg1);
extern "C" void BuildCanvasRects_02023064(struct Struct_020200c0_3* rects, unsigned int rectCount, short* rectXs, short* rectYs, short* rectWidths, short* rectHeights);
extern "C" void InitCanvas_0205b20c(struct Canvas_020200c0_4* canvas);
extern "C" void SetCanvasCharacterData_0205b220(void* canvas, int characterData);
extern "C" void SetCanvasRects_0205b228(void* canvas, int rects, unsigned char rectCount);
extern "C" int DrawCanvasText_0205b234(void* canvas, short x, int y, char* text, int arg4, int arg5);

// USA: DrawMapNamePlateText_020230fc
extern "C" ARM void DrawMapNamePlateText_020230fc(Struct_02020554* subScreenDisplay, char* tileBuffer, int tileOffset) {
    short rectX[18];
    short rectY[18];
    short rectWidth[18];
    short rectHeight[18];
    struct Struct_020200c0_3 rects[18];
    struct Canvas_020200c0_4 canvas;
    int i;
    int textX;
    int mapNameWidth;
    int roundedMapNameWidth;

#if defined(jpn)
    Zone3D* var10 = (Zone3D*)GetZone3D_02012fe4();
#else
    GetZone3D_02012fe4();
    __clear(rectY, 0x24);
#endif
    for (i = 0; i < 0x12; i++) {
        rectX[i] = i * 8;
#if defined(jpn)
        rectY[i] = 0;
#endif
        rectWidth[i] = 8;
        rectHeight[i] = 0x10;
    }

    subScreenDisplay->unknown_5a8_ = 0;
#if defined(jpn)
    if (var10->substruct_c_.jpbuffer[0] != 0) {
#else
    if (subScreenDisplay->mapName_ba2_[0] != 0) {
#endif
        subScreenDisplay->unknown_5a8_ = 1;
        BuildCanvasRects_02023064(rects, 0x12, rectX, rectY, rectWidth, rectHeight);

#if defined(jpn)
        int var11 = (func_020d2ff0(var10->substruct_c_.jpbuffer) / 2 * 10) / 8 + 1;
        textX = var11 * 8 - func_020d2ff0(var10->substruct_c_.jpbuffer) / 2 * 10;
        textX /= 2;
#else
        mapNameWidth = subScreenDisplay->mapNameWidth_be4_;
        roundedMapNameWidth = (mapNameWidth + 7) & ~7;
        if (mapNameWidth > 0x90) {
            textX = -subScreenDisplay->mapNameScrollOffset_be8_;
        } else {
            textX = (roundedMapNameWidth - mapNameWidth) >> 1;
        }
#endif

        InitCanvas_0205b20c(&canvas);
        SetCanvasCharacterData_0205b220(&canvas, (int)(tileBuffer + tileOffset));
        SetCanvasRects_0205b228(&canvas, (int)rects, 0x12);

#if defined(jpn)
        DrawCanvasText_0205b234(&canvas, (short)textX, 3, var10->substruct_c_.jpbuffer, 10, 15);
#else
        DrawCanvasText_0205b234(&canvas, (short)textX, 3, subScreenDisplay->mapName_ba2_, 0xf, 0);
#endif
    }
}
