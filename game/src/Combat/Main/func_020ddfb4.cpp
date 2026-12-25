#include <globaldefs.h>

struct Struct_020ddfb4_2;
extern "C" void GrowLoadingSlime_020ddffc(struct Struct_020ddfb4_2* slime);
struct Struct_020ddfb4;
extern "C" void ShrinkLoadingSlime_020de0c8(struct Struct_020ddfb4* slime);
extern "C" void WobbleLoadingSlime_020de038(void* slime);

struct Struct_020ddea0_2 {
    unsigned char unknown_0_[4];
    unsigned char state_4_;
};

// USA: AnimateLoadingSlime_020ddfb4
extern "C" ARM void AnimateLoadingSlime_020ddfb4(struct Struct_020ddea0_2* slime) {
    unsigned char state = slime->state_4_;
    if (state == 2) {
        GrowLoadingSlime_020ddffc((struct Struct_020ddfb4_2*)slime);
        return;
    }
    if (state == 1) return;
    if (state == 3) {
        WobbleLoadingSlime_020de038(slime);
        return;
    }
    if (state != 4) return;
    ShrinkLoadingSlime_020de0c8((struct Struct_020ddfb4*)slime);
}
