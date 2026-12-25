#include <globaldefs.h>

struct Struct_020e1e24_2 {
    char unknown_0_[0x38];
    unsigned char x_38_;
    unsigned char y_39_;
};

struct Struct_020e1e24 {
    int unknown_0_;
    struct Struct_020e1e24_2* pLayout_4_;
};

// USA: GetCanvasCursorPosition_020e1e24
extern "C" ARM void GetCanvasCursorPosition_020e1e24(struct Struct_020e1e24* canvasWindow, unsigned short* outX, unsigned short* outY, int cursorIndex) {
    *outX = canvasWindow->pLayout_4_->x_38_ + 0xc;
    *outY = canvasWindow->pLayout_4_->y_39_ + 8 + (cursorIndex << 4);
}
