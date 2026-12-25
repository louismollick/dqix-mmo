#include "host.h"
#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Combat/EntryGetterTypes.h"
#include "World/Object3D.h"
#include "Memory/SafeAllocator.h"
#include "Graphics/VRAMStaging.h"
#include "NitroSDK/LoadToVRAM.h"
#include "NitroSDK/Cache.h"
#include "NitroSDK/Graphics3D/Graphics3D.h"

struct Struct_0203db44 {
    NPC_0203e0a0 base_0_;
    char unknown_10_[8];
    Object3D* pModelObject_18_;
};

struct Struct_0203db44_2 {
    char unknown_0_[0x20];
    unsigned short tintColor_20_;
};

// USA: TintNPCModelPalette_0203db44
extern "C" ARM void TintNPCModelPalette_0203db44(void*, Struct_0203db44* npc, SafeAllocator* allocator) {
    unsigned short* tintedPalette;
    unsigned short* sourcePalette;
    unsigned int paletteSize;
    unsigned int paletteVRAMOffset;
    if (npc->pModelObject_18_ == NULL) return;
    GameState::GetInstance();
    Object3D* modelObject = npc->pModelObject_18_;
    Struct_0203db44_2* placement = (Struct_0203db44_2*)GetNPCPlacement_02040538(&npc->base_0_);
    if (placement == NULL) return;
    unsigned short tintColor = placement->tintColor_20_;
    unsigned short red = tintColor & 31;
    unsigned short green = (tintColor & 0x3e0) >> 5;
    unsigned short blue = (tintColor & 0x7c00) >> 10;
    LockStagedTextureVRAMCopying();
    MemoryMapTexturePalette();
    if (modelObject->pModel_ != NULL) {
        Nitro3DTextureSet* textureSet = modelObject->pModel_->GetTEX0();
        if (textureSet != NULL) {
            if (tintColor == 0 && modelObject->GetTexturePaletteOffset() == 0) {
                Nitro3D_LoadTexturePaletteToVRAM((Nitro3DTextureSet*)(textureSet), false);
            } else {
                paletteVRAMOffset = textureSet->block4VRAMLoadOffset;
                if (modelObject->GetTexturePaletteOffset() != 0)
                    paletteVRAMOffset = modelObject->GetTexturePaletteOffset();
                paletteSize = textureSet->block4NumEightBytes << 3;
                paletteVRAMOffset = (paletteVRAMOffset & 0xffff) << 3;
                sourcePalette = (unsigned short*)((char*)textureSet + textureSet->block4Offset);
                tintedPalette = (unsigned short*)allocator->Allocate(paletteSize);
                if (tintedPalette != NULL) {
                    for (unsigned int i = 0; i < paletteSize / 2; i++) {
                        unsigned short redSum = sourcePalette[i] & 31;
                        unsigned short greenSum = (sourcePalette[i] & 0x3e0) >> 5;
                        unsigned short blueSum = (sourcePalette[i] & 0x7c00) >> 10;
                        redSum += red;
                        greenSum += green;
                        blueSum += blue;
                        if (redSum > 31) redSum = 31;
                        if (greenSum > 31) greenSum = 31;
                        if (blueSum > 31) blueSum = 31;
                        tintedPalette[i] = redSum | (greenSum << 5) | (blueSum << 10);
                    }
                    host_tint(sourcePalette, tintedPalette, paletteSize, tintColor & 0x7fff);
                    CleanInvalidateCacheRange((const void*)(tintedPalette), paletteSize);
                    LoadToTexturePalette(tintedPalette, paletteVRAMOffset, paletteSize);
                }
            }
        }
    }
    MemoryUnmapTexturePalette();
    UnlockStagedTextureVRAMCopying();
}
