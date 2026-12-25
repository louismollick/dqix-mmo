#include <globaldefs.h>
#include "std_library_functions.h"

struct Struct_020de0ec {
    unsigned char unknown_0_[0x24];
    unsigned char colorFlags_24_;
};

// USA: PickLoadingSlimeColor_020de0ec
extern "C" ARM void PickLoadingSlimeColor_020de0ec(struct Struct_020de0ec* slime) {
    int roll = rand() % 10000;
    slime->colorFlags_24_ = 0;
    if (roll < 25) {
        slime->colorFlags_24_ |= 4;
        return;
    }
    if (roll < 200) {
        slime->colorFlags_24_ |= 2;
    } else {
        slime->colorFlags_24_ |= 1;
    }
}
