#include <globaldefs.h>
#include "World/Object3D.h"

struct NPCModel_0203d028_21 {
    char unknown_0_[0xcc];
    int unknown_cc_;
    int animationFlags_d0_;
};

// USA: SetNPCModelAnimation_020415b0
extern "C" ARM int SetNPCModelAnimation_020415b0(NPCModel_0203d028_21* model, int animationName, int) {
    model->unknown_cc_ = animationName;
    return ((Object3D*)model)->MaybeSetRegularAnimation((char const*)animationName, model->animationFlags_d0_);
}
