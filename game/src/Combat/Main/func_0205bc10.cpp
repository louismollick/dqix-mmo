#include <globaldefs.h>

struct Struct_0205bc10 {
    char unknown_0_[0x4c];
    unsigned char isTouchedAgain_4c_;
    unsigned char unknown_4d_;
    unsigned char isTouched_4e_;
};

// USA: ResetTouchMenuCursorInput_0205bc10
extern "C" ARM void ResetTouchMenuCursorInput_0205bc10(struct Struct_0205bc10* cursor) {
    cursor->isTouchedAgain_4c_ = 0;
    cursor->unknown_4d_ = 0;
    cursor->isTouched_4e_ = 0;
}
