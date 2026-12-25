#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "Graphics/Model3D.h"
#include "World/Object3D.h"
#include "Graphics/TextureArena.h"

struct TextureVRAMArea_0203d028;
struct Struct_ov009_02188454;
struct ItemTable_0201099c_10;

extern "C" void SetObject3DRotationFromVector_ov023_021e60c4(void* object, struct Struct_ov009_02188454* rotation);
extern "C" void GetAppearancePartItemIds_ov023_021e5fdc(void* memberIndex, short* partItemIds, short* appearance);
extern "C" void __clear(void* arg0, unsigned long arg1);

struct Struct_ov023_021e5020_4
{
    short unknown_0_[10];
    unsigned char gender_14_0_ : 1;
    unsigned char unknown_14_1_ : 3;
    unsigned char unknown_14_4_ : 4;
    unsigned char unknown_15_0_ : 4;
    unsigned char unknown_15_4_ : 4;
    short unknown_16_;
    short widthScale_18_;
    short heightScale_1a_;
};

struct Struct_ov023_021e5020_5
{
    char unknown_0_[0x488];
    Struct_ov023_021e5020_4 appearance_488_;
};

struct Struct_ov023_021e5020
{
    void* unknown_0_;
    int unknown_4_;
    unsigned int unknown_8_0_ : 4;
    unsigned int subcategory_8_4_ : 5;
    unsigned int unknown_9_1_ : 3;
};

extern "C" Struct_ov023_021e5020* FindItemData_020dedd0(struct ItemTable_0201099c_10* itemTable, int itemId);

struct Struct_02000c9c_71
{
    char unknown_0_[0x70];
};

struct Struct_ov023_021e5020_2
{
    int unknown_0_;
    int y_4_;
    int unknown_8_;
};

struct Struct_ov023_021e5020_3
{
    Object3D partObjects_0_[10];
    SafeAllocator partAllocators_6b8_[10];
    SafeAllocator animationAllocator_780_;
    Struct_02000c9c_71 partTextureArenas_794_[10];
    short loadTaskIds_bf4_[12];
    struct ItemTable_0201099c_10* pItemTable_c0c_;
    unsigned char isWeaponOnBothArms_c10_;
    unsigned char isFemaleStandDisabled_c11_;
    unsigned char isLoading_c12_;
    unsigned char isAnimationReloaded_c13_;
    unsigned char unknown_c14_;
    unsigned char memberIndex_c15_;
    char unknown_c16_[2];
    Struct_ov023_021e5020_5* pMemberData_c18_;
    short rotationY_c1c_;
    unsigned char hasStagedPalettes_c1e_;
    char unknown_c1f_;
};

extern "C" void StageCharacterModelPalettes_ov023_021e540c(Struct_ov023_021e5020_3* characterModel);
extern "C" void func_ov023_021e5e68(Struct_ov023_021e5020_3* arg0, int arg1, int arg2);

extern "C" const char gFemaleStandAnimationName_ov023_021fdce0[];
extern "C" const char gStandAnimationName_ov023_021fdce9[];

