#include <globaldefs.h>

struct Struct_020db3f4_2;
extern "C" ARM void ResetLoadingSlime_020dde64(struct Struct_020db3f4_2* slime);

struct Struct_020ddfb4 {
    unsigned char unknown_0_[0x18];
    int scale_18_;
};

// USA: ShrinkLoadingSlime_020de0c8
extern "C" ARM void ShrinkLoadingSlime_020de0c8(struct Struct_020ddfb4* slime) {
    slime->scale_18_ -= 0x333;
    if (slime->scale_18_ > 0) return;
    ResetLoadingSlime_020dde64((struct Struct_020db3f4_2*)slime);
}
