#include <globaldefs.h>

struct Struct_02066cc0 {
    short unknown_0_;
    short unknown_2_;
};

struct Struct_02066a6c_2 {
    char unknown_0_[0x440];
    struct Struct_02066cc0* unknown_440_;
};

// USA: GetWindowFramePosition_02066cc0
extern "C" ARM void GetWindowFramePosition_02066cc0(struct Struct_02066a6c_2* frame, short* x, short* y) {
    if (frame->unknown_440_ != NULL) {
        *x = frame->unknown_440_->unknown_0_;
        *y = frame->unknown_440_->unknown_2_;
    }
}
