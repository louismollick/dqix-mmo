#include <globaldefs.h>

struct Struct_ov005_02154d34 {
    char unknown_0_[8];
    int leftOffset_8_;
    char unknown_c_[4];
    int topOffset_10_;
    char unknown_14_[0x14];
    int x_28_;
    int y_2c_;
};

// USA: SetSelectionFramePosition_ov005_02154d34
extern "C" ARM void SetSelectionFramePosition_ov005_02154d34(Struct_ov005_02154d34* frame, int x, int y) {
    frame->x_28_ = x + frame->leftOffset_8_;
    frame->y_2c_ = y + frame->topOffset_10_;
}
