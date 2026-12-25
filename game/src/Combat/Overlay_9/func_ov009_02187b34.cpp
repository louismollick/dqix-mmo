#if defined(jpn)
#define R(j,u) (j)
#define data_ov009_0218aa28 data_ov009_0218ba04
#define data_ov009_0218aa34 data_ov009_0218ba10
#define data_ov009_0218aa98 data_ov009_0218ba4c
#define data_ov009_0218acd9 data_ov009_0218bc3e
#define data_ov009_0218ad41 data_ov009_0218bc71
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include <std_library_functions.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Resource/Brightness.h"
#include "NitroSDK/ColorEffects.h"
#include "Graphics/TextureArena.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif


#define REG_BLDCNT 0x04000050
#define REG_BLDCNT_SUB 0x04001050
#define REG_MASTER_BRIGHT ((short*)0x0400006c)
#define REG_MASTER_BRIGHT_SUB ((short*)0x0400106c)
#define FX32_FROM_FLOAT(x) ((int)((x) > 0.0f ? 0.5f + 4096.0f * (x) : 4096.0f * (x) - 0.5f))

struct Struct_ov009_02187b34 {
    short equippedItems_0_[10];
    unsigned char unknown_14_[4];
    short widthScale_18_;
    short heightScale_1a_;
};

struct Struct_ov005_0215840c_2 {
    char unknown_0_[0x488];
    Struct_ov009_02187b34 appearance_488_;
};

struct Struct_ov009_02187b34_2 {
    SafeAllocator* pAllocator_0_;
    const char* pFileName_4_;
    unsigned char taskIndex_8_;
};

struct Struct_ov009_0218aa98 {
    Struct_ov009_02187b34_2 entries_0_[4];
};

struct MusicManager_02109bf4_4;
struct Struct_0201099c_3;
struct TextureVRAMArea_0203d028;
struct GlobalFlags_02038598_4;

extern "C" Object3D* GetCharacterModelObject_ov023_021e6194(void* characterModel);
extern "C" GameResources* GetResources_0200fb8c(int* gameState);
extern "C" unsigned int* func_020d6c00();
extern "C" void UpdateFade_ov023_021dac40(void* menu, unsigned int tickCount);
extern "C" int CountDownWaitTime_ov009_0218a930(void* menu, unsigned int tickCount);
extern "C" void EaseCameraEyeTo_0202ee38(char* camera, int destination, int stepDivisor);
extern "C" void EaseCameraTargetTo_0202ee58(char* camera, int destination, int stepDivisor);
extern "C" void StopMusic_0209c678(MusicManager_02109bf4_4* manager, int fadeDuration);
extern "C" int IsAnyCameraMotionActive_0202eeb4(char* camera);
extern "C" void LoadExtraSoundSet_0205ebc0(void* manager, int soundSetToLoad, int soundSet);
extern "C" void PlayExtraSoundEffect_0205ebfc(void* manager, int soundEffectIndex, int handle);
extern "C" void SetGlobalFlags_020466e4(unsigned int* globalFlags, unsigned int mask);
extern "C" void ClearGlobalFlags_020466f4(GlobalFlags_02038598_4* globalFlags, unsigned int mask);
extern "C" void WriteBrightnessRegister_020c39a0(short* reg, int brightness);
extern "C" void UnloadExtraSoundSet_0205ebec(void* manager);
#if defined(jpn)
extern "C" void SetCompanionCreationStep_ov009_021855dc(unsigned char* menu, int step);
#else
extern "C" void SetCompanionCreationStep_ov009_021855dc(unsigned char* menu, int step);
#endif

struct Struct_ov009_0218aa28 {
    int unknown_0_;
    int unknown_4_;
    int unknown_8_;
};

extern const Struct_ov009_0218aa28 data_ov009_0218aa28;
extern const Struct_ov009_0218aa28 data_ov009_0218aa34;
extern const Struct_ov009_0218aa98 data_ov009_0218aa98;
extern char data_ov009_0218acd9[];
extern char data_ov009_0218ad41[];
extern char gMusicManager_02109bf4[];
extern char gSoundEffectManager_02108760[];

