#include <globaldefs.h>

struct Struct_02042c3c {
    char unknown_0_[0x4];
    unsigned short width_4_;
    unsigned short height_6_;
};

struct Struct_02042b98 {
    char unknown_0_[0x440];
    struct Struct_02042c3c* pFrameRect_440_;
};

// USA: SetWindowFrameSize_02042c3c
extern "C" ARM void SetWindowFrameSize_02042c3c(struct Struct_02042b98* frame, int width, int height) {
    if (frame->pFrameRect_440_ != 0) {
        frame->pFrameRect_440_->width_4_ = width;
        frame->pFrameRect_440_->height_6_ = height;
    }
}
