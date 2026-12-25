#include <globaldefs.h>

struct Struct_020200c0_3 {
    int characterOffset_0_;
    short x_4_;
    short y_6_;
    short width_8_;
    short height_a_;
};

extern "C" void func_02020520(struct Struct_020200c0_3* arg0);

// USA: BuildCanvasRects_02023064
extern "C" ARM void BuildCanvasRects_02023064(struct Struct_020200c0_3* rects, unsigned int rectCount, short* rectXs, short* rectYs, short* rectWidths, short* rectHeights) {
    int characterOffset = 0;
    unsigned int i;
    for (i = 0; i < rectCount; i++) {
        struct Struct_020200c0_3* rect = &rects[i];
        func_02020520(rect);
        rect->characterOffset_0_ = characterOffset;
        rect->x_4_ = rectXs[i];
        rect->y_6_ = rectYs[i];
        rect->width_8_ = rectWidths[i];
        rect->height_a_ = rectHeights[i];
        characterOffset += (rectWidths[i] * rectHeights[i]) / 2;
    }
}
