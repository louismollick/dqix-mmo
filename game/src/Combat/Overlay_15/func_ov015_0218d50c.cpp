#include <globaldefs.h>
#include "Filesystem/GPC.h"
#include "Filesystem/BackgroundLoader.h"
#include "World/Object3D.h"
#include "Graphics/TextureArena.h"
#include "NitroSDK/Cache.h"
#include "Filesystem/FileIO.h"

static inline int inline_02061c04_5(int arg0, int arg1) { return (int)(((long long)arg0 * arg1 + 0x800) >> 12); }

struct Struct_ov015_0218d50c_2 {
    int unknown_0_[2];
    unsigned int unknown_8_0_ : 4;
    unsigned int subcategory_8_4_ : 5;
};

struct Struct_ov015_0218d50c_3 {
    void* pScene_0_;
    int** pTextureArenaSlot_4_;
    SafeAllocator* pModelAllocators_8_;
    void* pName_c_;
    char unknown_10_[0x20 - 0x10];
    int* pItemIds_20_;
    Object3D* pModelObjects_24_;
    char unknown_28_[4];
    unsigned char reloadState_2c_;
    char unknown_2d_[0x3c - 0x2d];
    unsigned char hairColor_3c_;
    unsigned char eyeColor_3d_;
    unsigned char skinColor_3e_;
    char unknown_3f_;
    short heightScale_40_;
    short widthScale_42_;
    char unknown_44_[0x58 - 0x44];
    int isWeaponInBothHands_58_;
    Object3D* inline_ov015_0218d50c(int arg0) { return &pModelObjects_24_[arg0]; }
};

struct Vector3i;
extern "C" void WaitForVBlank_020c9820();
extern "C" void InitGPCReadPair_02079a3c(void*);
struct TextureVRAMArea_0203d028;
struct ItemTable_0201099c_10;
extern "C" void* FindItemData_020dedd0(ItemTable_0201099c_10*, int);
extern "C" int func_ov015_0218c03c(void* arg0, char* arg1, int arg2, int arg3);
extern "C" void ApplyViewerPartSkinColor_ov015_0218c3a4(void* model, int partIndex);
extern "C" void LoadViewerDollAnimations_ov015_0218c920(void* model, int arg1);
extern "C" void* GetCharacterPalettes_02099cac();
void LockStagedTextureVRAMCopying();
void UnlockStagedTextureVRAMCopying();
extern "C" void MemoryMapTexturePalette();
extern "C" void LoadToTexturePalette(void* dst, const void* src, int size);
extern "C" void MemoryUnmapTexturePalette();
extern "C" int fix32_Divide(int, int);

struct Struct_ov015_0218d50c {
    char unknown_0_[0x148];
    int facePaletteHandle_148_;
};

extern char gCharacterModelArchivePath_ov015_02194094;
extern int data_ov015_02193d64[];
extern char data_ov015_021940f0;

