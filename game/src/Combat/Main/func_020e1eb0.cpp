#include <globaldefs.h>

struct Struct_020e1eb0_2 {
    char unknown_0_[0x38];
    unsigned char unknown_38_;
    unsigned char unknown_39_;
};

struct Struct_020e1eb0 {
    short left_0_;
    short top_2_;
    short right_4_;
    short bottom_6_;
};

struct Struct_020e1e4c {
    char unknown_0_[4];
    struct Struct_020e1eb0_2* unknown_4_;
    signed char unknown_8_;
    char unknown_9_;
    struct Struct_020e1eb0 entryBounds_a_[1];
};

// USA: FindCanvasEntryAtPoint_020e1eb0
extern "C" ARM int FindCanvasEntryAtPoint_020e1eb0(struct Struct_020e1e4c* canvasWindow, int x, int y) {
    int i;
    for (i = 0; i < canvasWindow->unknown_8_; i++) {
        struct Struct_020e1eb0_2* var1 = canvasWindow->unknown_4_;
        int left = var1->unknown_38_ + canvasWindow->entryBounds_a_[i].left_0_;
        int top = var1->unknown_39_ + canvasWindow->entryBounds_a_[i].top_2_;
        int right = var1->unknown_38_ + canvasWindow->entryBounds_a_[i].right_4_;
        int bottom = var1->unknown_39_ + canvasWindow->entryBounds_a_[i].bottom_6_;
        if (left <= x && x <= right && top <= y && y <= bottom) {
            return i;
        }
    }
    return -1;
}
