#include <globaldefs.h>
#include "World/Object3D.h"
#include "Graphics/VRAMStaging.h"
#include "NitroSDK/Cache.h"
#include "NitroSDK/LoadToVRAM.h"

struct ItemTable_0201099c_10;
struct Struct_020730e0_2;

struct Struct_ov005_021556e4
{
    void* pEquipData_0_;
};

struct Struct_ov005_02155d6c
{
    char unknown_0_[0x68];
    unsigned int paletteHandle_68_;
    char unknown_6c_[4];
};

struct Struct_ov015_0218bcb0_2
{
    Struct_ov005_02155d6c* pTextureArenas_0_;
};

struct Struct_ov015_0218c3a4
{
    char unknown_0_[0x4c];
    char itemTable_4c_[0x18];
};

struct Struct_02099d34
{
    unsigned short unknown_0_[10][2];
    unsigned short twoColorSkinPalettes_28_[8][2];
    unsigned short fourColorSkinPalettes_48_[8][4];
    unsigned short eightColorSkinPalettes_88_[8][8];
    unsigned short unknown_108_[8][2];
    unsigned short unknown_128_;
};

struct Struct_ov015_0218c03c_2
{
    Struct_ov015_0218c3a4* pScene_0_;
    Struct_ov015_0218bcb0_2* pTextureArenaSlot_4_;
    char unknown_8_[0x1c - 0x8];
    unsigned char modelType_1c_;
    char unknown_1d_[3];
    int* pItemIds_20_;
    Object3D* pModelObjects_24_;
    char unknown_28_[0x3b - 0x28];
    unsigned char gender_3b_;
    unsigned char unknown_3c_;
    unsigned char unknown_3d_;
    unsigned char skinColor_3e_;
};

extern "C" Struct_ov005_021556e4* FindItemData_020dedd0(ItemTable_0201099c_10* itemTable, int itemId);
extern "C" int func_020de2a4(Struct_020730e0_2* arg0, int arg1, int arg2);
extern "C" Struct_02099d34* GetCharacterPalettes_02099cac();
extern "C" void func_02099d34(void* arg0, int arg1, int arg2, int arg3);

// USA: ApplyViewerPartSkinColor_ov015_0218c3a4
extern "C" ARM void ApplyViewerPartSkinColor_ov015_0218c3a4(Struct_ov015_0218c03c_2* model, int partIndex)
{
    Struct_ov005_021556e4* itemData = FindItemData_020dedd0((ItemTable_0201099c_10*)&model->pScene_0_->itemTable_4c_, (short)model->pItemIds_20_[partIndex]);
    if (itemData == NULL || itemData->pEquipData_0_ == NULL)
        return;
    Struct_ov005_02155d6c* partTextureArena = &model->pTextureArenaSlot_4_->pTextureArenas_0_[partIndex];
    if (model->modelType_1c_ == 1)
    {
        int skinColorCount = func_020de2a4((Struct_020730e0_2*)itemData, 0, model->gender_3b_);
        if (skinColorCount == 0)
            return;
        skinColorCount *= 2;
        Nitro3DTextureSet* textureSet = model->pModelObjects_24_[partIndex].pModel_->GetTEX0();
        if (textureSet == NULL)
            return;
        int skinPaletteOffset = 0x30;
        unsigned short paletteSize = ((unsigned short)(textureSet->block4NumEightBytes << 3) + 0x1f) & ~0x1f;
        int reservedPaletteSize = 0x20;
        if (partIndex == 0)
            reservedPaletteSize = 0x200;
        skinPaletteOffset -= paletteSize - reservedPaletteSize;
        Struct_02099d34* characterPalettes = GetCharacterPalettes_02099cac();
        const void* skinPalette = NULL;
        int skinPaletteSize = skinColorCount * 2;
        switch (skinColorCount)
        {
        case 2:
            skinPalette = characterPalettes->twoColorSkinPalettes_28_[model->skinColor_3e_];
            break;
        case 4:
            skinPalette = characterPalettes->fourColorSkinPalettes_48_[model->skinColor_3e_];
            break;
        case 8:
            skinPalette = characterPalettes->eightColorSkinPalettes_88_[model->skinColor_3e_];
            break;
        }
        unsigned int paletteAddress = (partTextureArena->paletteHandle_68_ & 0xffff) << 3;
        if (paletteAddress != 0 && skinPaletteSize != 0)
        {
            LockStagedTextureVRAMCopying();
            CleanInvalidateCacheRange((const void*)(skinPalette), skinPaletteSize);
            MemoryMapTexturePalette();
            LoadToTexturePalette(skinPalette, paletteAddress + skinPaletteOffset, skinPaletteSize);
            MemoryUnmapTexturePalette();
            CleanCacheRange(skinPalette, skinPaletteSize);
            UnlockStagedTextureVRAMCopying();
        }
        return;
    }
    int skinColorPairCount = func_020de2a4((Struct_020730e0_2*)itemData, 1, model->gender_3b_);
    Model3D* partModel = model->pModelObjects_24_[partIndex].pModel_;
    unsigned char skinColor = model->skinColor_3e_;
    if (partIndex == 4)
        func_02099d34(partModel, skinColorPairCount, skinColor, 0x10);
    else
        func_02099d34(partModel, skinColorPairCount, skinColor, 4);
}