struct Struct_ov009_021842a0_2 {
    char unknown_0_[R(0xa0,0xb4)];
    SafeAllocator* unknown_b4_;
    SafeAllocator* pArchiveAllocators_b8_;
    char unknown_bc_[R(0xc0-0xa8,0xe0-0xbc)];
    char stringList_e0_[0x18];
    char unknown_f8_[R(0x7bc-0xd8,0x7f8-0xf8)];
    void* pShownModel_7f8_;
    void* unknown_7fc_;
    int unknown_800_;
    int targetFacing_804_;
    char unknown_808_[0x70];
    Object3D wingsModel_878_;
    char camera_924_[0x2c8];
    char unknown_bec_[0xc58 - 0xbec];
    signed char step_c58_;
    unsigned char unknown_c59_;
    char unknown_c5a_[2];
    int loadTaskIds_c5c_[3];
    char textureArena_c68_[0x70];
    Object3D effectModel_cd8_;
    unsigned char unknown_d84_;
    unsigned char unknown_d85_;
    char unknown_d86_[2];
    Struct_ov005_0215840c_2* pMemberData_d88_;
    char unknown_d8c_[0xd96 - 0xd8c];
    short unknown_d96_;
    short fadeTicks_d98_;
    char unknown_d9a_[2];
    unsigned int flags_d9c_;
    signed char unknown_da0_[2];
    unsigned char unknown_da2_;
    unsigned char gender_da3_;
};

