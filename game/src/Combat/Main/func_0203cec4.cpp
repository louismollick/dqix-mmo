#include <globaldefs.h>

struct Struct_0203cec4 {
    char unknown_0_[0x5c];
    unsigned int flags_5c_;
};

// USA: SetNPCSpriteWalkAnimationEnabled_0203cec4
extern "C" ARM void SetNPCSpriteWalkAnimationEnabled_0203cec4(struct Struct_0203cec4* sprite, int isEnabled) {
    if (isEnabled) {
        sprite->flags_5c_ |= 0x8;
    } else {
        sprite->flags_5c_ &= ~0x8;
    }
}
