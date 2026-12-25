#include <globaldefs.h>

extern "C" void* RestageEffectResourcePalette_02055624(void* effect);
extern "C" void* RestageEffectResourceImage_0205560c(void* effect);

struct EffectResource_02058564 {
    unsigned char unknown_0_[0x1ec];
    struct EffectResource_02058564* pNext_1ec_;
};

struct EffectManager_02058564_2 {
    struct EffectResource_02058564* pEffectResources_0_;
    int effectResourceCount_4_;
};

// USA: RestageEffectResourceTextures_02058564
extern "C" ARM void RestageEffectResourceTextures_02058564(struct EffectManager_02058564_2* effectManager) {
    struct EffectResource_02058564* effect;
    if (effectManager->effectResourceCount_4_ <= 0) return;
    effect = effectManager->pEffectResources_0_;
    while (effect != NULL) {
        RestageEffectResourcePalette_02055624(effect);
        RestageEffectResourceImage_0205560c(effect);
        effect = effect->pNext_1ec_;
    }
}
