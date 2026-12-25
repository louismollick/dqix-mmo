#include <globaldefs.h>

struct CanvasLayout_020e1cb8_2 {
    char unknown_0_[0x3f];
    unsigned char flags_3f_;
};

struct CanvasWindow_020e1cb8 {
    char unknown_0_[4];
    struct CanvasLayout_020e1cb8_2* pLayout_4_;
};

// USA: CloseCanvasWindow_020e1cb8
extern "C" ARM void CloseCanvasWindow_020e1cb8(struct CanvasWindow_020e1cb8* canvasWindow) {
    canvasWindow->pLayout_4_->flags_3f_ &= ~1;
    canvasWindow->pLayout_4_->flags_3f_ |= 2;
}
