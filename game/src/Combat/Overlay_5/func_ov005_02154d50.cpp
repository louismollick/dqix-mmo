#include <globaldefs.h>

struct Struct_ov005_02154d50 {
    char unknown_0_[8];
    int leftOffset_8_;
    int rightOffset_c_;
    int topOffset_10_;
    int bottomOffset_14_;
    char unknown_18_[8];
    int targetWidth_20_;
    int targetHeight_24_;
};

// USA: SetSelectionFrameTargetSize_ov005_02154d50
extern "C" ARM void SetSelectionFrameTargetSize_ov005_02154d50(Struct_ov005_02154d50* frame, int width, int height) {
    frame->targetWidth_20_ = frame->rightOffset_c_ + (width - frame->leftOffset_8_);
    frame->targetHeight_24_ = frame->bottomOffset_14_ + (height - frame->topOffset_10_);
}
