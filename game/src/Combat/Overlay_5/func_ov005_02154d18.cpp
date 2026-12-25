#include <globaldefs.h>

struct Struct_ov005_02154d18 {
    char unknown_0_[8];
    int leftOffset_8_;
    char unknown_c_[4];
    int topOffset_10_;
    char unknown_14_[4];
    int targetX_18_;
    int targetY_1c_;
};

// USA: SetSelectionFrameTargetPosition_ov005_02154d18
extern "C" ARM void SetSelectionFrameTargetPosition_ov005_02154d18(Struct_ov005_02154d18* frame, int x, int y) {
    frame->targetX_18_ = x + frame->leftOffset_8_;
    frame->targetY_1c_ = y + frame->topOffset_10_;
}
