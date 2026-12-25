#include "host.h"
#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/Model3D.h"
#include "Graphics/VRAMStaging.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "NitroSDK/Cache.h"


extern "C" GameObject* GetWingsObject_ov017_021bdbc0(unsigned char* gameResources);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);

struct Struct_ov017_021d6260 {
    int objectIndices_0_[14];
};
extern struct Struct_ov017_021d6260 gInitialPartyMemberPartObjectIndices_ov017_021d6260;
extern AllocatorUnion gMainHeap_02114e20;

static inline unsigned short inline_ov017_0218f968(unsigned short arg0) {
    return arg0 & 0x1f;
}

static inline unsigned short inline_ov017_0218f968_2(unsigned short arg0) {
    return (arg0 & 0x3e0) >> 5;
}

static inline unsigned short inline_ov017_0218f968_3(unsigned short arg0) {
    return (arg0 & 0x7c00) >> 10;
}

static inline unsigned int inline_ov017_0218fd34(Nitro3DTextureSet* arg0) {
    return (arg0->block4VRAMLoadOffset & 0xffff) << 3;
}

// USA: ApplyPartyMemberTint_ov017_0218fd34
extern "C" ARM void ApplyPartyMemberTint_ov017_0218fd34(unsigned char* gameResources, int memberIndex, unsigned short color) {
    GameState* gameState = GameState::GetInstance();

    struct Struct_ov017_021d6260 partObjectIndices = gInitialPartyMemberPartObjectIndices_ov017_021d6260;
    int partIndexBase = memberIndex * 12;
    partObjectIndices.objectIndices_0_[0] = memberIndex;
    partObjectIndices.objectIndices_0_[1] = partIndexBase + 0x13;
    partObjectIndices.objectIndices_0_[2] = partIndexBase + 0x14;
    partObjectIndices.objectIndices_0_[3] = partIndexBase + 0x16;
    partObjectIndices.objectIndices_0_[4] = partIndexBase + 0x17;
    partObjectIndices.objectIndices_0_[5] = partIndexBase + 0x18;
    partObjectIndices.objectIndices_0_[6] = partIndexBase + 0x19;
    partObjectIndices.objectIndices_0_[7] = partIndexBase + 0x1a;
    partObjectIndices.objectIndices_0_[8] = partIndexBase + 0x1b;
    partObjectIndices.objectIndices_0_[9] = partIndexBase + 0x1c;
    partObjectIndices.objectIndices_0_[10] = partIndexBase + 0x1d;

    unsigned short red = inline_ov017_0218f968(color);
    unsigned short green = inline_ov017_0218f968_2(color);
    unsigned short blue = inline_ov017_0218f968_3(color);

    unsigned short* tintedPalettes[13] = {0};

    int tintMode = 0;
    GameObject* member = gameState->GetGameObjectByIndex(partObjectIndices.objectIndices_0_[0]);
    if (member != NULL) {
        tintMode = member->obj3D_.GetField9e();
    }
    LockStagedTextureVRAMCopying();

    int i;
    int objectIndex;
    for (i = 0; (objectIndex = partObjectIndices.objectIndices_0_[i]) > -1; i++) {
        GameObject* object;
        if (objectIndex == 0xff) {
            object = GetWingsObject_ov017_021bdbc0(gameResources);
        } else {
            object = gameState->GetGameObjectByIndex(objectIndex);
        }
        if (object == NULL) {
            continue;
        }
        if (object->obj3D_.unknown_2_ <= -1 && objectIndex != 0xff) {
            continue;
        }
        Model3D* model = object->obj3D_.pModel_;
        if (model == NULL) {
            continue;
        }
        Nitro3DTextureSet* textureSet = model->GetTEX0();
        if (textureSet == NULL) {
            continue;
        }
        unsigned short* sourcePalette;
        unsigned int paletteSize;
        unsigned int vramOffset;
        vramOffset = inline_ov017_0218fd34(textureSet);
        sourcePalette = (unsigned short*)((char*)textureSet + textureSet->block4Offset);
        paletteSize = textureSet->block4NumEightBytes << 3;

        if (tintMode == 0) {
            tintedPalettes[i] = (unsigned short*)AllocateRoundedSize_02012d88(&gMainHeap_02114e20, paletteSize);
            if (tintedPalettes[i] == NULL) {
                continue;
            }
            for (unsigned int j = 0; j < paletteSize / 2; j++) {
                unsigned short addSourceColor = sourcePalette[j];
                unsigned short redSum = inline_ov017_0218f968(addSourceColor);
                unsigned short greenSum = inline_ov017_0218f968_2(addSourceColor);
                unsigned short blueSum = inline_ov017_0218f968_3(addSourceColor);
                redSum += red;
                greenSum += green;
                blueSum += blue;
                if (redSum > 31) {
                    redSum = 31;
                }
                if (greenSum > 31) {
                    greenSum = 31;
                }
                if (blueSum > 31) {
                    blueSum = 31;
                }
                tintedPalettes[i][j] = redSum | (greenSum << 5) | (blueSum << 10);
            }
            host_tint(sourcePalette, tintedPalettes[i], paletteSize, color & 0x7fff, false);
            CleanInvalidateCacheRange((const void*)(tintedPalettes[i]), paletteSize);
            StageMemoryToVRAM(VRAMSubregion_TexturePalette, tintedPalettes[i], vramOffset, paletteSize, false, true);
        } else if (tintMode == 1) {
            tintedPalettes[i] = (unsigned short*)AllocateRoundedSize_02012d88(&gMainHeap_02114e20, paletteSize);
            if (tintedPalettes[i] == NULL) {
                continue;
            }
            for (unsigned int j = 0; j < paletteSize / 2; j++) {
                tintedPalettes[i][j] = color;
            }
            host_tile_run(tintedPalettes[i], paletteSize / 2, color, false);
            CleanInvalidateCacheRange((const void*)(tintedPalettes[i]), paletteSize);
            StageMemoryToVRAM(VRAMSubregion_TexturePalette, tintedPalettes[i], vramOffset, paletteSize, false, true);
        } else if (tintMode == 2) {
            tintedPalettes[i] = (unsigned short*)AllocateRoundedSize_02012d88(&gMainHeap_02114e20, paletteSize);
            if (tintedPalettes[i] == NULL) {
                continue;
            }
            float redScale = red / 31.0f;
            float greenScale = green / 31.0f;
            float blueScale = blue / 31.0f;
            for (unsigned int j = 0; j < paletteSize / 2; j++) {
                unsigned short scaleSourceColor = sourcePalette[j];
                unsigned short sourceRed = inline_ov017_0218f968(scaleSourceColor);
                unsigned short sourceGreen = inline_ov017_0218f968_2(scaleSourceColor);
                unsigned short sourceBlue = inline_ov017_0218f968_3(scaleSourceColor);
                unsigned short scaledRed = sourceRed * redScale;
                unsigned short scaledGreen = sourceGreen * greenScale;
                unsigned short scaledBlue = sourceBlue * blueScale;
                tintedPalettes[i][j] = scaledRed | (scaledGreen << 5) | (scaledBlue << 10);
            }
            host_tint(sourcePalette, tintedPalettes[i], paletteSize, color & 0x7fff, true);
            CleanInvalidateCacheRange((const void*)(tintedPalettes[i]), paletteSize);
            StageMemoryToVRAM(VRAMSubregion_TexturePalette, tintedPalettes[i], vramOffset, paletteSize, false, true);
        }
    }
    UnlockStagedTextureVRAMCopying();

    for (unsigned int j = 0; j < 13; j++) {
        if (tintedPalettes[j] != NULL) {
            func_02012da4(&gMainHeap_02114e20, tintedPalettes[j]);
        }
    }
}
