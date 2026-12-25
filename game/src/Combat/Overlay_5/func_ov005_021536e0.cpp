#include <globaldefs.h>

struct Struct_ov005_021536e0 {
    int pCorners_0_;
    int cornerSize_4_;
    int leftOffset_8_;
    int rightOffset_c_;
    int topOffset_10_;
    int bottomOffset_14_;
    int targetX_18_;
    int targetY_1c_;
    int targetWidth_20_;
    int targetHeight_24_;
    int x_28_;
    int y_2c_;
    int width_30_;
    int height_34_;
    int depth_38_;
};

// USA: InitSelectionFrame_ov005_021536e0
extern "C" ARM Struct_ov005_021536e0* InitSelectionFrame_ov005_021536e0(Struct_ov005_021536e0* frame) {
    frame->pCorners_0_ = 0;
    frame->cornerSize_4_ = 0x8000;
    frame->rightOffset_c_ = 0;
    frame->leftOffset_8_ = 0;
    frame->bottomOffset_14_ = 0;
    frame->topOffset_10_ = 0;
    frame->targetY_1c_ = 0;
    frame->targetX_18_ = 0;
    frame->targetHeight_24_ = 0;
    frame->targetWidth_20_ = 0;
    frame->y_2c_ = 0;
    frame->x_28_ = 0;
    frame->height_34_ = 0;
    frame->width_30_ = 0;
    frame->depth_38_ = 0;
    return frame;
}