// USA: UpdateCharacterModelLoad_ov023_021e5020
extern "C" ARM void UpdateCharacterModelLoad_ov023_021e5020(Struct_ov023_021e5020_3* characterModel)
{
    void* fileData;
    unsigned int fileSize;

    if (characterModel->isLoading_c12_)
    {
        BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
        characterModel->isLoading_c12_ = 0;
        for (int i = 0; i < 10; i++)
        {
            if (characterModel->loadTaskIds_bf4_[i] > -1)
            {
                if (backgroundLoader->GetTaskStatus(characterModel->loadTaskIds_bf4_[i]))
                {
                    characterModel->partObjects_0_[i].Destroy();
                    characterModel->partAllocators_6b8_[i].Reset();
                    backgroundLoader->GetLoadedFileByID(characterModel->loadTaskIds_bf4_[i], &fileData, &fileSize);
                    if (fileSize != 0)
                    {
                        ((TextureArena*)((TextureVRAMArea_0203d028*)&characterModel->partTextureArenas_794_[i]))->Reset();
                        ((TextureArena*)((char*)&characterModel->partTextureArenas_794_[i]))->Restore();
                        characterModel->partObjects_0_[i].SetModelFromFileCopy(&characterModel->partAllocators_6b8_[i], fileData, fileSize, Model3D::TextureStagingMode_Normal);
                        ((TextureArena*)((char*)&characterModel->partTextureArenas_794_[i]))->Save();
                        if (i == 4 && characterModel->partObjects_0_[3].pModel_ != NULL)
                            characterModel->partObjects_0_[3].pModel_->ApplyTexturesFromModel(characterModel->partObjects_0_[i].pModel_);
                    }
                    backgroundLoader->RemoveTask(characterModel->loadTaskIds_bf4_[i]);
                    characterModel->loadTaskIds_bf4_[i] = -1;
                }
                else
                {
                    characterModel->isLoading_c12_ = 1;
                }
            }
        }

        short taskId = characterModel->loadTaskIds_bf4_[10];
        if (taskId > -1)
        {
            if (backgroundLoader->GetTaskStatus(taskId))
            {
                backgroundLoader->GetLoadedFileByID(taskId, &fileData, &fileSize);
                if (fileSize != 0)
                {
                    backgroundLoader->GetLoadedFileByID(taskId, &fileData, &fileSize);
                    if (fileSize != 0)
                        characterModel->partObjects_0_[0].LoadType0AnimationFromFileInMemory(0, &characterModel->animationAllocator_780_, fileData, fileSize);
                }
                backgroundLoader->RemoveTask(taskId);
                characterModel->loadTaskIds_bf4_[10] = -1;
            }
            else
            {
                characterModel->isLoading_c12_ = 1;
            }
        }

        taskId = characterModel->loadTaskIds_bf4_[11];
        if (taskId > -1)
        {
            if (backgroundLoader->GetTaskStatus(taskId))
            {
                backgroundLoader->GetLoadedFileByID(taskId, &fileData, &fileSize);
                if (fileSize != 0)
                {
                    backgroundLoader->GetLoadedFileByID(taskId, &fileData, &fileSize);
                    if (fileSize != 0)
                        characterModel->partObjects_0_[0].LoadType0AnimationPackageFromBCFGScript(&characterModel->animationAllocator_780_, fileData, fileSize);
                }
                backgroundLoader->RemoveTask(taskId);
                characterModel->loadTaskIds_bf4_[11] = -1;
            }
            else
            {
                characterModel->isLoading_c12_ = 1;
            }
        }

        if (!characterModel->isLoading_c12_ && !characterModel->hasStagedPalettes_c1e_)
        {
            StageCharacterModelPalettes_ov023_021e540c(characterModel);
            characterModel->hasStagedPalettes_c1e_ = 1;
            characterModel->isLoading_c12_ = 1;
        }

        if (!characterModel->isLoading_c12_)
        {
            Struct_ov023_021e5020_4* appearance = &characterModel->pMemberData_c18_->appearance_488_;
            if (characterModel->isAnimationReloaded_c13_)
            {
                if (appearance->gender_14_0_ == 1 && characterModel->isFemaleStandDisabled_c11_ == 0)
                {
                    if (characterModel->partObjects_0_[0].unknown_2_ >= 0)
                    {
                        characterModel->partObjects_0_[0].StopCurrentAnimation();
                        characterModel->partObjects_0_[0].MaybeSetRegularAnimation(gFemaleStandAnimationName_ov023_021fdce0, 0);
                    }
                }
                else if (characterModel->partObjects_0_[0].unknown_2_ >= 0)
                {
                    characterModel->partObjects_0_[0].StopCurrentAnimation();
                    characterModel->partObjects_0_[0].MaybeSetRegularAnimation(gStandAnimationName_ov023_021fdce9, 0);
                }
                Struct_ov023_021e5020_2 rotation = {0};
                rotation.y_4_ = characterModel->rotationY_c1c_;
                SetObject3DRotationFromVector_ov023_021e60c4(&characterModel->partObjects_0_[0], (Struct_ov009_02188454*)&rotation);
                SetObject3DRotationFromVector_ov023_021e60c4(&characterModel->partObjects_0_[6], (Struct_ov009_02188454*)&rotation);
                SetObject3DRotationFromVector_ov023_021e60c4(&characterModel->partObjects_0_[1], (Struct_ov009_02188454*)&rotation);
                SetObject3DRotationFromVector_ov023_021e60c4(&characterModel->partObjects_0_[5], (Struct_ov009_02188454*)&rotation);
                func_ov023_021e5e68(characterModel, appearance->widthScale_18_, appearance->heightScale_1a_);
            }

            short partItemIds[10];
            GetAppearancePartItemIds_ov023_021e5fdc((void*)characterModel->memberIndex_c15_, partItemIds, (short*)appearance);
            Struct_ov023_021e5020* itemData = FindItemData_020dedd0(characterModel->pItemTable_c0c_, partItemIds[8]);
            if (itemData != NULL && itemData->subcategory_8_4_ == 6)
                characterModel->isWeaponOnBothArms_c10_ = 1;
            else
                characterModel->isWeaponOnBothArms_c10_ = 0;
        }
    }
}
