#include <globaldefs.h>

struct EffectLoader_020dbd9c {
    int unknown_0_;
    int unknown_4_;
    int effectId_8_;
    int loadTaskId_c_;
    int loadState_10_;
    unsigned char isPlaying_14_;
};

// USA: InitEffectLoader_020dbd9c
extern "C" ARM void InitEffectLoader_020dbd9c(struct EffectLoader_020dbd9c* effectLoader) {
    effectLoader->unknown_0_ = 0;
    effectLoader->unknown_4_ = 0;
    effectLoader->effectId_8_ = 0;
    effectLoader->loadTaskId_c_ = -1;
    effectLoader->loadState_10_ = 0;
    effectLoader->isPlaying_14_ = 0;
}
