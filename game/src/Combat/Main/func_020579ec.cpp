#include <globaldefs.h>
extern "C" void LoadPendingEffectResource_020555a0(struct Struct_020555a0*);


struct Struct_020579ec {
    char unknown_0_[0x1ec];
    Struct_020579ec* pNext_1ec_;  // 0x1ec
};

// USA: LoadPendingEffectResources_020579ec
extern "C" ARM void LoadPendingEffectResources_020579ec(Struct_020579ec** effectManager) {
    Struct_020579ec* effect = *effectManager;
    while (effect != NULL) {
        LoadPendingEffectResource_020555a0((struct Struct_020555a0*)(effect));
        effect = effect->pNext_1ec_;
    }
}
