#include <globaldefs.h>
#include "Graphics/VRAMStaging.h"
#include "Graphics/Model3D.h"
#include "World/Object3D.h"

#if defined(jpn)
#define data_ov023_021fd68a data_ov023_021fc952
#endif

struct Struct_ov023_021e540c_2 {
    short itemIds_0_[10];
    unsigned char gender_14_0_ : 1;
    unsigned char skinColor_14_1_ : 3;
    unsigned char eyeColor_14_4_ : 4;
    unsigned char hairColor_15_0_ : 4;
    unsigned char unknown_15_4_ : 4;
};

struct Struct_ov023_021e540c_3 {
    char unknown_0_[0x488];
    Struct_ov023_021e540c_2 appearance_488_;
};

struct Struct_ov023_021e540c_4 {
    char unknown_0_[0x68];
    unsigned int paletteAllocation_68_0_ : 16;
    unsigned int unknown_6a_0_ : 16;
    unsigned int unknown_6c_;
};

struct ItemTable_0201099c_10;
struct Struct_020730e0_2;
struct ItemData_0201099c_9 { void* unknown_0_; };

struct Struct_ov023_021e540c_5 {
    Object3D partObjects_0_[10];
    SafeAllocator unknown_6b8_[10];
    SafeAllocator unknown_780_;
    Struct_ov023_021e540c_4 partTextureArenas_794_[10];
    short unknown_bf4_[12];
    ItemTable_0201099c_10* pItemTable_c0c_;
    char unknown_c10_[5];
    unsigned char memberIndex_c15_;
    char unknown_c16_[2];
    Struct_ov023_021e540c_3* pMemberData_c18_;
};

struct Struct_ov023_021e540c {
    unsigned short hairPalettes_0_[10][2];
    unsigned short twoColorSkinPalettes_28_[8][2];
    unsigned short fourColorSkinPalettes_48_[8][4];
    unsigned short eightColorSkinPalettes_88_[8][8];
    unsigned short eyePalettes_108_[16][2];
};

extern "C" unsigned short (*GetCharacterPalettes_02099cac())[2];
extern "C" void GetAppearancePartItemIds_ov023_021e5fdc(void* memberIndex, short* partItemIds, short* appearance);
extern "C" ItemData_0201099c_9* FindItemData_020dedd0(ItemTable_0201099c_10* itemTable, int itemId);
extern "C" int func_020de2a4(Struct_020730e0_2* arg0, int arg1, int arg2);
extern short data_ov023_021fd68a[];

// USA: StageCharacterModelPalettes_ov023_021e540c
extern "C" ARM void StageCharacterModelPalettes_ov023_021e540c(Struct_ov023_021e540c_5* characterModel) {
    Struct_ov023_021e540c_2* appearance = &characterModel->pMemberData_c18_->appearance_488_;
    Struct_ov023_021e540c* characterPalettes = (Struct_ov023_021e540c*)GetCharacterPalettes_02099cac();
    unsigned int skinColor = appearance->skinColor_14_1_;
    unsigned int eyeColor = appearance->eyeColor_14_4_;
    unsigned int facePaletteAddress = characterModel->partTextureArenas_794_[2].paletteAllocation_68_0_ << 3;
    StageMemoryToVRAM(VRAMSubregion_TexturePalette, characterPalettes->hairPalettes_0_[appearance->hairColor_15_0_], facePaletteAddress + 0x24, 4, false, true);
    StageMemoryToVRAM(VRAMSubregion_TexturePalette, characterPalettes->eyePalettes_108_[eyeColor], facePaletteAddress + 0x28, 4, false, true);
    StageMemoryToVRAM(VRAMSubregion_TexturePalette, characterPalettes->eightColorSkinPalettes_88_[skinColor], facePaletteAddress + 0x30, 0x10, false, true);

    short partItemIds[10];
    GetAppearancePartItemIds_ov023_021e5fdc((void*)characterModel->memberIndex_c15_, partItemIds, appearance->itemIds_0_);
    int i = 0;
    int partIndex;
    for (; (partIndex = data_ov023_021fd68a[i]) >= 0; i++) {
        ItemTable_0201099c_10* itemTable = characterModel->pItemTable_c0c_;
        int itemId = partItemIds[partIndex];
        int gender = appearance->gender_14_0_;
        if (itemTable != NULL) {
          Struct_ov023_021e540c_4* partTextureArena = &characterModel->partTextureArenas_794_[partIndex];
          if (partTextureArena != NULL) {
            ItemData_0201099c_9* itemData = FindItemData_020dedd0(itemTable, (short)itemId);
            if (itemData != NULL && itemData->unknown_0_ != NULL) {
                int skinColorCount = func_020de2a4((Struct_020730e0_2*)itemData, 0, gender);
                if (skinColorCount != 0) {
                    skinColorCount *= 2;
                    Model3D* partModel = characterModel->partObjects_0_[partIndex].pModel_;
                    if (partModel != NULL) {
                        Nitro3DTextureSet* textureSet = partModel->GetTEX0();
                        if (textureSet != NULL) {
                            int skinPaletteOffset = 0x30;
                            unsigned short paletteSize = textureSet->block4NumEightBytes << 3;
                            paletteSize = (paletteSize + 0x1f) & ~0x1f;
                            int reservedPaletteSize = 0x20;
                            if (partIndex == 0) reservedPaletteSize = 0x200;
                            skinPaletteOffset -= paletteSize - reservedPaletteSize;
                            Struct_ov023_021e540c* skinPalettes = (Struct_ov023_021e540c*)GetCharacterPalettes_02099cac();
                            if (skinPalettes != NULL) {
                                const void* skinPalette = NULL;
                                unsigned int skinPaletteSize = skinColorCount * 2;
                                switch (skinColorCount) {
                                case 2: skinPalette = skinPalettes->twoColorSkinPalettes_28_[skinColor]; break;
                                case 4: skinPalette = skinPalettes->fourColorSkinPalettes_48_[skinColor]; break;
                                case 8: skinPalette = skinPalettes->eightColorSkinPalettes_88_[skinColor]; break;
                                }
                                if (skinPalette != NULL) {
                                    unsigned int partPaletteAddress = characterModel->partTextureArenas_794_[partIndex].paletteAllocation_68_0_ << 3;
                                    partPaletteAddress += skinPaletteOffset;
                                    StageMemoryToVRAM(VRAMSubregion_TexturePalette, skinPalette, partPaletteAddress, skinPaletteSize, false, true);
                                }
                            }
                        }
                    }
                }
            }
          }
        }
    }
}
