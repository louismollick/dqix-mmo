#include <globaldefs.h>

struct Struct_ov023_021fd464 {
    char unknown_0_[0x2a];
    unsigned short callbackIndex_2a_;
};

// USA: GetMenuTouchAreaCallback_ov023_021fd464
extern "C" ARM unsigned int GetMenuTouchAreaCallback_ov023_021fd464(struct Struct_ov023_021fd464* touchArea) {
    return touchArea->callbackIndex_2a_;
}
