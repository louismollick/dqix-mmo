#include <globaldefs.h>

struct Struct_0202f6a4_2 {
    char unknown_0_[0x8];
    int state_8_;
    int unknown_c_;
    int widthScale_10_;
    int heightScale_14_;
};

struct Struct_0202f6a4 {
    char unknown_0_[0x440];
    struct Struct_0202f6a4_2* pFrameRect_440_;
};

// USA: OpenWindowFrame_0202f6a4
extern "C" ARM void OpenWindowFrame_0202f6a4(struct Struct_0202f6a4* frame) {
    if (frame->pFrameRect_440_ == 0) {
        return;
    }
    frame->pFrameRect_440_->widthScale_10_ = 0x1000;
    frame->pFrameRect_440_->heightScale_14_ = 0;
    frame->pFrameRect_440_->state_8_ = 1;
}
