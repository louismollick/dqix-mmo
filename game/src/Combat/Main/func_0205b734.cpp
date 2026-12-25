#include "host.h"
#include <globaldefs.h>

struct CanvasRect_0205b1ac {
    int characterOffset_0_;
    short x_4_;
    short y_6_;
    short width_8_;
    short height_a_;
};
struct Canvas_0205b734 {
    unsigned char* pCharacterData_0_;
    CanvasRect_0205b1ac* pRects_4_;
    unsigned char rectCount_8_;
};
extern "C" CanvasRect_0205b1ac* FindCanvasRect_0205b1ac(CanvasRect_0205b1ac*, unsigned int, int, int);

// USA: FillCanvasRect_0205b734
extern "C" ARM void FillCanvasRect_0205b734(Canvas_0205b734* canvas, short left, short top, short right, short bottom, unsigned char pixelValue) {
    unsigned char* characterData = canvas->pCharacterData_0_;
    unsigned char rectCount;
    unsigned char highNibble;
    unsigned char lowNibble;
    short x;
    short i;
    short j;
    CanvasRect_0205b1ac* rects;
    if (!characterData || !(rects = canvas->pRects_4_)) return;
    host_rect(canvas, pixelValue, left, top, right, bottom, 0);
    lowNibble = pixelValue & 15;
    highNibble = lowNibble << 4;
    rectCount = canvas->rectCount_8_;
    short width = right - left;
    short height = bottom - top;
    for (i = 0; i < height; i++) {
        x = left;
        for (j = 0; j < width; x++, j++) {
            CanvasRect_0205b1ac* rect = FindCanvasRect_0205b1ac(rects, rectCount, x, top);
            if (rect) {
                unsigned char* tile = characterData + rect->characterOffset_0_;
                short rectX = x - rect->x_4_;
                short rectY = top - rect->y_6_;
                tile += (((short)(rectY >> 3) * (short)(rect->width_8_ >> 3) + (rectX >> 3)) << 5);
                short tileY = rectY & 7;
                short tileX = rectX & 7;
                int byteIndex = (tileY << 2) + (tileX >> 1);
                if (rectX & 1) {
                    tile[byteIndex] &= 15;
                    tile[byteIndex] |= highNibble;
                } else {
                    tile[byteIndex] &= 0xf0;
                    tile[byteIndex] |= lowNibble;
                }
            }
        }
        top++;
    }
}
