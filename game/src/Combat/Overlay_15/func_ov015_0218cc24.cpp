#include <globaldefs.h>
#include "Filesystem/GPC.h"
#include "Filesystem/BackgroundLoader.h"
#include "World/Object3D.h"
#include "Graphics/TextureArena.h"
#include "Filesystem/FileIO.h"

static inline int inline_02061c04_5(int arg0, int arg1) { return (int)(((long long)arg0 * arg1 + 0x800) >> 12); }

struct Struct_ov015_0218cc24 {
    int unknown_0_[2];
    unsigned int unknown_8_0_ : 4;
    unsigned int subcategory_8_4_ : 5;
};

struct Struct_ov015_0218cc24_2 {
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
    char unknown_44_[0x50 - 0x44];
    unsigned char weaponBoneIndex_50_;
    char unknown_51_[3];
    int isWeaponInBothHands_54_;
    Object3D* inline_ov015_0218cc24(int arg0) { return &pModelObjects_24_[arg0]; }
};

struct Vector3i;
extern "C" void WaitForVBlank_020c9820();
extern "C" void InitGPCReadPair_02079a3c(void*);
struct TextureVRAMArea_0203d028;
struct ItemTable_0201099c_10;
extern "C" void* FindItemData_020dedd0(ItemTable_0201099c_10*, int);
extern "C" int func_ov015_0218c03c(void* arg0, char* arg1, int arg2, int arg3);
extern "C" void LoadViewerPCAnimations_ov015_0218c538(void* model, int motionFileName);
extern "C" void ApplyViewerPartSkinColor_ov015_0218c3a4(void* model, int partIndex);
extern "C" void func_02099e18(void* arg0, int arg1, int arg2, int arg3);
struct Struct_02040774_2;
extern "C" void SetObject3DPosition_020407b4(Struct_02040774_2*, int, int, int);
extern "C" int fix32_Divide(int, int);

extern char gPCModelArchivePath_ov015_021940c0;
extern char gWaistBoneName_ov015_021940db;
extern char gRightLowerArmBoneName_ov015_021940e1;
extern char gLeftLowerArmBoneName_ov015_021940e7;
extern int data_ov015_02193d48[];
extern char data_ov015_021940ed;

