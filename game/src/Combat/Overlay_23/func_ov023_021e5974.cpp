#include <globaldefs.h>
#include <std_library_functions.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "Graphics/Model3D.h"
#include "World/Object3D.h"

struct ItemTable_0201099c_10;

struct Struct_ov023_021e5974_2
{
    int unknown_0_;
    unsigned int unknown_4_0_ : 12;
    unsigned int animationNumber_5_4_ : 8;
    unsigned int unknown_6_4_ : 12;
};

struct ItemData_02015ef4_4
{
    Struct_ov023_021e5974_2* unknown_0_;
    int unknown_4_;
    int unknown_8_;
    int unknown_c_;
    unsigned int unknown_10_0_ : 20;
    unsigned int unknown_12_4_ : 8;
    unsigned int unknown_13_4_ : 4;
    short unknown_14_;
    short unknown_16_;
    short itemId_18_;
};

struct Struct_ov023_021e5974_3
{
    short itemIds_0_[10];
    unsigned char gender_14_0_ : 1;
    unsigned char unknown_14_1_ : 3;
    unsigned char unknown_14_4_ : 4;
    unsigned char hairColor_15_0_ : 4;
    unsigned char unknown_15_4_ : 4;
    short unknown_16_;
    short unknown_18_;
    short unknown_1a_;
};

struct Struct_ov023_021e5974_4
{
    char unknown_0_[0x488];
    Struct_ov023_021e5974_3 appearance_488_;
    char unknown_4a4_[0x568 - 0x4a4];
    short objectIndex_568_;
    unsigned char color_56a_;
};

struct Struct_02000c9c_72
{
    char unknown_0_[0x70];
};

struct Struct_ov023_021e5974
{
    Object3D partObjects_0_[10];
    SafeAllocator partAllocators_6b8_[10];
    SafeAllocator animationAllocator_780_;
    Struct_02000c9c_72 unknown_794_[10];
    short loadTaskIds_bf4_[12];
    struct ItemTable_0201099c_10* pItemTable_c0c_;
    unsigned char unknown_c10_;
    unsigned char unknown_c11_;
    unsigned char isLoading_c12_;
    unsigned char isAnimationReloaded_c13_;
    unsigned char unknown_c14_;
    unsigned char memberIndex_c15_;
    char unknown_c16_[2];
    Struct_ov023_021e5974_4* pMemberData_c18_;
    short rotationY_c1c_;
    unsigned char hasStagedPalettes_c1e_;
    char unknown_c1f_;
};

struct Struct_ov023_021fd678
{
    char extension_0_[8];
};

extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" void GetAppearancePartItemIds_ov023_021e5fdc(void* memberIndex, short* partItemIds, short* appearance);
extern "C" ItemData_02015ef4_4* FindItemData_020dedd0(struct ItemTable_0201099c_10* itemTable, int itemId);
extern "C" unsigned short GetItemGraphicNumber_020de234(ItemData_02015ef4_4* item, int gender);
extern "C" void RemoveCharacterModelLoadTasks_ov023_021e61a0(Struct_ov023_021e5974* characterModel);

extern const int data_ov023_021fd698[5];
extern const Struct_ov023_021fd678 gCharacterModelExtension_ov023_021fd678;
extern const char gCharacterTextureExtension_ov023_021fdd16[];
extern const char gHairModelVariantLetterTable_ov023_021fd680[10];
extern const char gItemModelFileNameFormat_ov023_021fdd1c[];
extern const char gCharacterModelArchivePath_ov023_021fdd2a[];
extern const char gModelAnimationFileNameFormat_ov023_021fdd45[];
extern const char gModelAnimationConfigFileNameFormat_ov023_021fdd58[];

