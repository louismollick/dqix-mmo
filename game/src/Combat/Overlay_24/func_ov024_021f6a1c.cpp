#include <globaldefs.h>

struct ActionEffectList_ov024_021f6a1c { char unknown_0_[0xc0]; int count_c0_; };

extern "C" void CopyActionEffect_ov024_021f6a4c(void* destination, void* source);

// USA: AppendActionEffect_ov024_021f6a1c
extern "C" ARM void AppendActionEffect_ov024_021f6a1c(struct ActionEffectList_ov024_021f6a1c* effects, void* effect) {
    if (effects->count_c0_ < 0x10) {
        CopyActionEffect_ov024_021f6a4c((char*)effects + effects->count_c0_ * 0xc, effect);
        effects->count_c0_ = effects->count_c0_ + 1;
    }
}
