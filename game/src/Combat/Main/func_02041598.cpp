#include <globaldefs.h>
#include "World/Object3D.h"

struct Struct_0203d028_20 {
    char unknown_0_[0xc4];
    char animationIndex_c4_;
    char unknown_c5_[0xb];
    int animationFlags_d0_;
};

// USA: SetNPCModelAnimationByIndex_02041598
extern "C" ARM int SetNPCModelAnimationByIndex_02041598(struct Struct_0203d028_20* model, int animationIndex, int) {
    model->animationIndex_c4_ = animationIndex;
    return ((Object3D*)model)->MaybeSetBCFGAnimation((unsigned char)animationIndex, model->animationFlags_d0_);
}