// USA: StartCharacterModelLoad_ov023_021e5974
extern "C" ARM void StartCharacterModelLoad_ov023_021e5974(Struct_ov023_021e5974* characterModel, Struct_ov023_021e5974_4* memberData,
                                        int memberIndex, int arg3, int isReloadForced)
{
    char modelFileName[0x80];
    char animationFileName[0x80];
    short partItemIds[10];
    short comparedItemId;

    if (memberData == NULL)
        return;

    characterModel->pMemberData_c18_ = memberData;
    RemoveCharacterModelLoadTasks_ov023_021e61a0(characterModel);
    GameState* gameState = GameState::GetInstance();
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    Struct_ov023_021e5974_3* appearance = &memberData->appearance_488_;
    if (memberIndex < 0)
        memberIndex = memberData->objectIndex_568_;
    if (memberIndex < 0)
        memberIndex = GetProtagonistObjectIndex_020100a8(gameState);
    characterModel->memberIndex_c15_ = memberIndex;
    GetAppearancePartItemIds_ov023_021e5fdc((void*)memberIndex, partItemIds, appearance->itemIds_0_);
    characterModel->partObjects_0_[3].unknown_2_ = -1;
    characterModel->partObjects_0_[4].unknown_2_ = -1;
    FindItemData_020dedd0(characterModel->pItemTable_c0c_, partItemIds[7]);
    ItemData_02015ef4_4* partItemData[10] = {0};
    partItemData[0] = FindItemData_020dedd0(characterModel->pItemTable_c0c_, partItemIds[0]);
    partItemData[7] = FindItemData_020dedd0(characterModel->pItemTable_c0c_, partItemIds[7]);
    characterModel->rotationY_c1c_ = characterModel->partObjects_0_[0].rotation_.y;

    characterModel->isAnimationReloaded_c13_ = 0;
    for (int i = 0; i < 5; i++)
    {
        int comparedPart = data_ov023_021fd698[i];
        if (partItemIds[comparedPart] != (comparedItemId = characterModel->partObjects_0_[comparedPart].unknown_2_) || isReloadForced != 0)
        {
            characterModel->isAnimationReloaded_c13_ = 1;
            characterModel->partObjects_0_[0].unknown_2_ = -1;
            characterModel->partObjects_0_[6].unknown_2_ = -1;
            characterModel->partObjects_0_[5].unknown_2_ = -1;
            characterModel->partObjects_0_[1].unknown_2_ = -1;
            break;
        }
    }

    for (int i = 0; i < 10; i++)
    {
        if (partItemIds[i] < 0)
        {
            characterModel->partObjects_0_[i].Destroy();
            characterModel->partObjects_0_[i].unknown_2_ = -1;
            if (i == 0)
                partItemIds[5] = -1;
            continue;
        }
        ItemData_02015ef4_4* itemData = FindItemData_020dedd0(characterModel->pItemTable_c0c_, partItemIds[i]);
        if (itemData == NULL)
        {
            characterModel->partObjects_0_[i].Initialize();
            characterModel->partObjects_0_[i].unknown_2_ = partItemIds[i];
            continue;
        }
        characterModel->partObjects_0_[i].Destroy();
        characterModel->partAllocators_6b8_[i].Reset();
        bool hasModelFile;
        if (memberData == NULL)
        {
            hasModelFile = false;
        }
        else
        {
            int graphicNumber;
            ItemData_02015ef4_4* bodyItemData = partItemData[0];
            ItemData_02015ef4_4* helmetItemData = partItemData[7];
            int gender = memberData->appearance_488_.gender_14_0_;
            graphicNumber = GetItemGraphicNumber_020de234(itemData, gender);
            Struct_ov023_021fd678 fileExtension = gCharacterModelExtension_ov023_021fd678;
            char variantSuffix[2] = {0};

            if (i == 4)
            {
                strcpy(fileExtension.extension_0_, gCharacterTextureExtension_ov023_021fdd16);
                variantSuffix[0] = 'a';
                variantSuffix[1] = 0;
                graphicNumber += appearance->hairColor_15_0_;
            }
            if (i == 3)
            {
                variantSuffix[0] = 'a';
                variantSuffix[1] = 0;
                if (helmetItemData != NULL && helmetItemData->itemId_18_ > -1)
                {
                    unsigned int helmetGraphicGroup = (unsigned int)GetItemGraphicNumber_020de234(helmetItemData, gender) / 100;
                    if (helmetGraphicGroup < 10)
                    {
                        char hairVariantLetter = gHairModelVariantLetterTable_ov023_021fd680[helmetGraphicGroup];
                        if (hairVariantLetter == 0)
                        {
                            hasModelFile = false;
                            goto queue;
                        }
                        variantSuffix[0] = hairVariantLetter;
                        if (helmetGraphicGroup == 3 && gender == 0 && appearance->itemIds_0_[3] == 0x2329)
                            variantSuffix[0] = 'f';
                    }
                    else
                    {
                        hasModelFile = false;
                        goto queue;
                    }
                }
            }
            if (i == 5)
            {
                comparedItemId = appearance->itemIds_0_[4];
                if (comparedItemId == 0x1f4a || comparedItemId < 0)
                    graphicNumber = GetItemGraphicNumber_020de234(bodyItemData, gender);
            }
            if (itemData->itemId_18_ == 1000)
                graphicNumber += memberData->color_56a_;
            sprintf(modelFileName, gItemModelFileNameFormat_ov023_021fdd1c, (char)itemData->unknown_12_4_, graphicNumber, variantSuffix, fileExtension.extension_0_);
            hasModelFile = true;
        }
    queue:
        if (hasModelFile)
        {
            characterModel->loadTaskIds_bf4_[i] = backgroundLoader->QueueLoadFileInGP2(gCharacterModelArchivePath_ov023_021fdd2a, modelFileName, NULL);
            characterModel->partObjects_0_[i].unknown_2_ = partItemIds[i];
        }
    }

    characterModel->isAnimationReloaded_c13_ = 1;
    if (characterModel->isAnimationReloaded_c13_)
    {
        ItemData_02015ef4_4* animatedBodyItemData = FindItemData_020dedd0(characterModel->pItemTable_c0c_, partItemIds[0]);
        ItemData_02015ef4_4* weaponItemData = FindItemData_020dedd0(characterModel->pItemTable_c0c_, partItemIds[8]);
        unsigned char weaponAnimationNumber = 0;
        if (weaponItemData != NULL)
            weaponAnimationNumber = weaponItemData->unknown_0_->animationNumber_5_4_;
        if (animatedBodyItemData != NULL)
        {
            int genderLetter = 'm';
            if (appearance->gender_14_0_ == 1)
                genderLetter = 'w';
            sprintf(animationFileName, gModelAnimationFileNameFormat_ov023_021fdd45, animatedBodyItemData->unknown_0_->animationNumber_5_4_, weaponAnimationNumber, genderLetter);
            characterModel->loadTaskIds_bf4_[10] = backgroundLoader->QueueLoadFileInGP2(gCharacterModelArchivePath_ov023_021fdd2a, animationFileName, NULL);
            sprintf(animationFileName, gModelAnimationConfigFileNameFormat_ov023_021fdd58, animatedBodyItemData->unknown_0_->animationNumber_5_4_, weaponAnimationNumber, genderLetter);
            characterModel->loadTaskIds_bf4_[11] = backgroundLoader->QueueLoadFileInGP2(gCharacterModelArchivePath_ov023_021fdd2a, animationFileName, NULL);
            if (characterModel->partObjects_0_[0].pModel_ != NULL)
                characterModel->partObjects_0_[0].pModel_->RemoveAnimations();
            characterModel->partObjects_0_[0].RemoveAllAnimationPackages();
            characterModel->animationAllocator_780_.Reset();
        }
    }
    characterModel->isLoading_c12_ = 1;
    characterModel->hasStagedPalettes_c1e_ = 0;
}
