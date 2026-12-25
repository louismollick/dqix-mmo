#include <globaldefs.h>
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "NitroSDK/Graphics3D/Graphics3D.h"

// USA: FinishZoneAtmosphericEffectsLoad_0201498c
extern "C" ARM int FinishZoneAtmosphericEffectsLoad_0201498c(void* zone) {
    Zone3D* loadingZone = static_cast<Zone3D*>(zone);
    AtmosphericEffectSet* effectSet = &loadingZone->atmosphericEffects_;
    if (!effectSet->IsArchiveLoaded())
        return 0;

    effectSet->ProcessArchive(effectSet, loadingZone->pAllocator_68_, loadingZone->textureArena_50_);
    AtmosphericEffect* effect = effectSet->GetFirstEffect();
    while (effect != NULL) {
        Model3D* model = effect->object_.pModel_;
        if (model != NULL) {
            Nitro3DTextureSet* textureSet = model->GetTEX0();
            if (textureSet != NULL) {
                loadingZone->textureImageMemory_ += Nitro3D_GetTextureBlock1Length((const Nitro3DTextureSet*)(textureSet));
                loadingZone->texturePaletteMemory_ += Nitro3D_GetTextureBlock4Length((const Nitro3DTextureSet*)(textureSet));
            }
        }
        effect = effect->pNext_;
    }
    return 1;
}
