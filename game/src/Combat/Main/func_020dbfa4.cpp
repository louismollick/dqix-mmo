#include <globaldefs.h>
extern "C" void* GetEffectManager_02057924(void);

extern "C" void PlayEffect_02057fb4(void* effectManager, int effectId, void* params);

struct Struct_020dbfa4 {
    char unknown_0_[8];
    int effectId_8_;
    char unknown_c_[4];
    int loadState_10_;
    unsigned char isPlaying_14_;
};

// USA: PlayLoadedEffect_020dbfa4
extern "C" ARM void PlayLoadedEffect_020dbfa4(struct Struct_020dbfa4* effectLoader, int effectParams) {
    if (effectLoader->loadState_10_ == 2 && effectLoader->isPlaying_14_ == 0) {
        PlayEffect_02057fb4(GetEffectManager_02057924(), effectLoader->effectId_8_, (void*)effectParams);
        effectLoader->isPlaying_14_ = 1;
    }
}
