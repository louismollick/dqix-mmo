#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

struct EffectResource_020553ac;
extern "C" void ResetEffectResource_020553ac(struct EffectResource_020553ac* effect);
extern "C" int LoadEffectResourceArchive_020553ec(void* effect, int effectId, void* allocator, int fileData, int fileSize);

struct EffectResource_02057de0 {
    unsigned char unknown_0_[0x1ec];
    struct EffectResource_02057de0* pNext_1ec_;
};

struct EffectManager_02057de0_2 {
    struct EffectResource_02057de0* pEffectResources_0_;
    int unknown_4_;
};

// USA: LoadEffectResource_02057de0
extern "C" ARM int LoadEffectResource_02057de0(EffectManager_02057de0_2* effectManager, int effectId, SafeAllocator* allocator, int fileData, int fileSize) {
    EffectResource_02057de0* effect = (EffectResource_02057de0*)allocator->Allocate(0x1f0);
    if (effect == NULL) return -1;
    ResetEffectResource_020553ac((struct EffectResource_020553ac*)effect);
    if (LoadEffectResourceArchive_020553ec(effect, effectId, allocator, fileData, fileSize) == 0) return -1;
    EffectResource_02057de0** link = &effectManager->pEffectResources_0_;
    while (*link != NULL) link = &(*link)->pNext_1ec_;
    *link = effect;
    return effectManager->unknown_4_++;
}
