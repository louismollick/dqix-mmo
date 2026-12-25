#include "host.h"
#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/Model3D.h"
#include "Graphics/VRAMStaging.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "NitroSDK/Cache.h"


extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);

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

// USA: TintGameObjectPalette_ov017_0218f968
extern "C" ARM void TintGameObjectPalette_ov017_0218f968(unsigned char* gameResources, int objectIndex, unsigned short color) {
    GameState* gameState = GameState::GetInstance();

    unsigned short red = inline_ov017_0218f968(color);
    unsigned short green = inline_ov017_0218f968_2(color);
    unsigned short blue = inline_ov017_0218f968_3(color);

    unsigned short* tintedPalette = NULL;

    LockStagedTextureVRAMCopying();

    GameObject* object = gameState->GetGameObjectByIndex(objectIndex);
    if (object != NULL && object->obj3D_.pModel_ != NULL) {
        Nitro3DTextureSet* textureSet = object->obj3D_.pModel_->GetTEX0();
        if (textureSet != NULL) {
            if (object->obj3D_.GetField9e() == 0) {
                unsigned int addPaletteOffset = textureSet->block4VRAMLoadOffset;
                addPaletteOffset = object->obj3D_.GetTexturePaletteOffset() != 0 ? object->obj3D_.GetTexturePaletteOffset() : addPaletteOffset;
                unsigned int addPaletteSize = textureSet->block4NumEightBytes << 3;
                unsigned int addVRAMOffset = (addPaletteOffset & 0xffff) << 3;
                unsigned short* addSourcePalette = (unsigned short*)((char*)textureSet + textureSet->block4Offset);
                tintedPalette = (unsigned short*)AllocateRoundedSize_02012d88(&gMainHeap_02114e20, addPaletteSize);
                if (tintedPalette != NULL) {
                    for (unsigned int i = 0; i < addPaletteSize / 2; i++) {
                        unsigned short addSourceColor = addSourcePalette[i];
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
                        tintedPalette[i] = redSum | (greenSum << 5) | (blueSum << 10);
                    }
                    host_tint(addSourcePalette, tintedPalette, addPaletteSize, color & 0x7fff, false);
                    CleanInvalidateCacheRange((const void*)(tintedPalette), addPaletteSize);
                    StageMemoryToVRAM(VRAMSubregion_TexturePalette, tintedPalette, addVRAMOffset, addPaletteSize, false, true);
                }
            } else if (object->obj3D_.GetField9e() == 1) {
                unsigned int fillPaletteOffset = textureSet->block4VRAMLoadOffset;
                fillPaletteOffset = object->obj3D_.GetTexturePaletteOffset() != 0 ? object->obj3D_.GetTexturePaletteOffset() : fillPaletteOffset;
                unsigned int fillPaletteSize = textureSet->block4NumEightBytes << 3;
                unsigned int fillVRAMOffset = (fillPaletteOffset & 0xffff) << 3;
                tintedPalette = (unsigned short*)AllocateRoundedSize_02012d88(&gMainHeap_02114e20, fillPaletteSize);
                if (tintedPalette != NULL) {
                    for (unsigned int i = 0; i < fillPaletteSize / 2; i++) {
                        tintedPalette[i] = color;
                    }
                    host_tile_run(tintedPalette, fillPaletteSize / 2, color, false);
                    CleanInvalidateCacheRange((const void*)(tintedPalette), fillPaletteSize);
                    StageMemoryToVRAM(VRAMSubregion_TexturePalette, tintedPalette, fillVRAMOffset, fillPaletteSize, false, true);
                }
            } else if (object->obj3D_.GetField9e() == 2) {
                unsigned short* scaleSourcePalette;
                unsigned int scaleVRAMOffset = textureSet->block4VRAMLoadOffset;
                scaleVRAMOffset = object->obj3D_.GetTexturePaletteOffset() != 0 ? object->obj3D_.GetTexturePaletteOffset() : scaleVRAMOffset;
                unsigned int scalePaletteSize = textureSet->block4NumEightBytes << 3;
                scaleVRAMOffset = (scaleVRAMOffset & 0xffff) << 3;
                scaleSourcePalette = (unsigned short*)((char*)textureSet + textureSet->block4Offset);
                tintedPalette = (unsigned short*)AllocateRoundedSize_02012d88(&gMainHeap_02114e20, scalePaletteSize);
                if (tintedPalette != NULL) {
                    float redScale = red / 31.0f;
                    float greenScale = green / 31.0f;
                    float blueScale = blue / 31.0f;
                    for (unsigned int i = 0; i < scalePaletteSize / 2; i++) {
                        unsigned short scaleSourceColor = scaleSourcePalette[i];
                        unsigned short sourceRed = inline_ov017_0218f968(scaleSourceColor);
                        unsigned short sourceGreen = inline_ov017_0218f968_2(scaleSourceColor);
                        unsigned short sourceBlue = inline_ov017_0218f968_3(scaleSourceColor);
                        unsigned short scaledRed = sourceRed * redScale;
                        unsigned short scaledGreen = sourceGreen * greenScale;
                        unsigned short scaledBlue = sourceBlue * blueScale;
                        tintedPalette[i] = scaledRed | (scaledGreen << 5) | (scaledBlue << 10);
                    }
                    host_tint(scaleSourcePalette, tintedPalette, scalePaletteSize, color & 0x7fff, true);
                    CleanInvalidateCacheRange((const void*)(tintedPalette), scalePaletteSize);
                    StageMemoryToVRAM(VRAMSubregion_TexturePalette, tintedPalette, scaleVRAMOffset, scalePaletteSize, false, true);
                }
            }
        }
    }
    UnlockStagedTextureVRAMCopying();

    if (tintedPalette != NULL) {
        func_02012da4(&gMainHeap_02114e20, tintedPalette);
    }
}
