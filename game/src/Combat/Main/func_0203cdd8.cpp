#include <globaldefs.h>

struct Struct_0203cdd8 {
    char unknown_0_[0x64];
    int targetFacing_64_;
};

// USA: SetSpriteFacing_0203cdd8
extern "C" ARM void SetSpriteFacing_0203cdd8(struct Struct_0203cdd8* sprite, int angle) {
    int truncatedAngle = angle & ~0xff;
    sprite->targetFacing_64_ = angle;
    if ((unsigned int)(angle & 0xff) >= (unsigned int)-128) {
        truncatedAngle += 0x100;
    }
    sprite->targetFacing_64_ = truncatedAngle;
}
