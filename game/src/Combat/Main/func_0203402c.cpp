#include <globaldefs.h>

struct Struct_0203402c {
    char unknown_0_[0xc4];
    unsigned short pitfallTime_c4_0_ : 15;
    unsigned short unknown_c5_7_ : 1;
};

// USA: IsInPitfall_0203402c
extern "C" ARM int IsInPitfall_0203402c(struct Struct_0203402c* gameObject) {
    return gameObject->pitfallTime_c4_0_ != 0;
}