// USA: LoadViewerPCModel_ov015_0218cc24
extern "C" ARM int LoadViewerPCModel_ov015_0218cc24(Struct_ov015_0218cc24_2* model) {
    int arenaOffset;
    char* textureArenas;
    bool isAnimationReloadNeeded;
    int allocatorOffset;
    SafeAllocator* modelAllocators;
    short loadedItemId;

    WaitForVBlank_020c9820();
    loadedItemId = model->inline_ov015_0218cc24(7)->unknown_2_;
    if (model->pItemIds_20_[7] != loadedItemId) {
        model->inline_ov015_0218cc24(3)->unknown_2_ = -1;
        model->inline_ov015_0218cc24(4)->unknown_2_ = -1;
    }
    loadedItemId = model->inline_ov015_0218cc24(1)->unknown_2_;
    if (model->pItemIds_20_[1] != loadedItemId) {
        model->inline_ov015_0218cc24(0)->unknown_2_ = -1;
    }
    isAnimationReloadNeeded = false;
    loadedItemId = model->inline_ov015_0218cc24(8)->unknown_2_;
    if (model->pItemIds_20_[8] != loadedItemId ||
        model->pItemIds_20_[1] != (loadedItemId = model->inline_ov015_0218cc24(1)->unknown_2_) ||
        model->pItemIds_20_[6] != (loadedItemId = model->inline_ov015_0218cc24(6)->unknown_2_)) {
        isAnimationReloadNeeded = true;
    }
    BackgroundLoader::AddLockGlobal();
    BackgroundLoader::FreeAllocationsGlobal();

    unsigned int decompressedLength = 0;
    char* outputBuffer = (char*)&g_fileScratchSpace;
    unsigned int outputCapacity = 0x30000;
    GPCReadPair gpcReadPair;
    char filename[0x80];
    InitGPCReadPair_02079a3c(&gpcReadPair);
    if (LoadAndDecompressGPCHeaderAndInnerFileInfo(&gpcReadPair.pGPCFile, &gpcReadPair.machine, &gPCModelArchivePath_ov015_021940c0, outputBuffer, &decompressedLength, outputCapacity, false, 0)) {
        outputBuffer += decompressedLength;
        outputCapacity -= decompressedLength;
        for (int i = 0; i < 10; i++) {
            if (model->reloadState_2c_ != 2 && model->pItemIds_20_[i] == (loadedItemId = model->pModelObjects_24_[i].unknown_2_)) {
                continue;
            }
            Vector3fix position = model->pModelObjects_24_[i].position_;
            textureArenas = (char*)*model->pTextureArenaSlot_4_;
            arenaOffset = i * 0x70;
            modelAllocators = model->pModelAllocators_8_;
            allocatorOffset = i * 0x14;
            ((SafeAllocator*)((char*)modelAllocators + allocatorOffset))->Reset();
            ((TextureArena*)((TextureVRAMArea_0203d028*)(textureArenas + arenaOffset)))->Reset();
            model->pModelObjects_24_[i].Initialize();
            model->pModelObjects_24_[i].position_ = position;
            model->pModelObjects_24_[i].unknown_2_ = model->pItemIds_20_[i];
            if (model->pItemIds_20_[i] < 0) {
                continue;
            }
            Struct_ov015_0218cc24* item = (Struct_ov015_0218cc24*)FindItemData_020dedd0((ItemTable_0201099c_10*)((char*)model->pScene_0_ + 0x4c), (short)model->pItemIds_20_[i]);
            if (item == 0) {
                continue;
            }
            if (func_ov015_0218c03c(model, filename, i, 1) == 0) {
                continue;
            }
            model->pModelObjects_24_[i].Destroy();
            if (!(i != 0 && i != 1)) {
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
                if (i == 8) {
                    void* bodyModel = model->inline_ov015_0218cc24(0)->pModel_;
                    model->isWeaponInBothHands_54_ = 0;
                    if (item->subcategory_8_4_ == 4) {
                        SetObject3DPosition_020407b4((Struct_02040774_2*)&model->pModelObjects_24_[i], 0, 0, 0);
                        if (bodyModel) {
                            model->weaponBoneIndex_50_ = ((Model3D*)bodyModel)->GetBoneIndex(&gWaistBoneName_ov015_021940db);
                        }
                    } else if (item->subcategory_8_4_ == 6) {
                        SetObject3DPosition_020407b4((Struct_02040774_2*)&model->pModelObjects_24_[i], 0, 0, 0);
                        if (bodyModel) {
                            model->weaponBoneIndex_50_ = ((Model3D*)bodyModel)->GetBoneIndex(&gRightLowerArmBoneName_ov015_021940e1);
                        }
                        model->isWeaponInBothHands_54_ = 1;
                    } else {
                        if (item->subcategory_8_4_ == 0xb) {
                            short heightScale = model->heightScale_40_;
                            int x = (int)(((long long)heightScale * 9830LL + 0x800) >> 12);
                            int y = (int)(((long long)heightScale * -1638LL + 0x800) >> 12);
                            SetObject3DPosition_020407b4((Struct_02040774_2*)&model->pModelObjects_24_[i], x, y, 0);
                            if (bodyModel) {
                                model->weaponBoneIndex_50_ = ((Model3D*)bodyModel)->GetBoneIndex(&gLeftLowerArmBoneName_ov015_021940e7);
                            }
                        } else {
                            short heightScale = model->heightScale_40_;
                            int x = (int)(((long long)heightScale * -9830LL + 0x800) >> 12);
                            int y = (int)(((long long)heightScale * -1638LL + 0x800) >> 12);
                            SetObject3DPosition_020407b4((Struct_02040774_2*)&model->pModelObjects_24_[i], x, y, 0);
                            if (bodyModel) {
                                model->weaponBoneIndex_50_ = ((Model3D*)bodyModel)->GetBoneIndex(&gRightLowerArmBoneName_ov015_021940e1);
                            }
                        }
                    }
                }
                if (i == 9) {
                    short heightScale = model->heightScale_40_;
                    SetObject3DPosition_020407b4((Struct_02040774_2*)&model->pModelObjects_24_[i], (int)(((long long)heightScale * 0x2000LL + 0x800) >> 12), 0, 0);
                }
            }
            ((TextureArena*)(textureArenas + arenaOffset))->Restore();
            DecompressFileFromGPCByName(&gpcReadPair.pGPCFile, &gpcReadPair.machine, outputBuffer, &decompressedLength, outputCapacity, filename);
            model->pModelObjects_24_[i].SetModelFromFileCopy((SafeAllocator*)((char*)modelAllocators + allocatorOffset), outputBuffer, decompressedLength, Model3D::TextureStagingMode_Normal);
            outputBuffer += decompressedLength;
            outputCapacity -= decompressedLength;
            ((TextureArena*)(textureArenas + arenaOffset))->Save();
            if (i == 4 && model->inline_ov015_0218cc24(3)->pModel_ != 0) {
                ((Model3D*)model->inline_ov015_0218cc24(3)->pModel_)->ApplyTexturesFromModel((Model3D*)model->pModelObjects_24_[i].pModel_);
            }
            void* partModel = model->pModelObjects_24_[i].pModel_;
            if (partModel == 0) {
                continue;
            }
            if (i == 0) {
                ((Model3D*)partModel)->CreateBoneMatrixAndMaterialArrays((SafeAllocator*)((char*)modelAllocators + allocatorOffset), 7);
                ((Model3D*)partModel)->StoreBoneMatrixAndMaterialArrayPointers();
            } else if (!(i == 1 || i == 6 || i == 5 || i == 4)) {
                ((Model3D*)partModel)->CreateBoneMatrixAndMaterialArrays((SafeAllocator*)((char*)modelAllocators + allocatorOffset), 5);
                ((Model3D*)partModel)->StoreBoneMatrixAndMaterialArrayPointers();
            }
        }
        gpcReadPair.Reset();
    }
    if (isAnimationReloadNeeded) {
        LoadViewerPCAnimations_ov015_0218c538(model, 0);
    }
    void* clothesModel = model->inline_ov015_0218cc24(0)->pModel_;
    if (clothesModel) {
        ((Model3D*)clothesModel)->RemoveTextures();
        if (model->inline_ov015_0218cc24(5)->unknown_2_ >= 0 && model->inline_ov015_0218cc24(5)->pModel_) {
            ((Model3D*)clothesModel)->ApplyTexturesFromModel((Model3D*)model->inline_ov015_0218cc24(5)->pModel_);
        }
        ((Model3D*)clothesModel)->ApplyTexturesFromModel((Model3D*)clothesModel);
    }
    void* trousersModel = model->inline_ov015_0218cc24(1)->pModel_;
    if (trousersModel) {
        ((Model3D*)trousersModel)->RemoveTextures();
        if (model->inline_ov015_0218cc24(6)->unknown_2_ >= 0 && model->inline_ov015_0218cc24(6)->pModel_) {
            ((Model3D*)trousersModel)->ApplyTexturesFromModel((Model3D*)model->inline_ov015_0218cc24(6)->pModel_);
        }
        ((Model3D*)trousersModel)->ApplyTexturesFromModel((Model3D*)trousersModel);
    }
    func_02099e18(model->inline_ov015_0218cc24(2)->pModel_, model->skinColor_3e_, model->hairColor_3c_, model->eyeColor_3d_);
    for (int i = 0; data_ov015_02193d48[i] >= 0; i++) {
        ApplyViewerPartSkinColor_ov015_0218c3a4(model, data_ov015_02193d48[i]);
    }
    BackgroundLoader::RemoveLockGlobal();
    model->reloadState_2c_ = 0;
    model->pName_c_ = &data_ov015_021940ed;
    int isLoaded = 1;
    gpcReadPair.Reset();
    ZeroDestroyGPCPointer(&gpcReadPair.pGPCFile);
    return isLoaded;
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