// USA: LoadViewerDollModel_ov015_0218d50c
extern "C" ARM int LoadViewerDollModel_ov015_0218d50c(Struct_ov015_0218d50c_3* model) {
    int arenaOffset;
    char* textureArenas;
    int allocatorOffset;
    SafeAllocator* modelAllocators;
    bool isAnimationReloadNeeded;
    short loadedItemId;

    BackgroundLoader::AddLockGlobal();
    BackgroundLoader::FreeAllocationsGlobal();
    WaitForVBlank_020c9820();
    loadedItemId = model->inline_ov015_0218d50c(7)->unknown_2_;
    if (model->pItemIds_20_[7] != loadedItemId) {
        model->inline_ov015_0218d50c(3)->unknown_2_ = -1;
        model->inline_ov015_0218d50c(4)->unknown_2_ = -1;
    }
    loadedItemId = model->inline_ov015_0218d50c(1)->unknown_2_;
    if (model->pItemIds_20_[1] != loadedItemId) {
        model->inline_ov015_0218d50c(0)->unknown_2_ = -1;
    }
    isAnimationReloadNeeded = false;
    loadedItemId = model->inline_ov015_0218d50c(8)->unknown_2_;
    if (model->pItemIds_20_[8] != loadedItemId ||
        model->pItemIds_20_[1] != (loadedItemId = model->inline_ov015_0218d50c(1)->unknown_2_)) {
        isAnimationReloadNeeded = true;
    }

    unsigned int decompressedLength = 0;
    char* outputBuffer = (char*)&g_fileScratchSpace;
    unsigned int outputCapacity = 0x30000;
    GPCReadPair gpcReadPair;
    char filename[0x80];
    InitGPCReadPair_02079a3c(&gpcReadPair);
    if (LoadAndDecompressGPCHeaderAndInnerFileInfo(&gpcReadPair.pGPCFile, &gpcReadPair.machine, &gCharacterModelArchivePath_ov015_02194094, outputBuffer, &decompressedLength, outputCapacity, false, 0)) {
        outputBuffer += decompressedLength;
        outputCapacity -= decompressedLength;
        for (int i = 0; i < 10; i++) {
            if (model->reloadState_2c_ != 2 && model->pItemIds_20_[i] == (loadedItemId = model->pModelObjects_24_[i].unknown_2_)) {
                continue;
            }
            textureArenas = (char*)*model->pTextureArenaSlot_4_;
            arenaOffset = i * 0x70;
            modelAllocators = model->pModelAllocators_8_;
            allocatorOffset = i * 0x14;
            ((SafeAllocator*)((char*)modelAllocators + allocatorOffset))->Reset();
            ((TextureArena*)((TextureVRAMArea_0203d028*)(textureArenas + arenaOffset)))->Reset();
            Vector3fix position = model->inline_ov015_0218d50c(i)->position_;
            model->pModelObjects_24_[i].Initialize();
            model->pModelObjects_24_[i].position_ = position;
            model->pModelObjects_24_[i].unknown_2_ = model->pItemIds_20_[i];
            if (model->pItemIds_20_[i] < 0) {
                continue;
            }
            Struct_ov015_0218d50c_2* item = (Struct_ov015_0218d50c_2*)FindItemData_020dedd0((ItemTable_0201099c_10*)((char*)model->pScene_0_ + 0x4c), (short)model->pItemIds_20_[i]);
            if (item == 0) {
                continue;
            }
            if (func_ov015_0218c03c(model, filename, i, 0) == 0) {
                model->pModelObjects_24_[i].Initialize();
                model->pModelObjects_24_[i].unknown_2_ = -1;
                continue;
            }
            model->pModelObjects_24_[i].Destroy();
            if (i == 0) {
                int combinedWidthScale = inline_02061c04_5(model->heightScale_40_, model->widthScale_42_);
                short horizontalScale = (int)(0.065f * (float)combinedWidthScale);
                short verticalScale = (int)(0.065f * (float)model->heightScale_40_);
                model->pModelObjects_24_[i].SetScale(horizontalScale, verticalScale, horizontalScale);
                isAnimationReloadNeeded = true;
            } else if (!(i != 2 && i != 3 && i != 7 && i != 8 && i != 9)) {
                int scaleX = fix32_Divide(0x1000, inline_02061c04_5(model->heightScale_40_, model->widthScale_42_));
                int scaleY = fix32_Divide(0x1000, model->heightScale_40_);
                int scaleZ = scaleX;
                if (!(i != 2 && i != 3 && i != 7)) {
                    scaleX = (int)(((long long)scaleX * (int)((float)model->heightScale_40_ - 0.5f * (float)(model->heightScale_40_ - 0x1000)) + 0x800) >> 12);
                    scaleY = (int)(((long long)scaleY * (int)((float)model->heightScale_40_ - 0.5f * (float)(model->heightScale_40_ - 0x1000)) + 0x800) >> 12);
                    scaleZ = (int)(((long long)scaleZ * (int)((float)model->heightScale_40_ - 0.5f * (float)(model->heightScale_40_ - 0x1000)) + 0x800) >> 12);
                }
                model->pModelObjects_24_[i].SetScale(scaleX, scaleY, scaleZ);
            } else if (!(i != 6 && i != 5 && i != 1)) {
                int combinedWidthScale = inline_02061c04_5(model->heightScale_40_, model->widthScale_42_);
                short horizontalScale = (int)(0.065f * (float)combinedWidthScale);
                short verticalScale = (int)(0.065f * (float)model->heightScale_40_);
                model->pModelObjects_24_[i].SetScale(horizontalScale, verticalScale, horizontalScale);
            }
            if (i == 8 || i == 1) {
                isAnimationReloadNeeded = true;
                if (item->subcategory_8_4_ == 6) {
                    model->isWeaponInBothHands_58_ = 1;
                } else {
                    model->isWeaponInBothHands_58_ = 0;
                }
            }
            ((TextureArena*)(textureArenas + arenaOffset))->Restore();
            DecompressFileFromGPCByName(&gpcReadPair.pGPCFile, &gpcReadPair.machine, outputBuffer, &decompressedLength, outputCapacity, filename);
            model->pModelObjects_24_[i].SetModelFromFileCopy((SafeAllocator*)((char*)modelAllocators + allocatorOffset), outputBuffer, decompressedLength, Model3D::TextureStagingMode_Normal);
            outputBuffer += decompressedLength;
            outputCapacity -= decompressedLength;
            ((TextureArena*)(textureArenas + arenaOffset))->Save();
            if (i == 4 && model->inline_ov015_0218d50c(3)->pModel_ != 0) {
                model->inline_ov015_0218d50c(3)->pModel_->ApplyTexturesFromModel(model->pModelObjects_24_[i].pModel_);
            }
        }
        gpcReadPair.Reset();
    }
    char* palettes = (char*)GetCharacterPalettes_02099cac();
    unsigned int facePaletteHandle = ((Struct_ov015_0218d50c*)*model->pTextureArenaSlot_4_)->facePaletteHandle_148_;
    unsigned int paletteAddress = (facePaletteHandle << 16) >> 13;
    if (paletteAddress != 0) {
        CleanInvalidateCacheRange((const void*)(palettes + model->hairColor_3c_ * 4), 4);
        CleanInvalidateCacheRange((const void*)(palettes + 0x108 + model->eyeColor_3d_ * 4), 4);
        CleanInvalidateCacheRange((const void*)(palettes + 0x88 + model->skinColor_3e_ * 16), 0x10);
        WaitForVBlank_020c9820();
        LockStagedTextureVRAMCopying();
        MemoryMapTexturePalette();
        LoadToTexturePalette(palettes + model->hairColor_3c_ * 4, (char*)paletteAddress + 0x24, 4);
        LoadToTexturePalette(palettes + 0x108 + model->eyeColor_3d_ * 4, (char*)paletteAddress + 0x28, 4);
        LoadToTexturePalette(palettes + 0x88 + model->skinColor_3e_ * 16, (char*)paletteAddress + 0x30, 0x10);
        MemoryUnmapTexturePalette();
        UnlockStagedTextureVRAMCopying();
    }
    for (int i = 0; data_ov015_02193d64[i] >= 0; i++) {
        ApplyViewerPartSkinColor_ov015_0218c3a4(model, data_ov015_02193d64[i]);
    }
    if (isAnimationReloadNeeded) {
        LoadViewerDollAnimations_ov015_0218c920(model, 0);
    }
    model->reloadState_2c_ = 0;
    model->pName_c_ = &data_ov015_021940f0;
    BackgroundLoader::RemoveLockGlobal();
    int isLoaded = 1;
    gpcReadPair.Reset();
    ZeroDestroyGPCPointer(&gpcReadPair.pGPCFile);
    return isLoaded;
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