// USA: UpdateHeroCreationReveal_ov009_02187b34
extern "C" ARM void UpdateHeroCreationReveal_ov009_02187b34(Struct_ov009_021842a0_2* menu)
{
    GameState* gameState = GameState::GetInstance();
    GameResources* resources = GetResources_0200fb8c((int*)gameState);
    Object3D* shownObject = GetCharacterModelObject_ov023_021e6194(menu->pShownModel_7f8_);
    unsigned int* globalFlags = func_020d6c00();
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    if (loader == NULL)
        return;
    unsigned int tickCount = gameState->GetTickCount();
    if (tickCount == 0)
        tickCount = 1;
    UpdateFade_ov023_021dac40(menu, tickCount);
    if (CountDownWaitTime_ov009_0218a930(menu, tickCount) > 0)
        return;

    switch (menu->unknown_c59_)
    {
    case 0:
    {
        menu->flags_d9c_ &= ~1;
        menu->targetFacing_804_ = 0x7a;
        menu->flags_d9c_ |= 8;
        Struct_ov009_0218aa28 eyeDestination = data_ov009_0218aa28;
        Struct_ov009_0218aa28 targetDestination = data_ov009_0218aa34;
        EaseCameraEyeTo_0202ee38(menu->camera_924_, (int)&eyeDestination, 0x1e000);
        EaseCameraTargetTo_0202ee58(menu->camera_924_, (int)&targetDestination, 0x1e000);
        menu->fadeTicks_d98_ = 90;
        menu->flags_d9c_ |= 0x10000;
        StopMusic_0209c678((MusicManager_02109bf4_4*)gMusicManager_02109bf4, 120);
        menu->unknown_c59_ = 1;
        int* taskId = menu->loadTaskIds_c5c_;
        for (unsigned char i = 0; i < 3; i++)
            *taskId++ = -1;
        SafeAllocator* allocator = menu->pArchiveAllocators_b8_;
        for (unsigned char i = 0; i < 2; i++, allocator++)
            allocator->Reset();
        break;
    }
    case 1:
        if (menu->flags_d9c_ & 8)
            break;
        if (IsAnyCameraMotionActive_0202eeb4(menu->camera_924_) != 0)
            break;
        menu->flags_d9c_ |= 0x800000;
        if (GetCharacterModelObject_ov023_021e6194(menu->pShownModel_7f8_)->normalizedAnimationTime_ >= 0xccc)
        {
            LoadExtraSoundSet_0205ebc0(gSoundEffectManager_02108760, 0x6f, 0x6f);
            menu->unknown_c59_ = 2;
        }
        break;
    case 2:
    {
        short wingsFileStringId = menu->gender_da3_ * 100 + 2001;
        short shownFileStringId = menu->gender_da3_ * 100 + 2002;
        Struct_ov009_0218aa98 loadList = data_ov009_0218aa98;
        loadList.entries_0_[0].pAllocator_0_ = menu->pArchiveAllocators_b8_;
        loadList.entries_0_[0].pFileName_4_ = ((StringList*)((Struct_0201099c_3*)menu->stringList_e0_))->GetString(shownFileStringId);
        loadList.entries_0_[1].pAllocator_0_ = &menu->pArchiveAllocators_b8_[1];
        loadList.entries_0_[1].pFileName_4_ = ((StringList*)((Struct_0201099c_3*)menu->stringList_e0_))->GetString(wingsFileStringId);
        loadList.entries_0_[2].pAllocator_0_ = menu->unknown_b4_;
        loadList.entries_0_[2].pFileName_4_ = ((StringList*)((Struct_0201099c_3*)menu->stringList_e0_))->GetString(0x898);
        Struct_ov009_02187b34_2* entry = loadList.entries_0_;
        const char* gp2 = data_ov009_0218acd9;
        for (; entry->pAllocator_0_ != NULL; entry++)
        {
            int taskId;
            if (entry->taskIndex_8_ == 2)
                taskId = loader->QueueLoadFile(entry->pFileName_4_, entry->pAllocator_0_);
            else
                taskId = loader->QueueLoadFileInGP2(gp2, entry->pFileName_4_, entry->pAllocator_0_);
            menu->loadTaskIds_c5c_[entry->taskIndex_8_] = taskId;
        }
        menu->unknown_c59_ = 3;
        break;
    }
    case 3:
    {
        int isLoadDone = 1;
        int* taskId = menu->loadTaskIds_c5c_;
        for (unsigned char i = 0; i < 3; i++, taskId++)
        {
            if (*taskId != -1 && loader->GetTaskStatus(*taskId) == 0)
                isLoadDone = 0;
        }
        if (isLoadDone)
            menu->unknown_c59_ = 4;
        break;
    }
    case 4:
    {
        int* taskId = menu->loadTaskIds_c5c_;
        for (unsigned char i = 0; i < 3; i++, taskId++)
        {
            if (*taskId == -1)
                continue;
            if (loader->GetTaskStatus(*taskId) == 1)
            {
                unsigned int fileSize = 0;
                void* fileData = NULL;
                loader->GetLoadedFileByID(*taskId, &fileData, &fileSize);
                ObjectArchiveLoadInfo loadInfo;
                loadInfo.unk_0 = 0;
                loadInfo.allocator = NULL;
                loadInfo.unk_14 = 0;
                loadInfo.unk_18 = 0;
                loadInfo.unk_10 = 0;
                loadInfo.packageID = 0;
                loadInfo.fileData = fileData;
                loadInfo.unk_8 = fileSize;
                switch (i)
                {
                case 0:
                    loadInfo.allocator = menu->pArchiveAllocators_b8_;
                    loadInfo.packageID = 1;
                    shownObject->LoadFromCHRArchive(&loadInfo);
                    break;
                case 1:
                    loadInfo.allocator = &menu->pArchiveAllocators_b8_[1];
                    menu->wingsModel_878_.LoadFromCHRArchive(&loadInfo);
                    break;
                case 2:
                    loadInfo.allocator = menu->unknown_b4_;
                    ((TextureArena*)((TextureVRAMArea_0203d028*)menu->textureArena_c68_))->Reset();
                    ((TextureArena*)(menu->textureArena_c68_))->Restore();
                    menu->effectModel_cd8_.LoadFromCHRArchive(&loadInfo);
                    ((TextureArena*)(menu->textureArena_c68_))->Save();
                    break;
                }
            }
            loader->RemoveTask(*taskId);
            *taskId = -1;
        }
        menu->unknown_c59_ = 5;
        shownObject->StopCurrentAnimation();
        shownObject->MaybeSetRegularAnimation(((StringList*)((Struct_0201099c_3*)menu->stringList_e0_))->GetString(2500), 0);
        Vector3fix rotation;
        memset(&rotation, 0, sizeof(rotation));
        rotation = shownObject->rotation_;
        Struct_ov009_02187b34* appearance = &menu->pMemberData_d88_->appearance_488_;
        int x;
        int y;
        short widthScale = appearance->widthScale_18_;
        x = FX32_FROM_FLOAT(widthScale / 4096.0f);
        y = FX32_FROM_FLOAT(appearance->heightScale_1a_ / 4096.0f);
        int z = FX32_FROM_FLOAT(widthScale / 4096.0f);
#if defined(jpn)
        menu->wingsModel_878_.SetScale(x, y, z);
        menu->wingsModel_878_.rotation_ = rotation;
        menu->wingsModel_878_.StopCurrentAnimation();
        menu->wingsModel_878_.MaybeSetRegularAnimation(((StringList*)((Struct_0201099c_3*)menu->stringList_e0_))->GetString(2500), 0);
        Vector3fix position;
        position = ((Object3D*)((char*)shownObject + 0x408))->position_;
        menu->effectModel_cd8_.rotation_ = rotation;
        menu->effectModel_cd8_.position_ = position;
        menu->effectModel_cd8_.StopCurrentAnimation();
        menu->effectModel_cd8_.MaybeSetRegularAnimation(data_ov009_0218ad41, 0);
#else
        Object3D* wingsModel = &menu->wingsModel_878_;
        wingsModel->SetScale(x, y, z);
        wingsModel->rotation_ = rotation;
        wingsModel->StopCurrentAnimation();
        wingsModel->MaybeSetRegularAnimation(((StringList*)((Struct_0201099c_3*)menu->stringList_e0_))->GetString(2500), 0);
        Vector3fix position;
        position = ((Object3D*)((char*)shownObject + 0x408))->position_;
        Object3D* effectModel = &menu->effectModel_cd8_;
        effectModel->rotation_ = rotation;
        effectModel->position_ = position;
        effectModel->StopCurrentAnimation();
        effectModel->MaybeSetRegularAnimation(data_ov009_0218ad41, 0);
#endif
        menu->flags_d9c_ |= 0x200;
        menu->unknown_d96_ = 30;
        menu->unknown_c59_ = 6;
        break;
    }
    case 6:
        PlayExtraSoundEffect_0205ebfc(gSoundEffectManager_02108760, 0, 0);
        menu->unknown_d96_ = 150;
        menu->unknown_c59_ = 7;
        break;
    case 7:
        SetGlobalFlags_020466e4(globalFlags, 0x100);
        SetBrightness(resources, 16, 40);
        PlayExtraSoundEffect_0205ebfc(gSoundEffectManager_02108760, 1, 0);
        menu->unknown_c59_ = 8;
        break;
    case 8:
        if (IsBrightnessTransitionActive(resources))
            break;
        ColorEffect_ConfigureBrightnessAdjust(REG_BLDCNT, 0x1f, -16);
        ColorEffect_ConfigureBrightnessAdjust(REG_BLDCNT_SUB, 0x1f, -16);
        menu->unknown_d96_ = 120;
        menu->unknown_c59_ = 9;
        break;
    case 9:
        if (menu->unknown_d96_ > 0)
        {
            unsigned int tickCount = gameState->GetTickCount();
            if (tickCount == 0)
                tickCount = 1;
            menu->unknown_d96_ -= tickCount;
            break;
        }
        SetBrightness(resources, -16, 120);
        menu->unknown_c59_ = 10;
        break;
    case 10:
        if (IsBrightnessTransitionActive(resources))
            break;
        WriteBrightnessRegister_020c39a0(REG_MASTER_BRIGHT, -16);
        WriteBrightnessRegister_020c39a0(REG_MASTER_BRIGHT_SUB, -16);
        ClearGlobalFlags_020466f4((GlobalFlags_02038598_4*)globalFlags, 0x100);
        ColorEffect_ConfigureBrightnessAdjust(REG_BLDCNT, 0x1f, 0);
        ColorEffect_ConfigureBrightnessAdjust(REG_BLDCNT_SUB, 0x1f, 0);
        UnloadExtraSoundSet_0205ebec(gSoundEffectManager_02108760);
        menu->unknown_c59_ = 11;
        break;
    case 11:
        menu->unknown_c59_ = 0xff;
        SetCompanionCreationStep_ov009_021855dc((unsigned char*)menu, 11);
        break;
    }
}
