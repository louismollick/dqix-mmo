#include <globaldefs.h>
#include "GameState/Field3b0.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "Resource/GameResources.h"
#include "NitroSDK/Cache.h"
#include "NitroSDK/Graphics.h"
#include "NitroSDK/LoadToVRAM.h"
#include "NitroSDK/OverlayId.h"
#include "NitroSDK/VRAM.h"
#include "Resource/Brightness.h"
#include "Graphics/TextureArena.h"
#include "NitroSDK/VRAMAllocation.h"

#if defined(jpn)
#define func_020c54a4 func_020c6f70
#endif

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define func_0203be4c func_0203b8a4
#endif

#if defined(jpn)
#define func_0203bd08 func_0203b760
#endif

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

#if defined(jpn)
enum { Enum_ov003_0217e6b0_108 = 0x8c };
enum { Enum_ov003_0217e6b0_238492 = 0x37edc };
enum { Enum_ov003_0217e6b0_3512 = 0xd90 };
enum { Enum_ov003_0217e6b0_2404 = 0x8cc };
enum { Enum_ov003_0217e6b0_3464 = 0xd4c };
enum { Enum_ov003_0217e6b0_1288 = 0x608 };
enum { Enum_ov003_0217e6b0_3484 = 0xd60 };
enum { Enum_ov003_0217e6b0_1060 = 0x444 };
#else
enum { Enum_ov003_0217e6b0_108 = 0x6c };
enum { Enum_ov003_0217e6b0_238492 = 0x3a39c };
enum { Enum_ov003_0217e6b0_3512 = 0xdb8 };
enum { Enum_ov003_0217e6b0_2404 = 0x964 };
enum { Enum_ov003_0217e6b0_3464 = 0xd88 };
enum { Enum_ov003_0217e6b0_1288 = 0x508 };
enum { Enum_ov003_0217e6b0_3484 = 0xd9c };
enum { Enum_ov003_0217e6b0_1060 = 0x424 };
#endif

struct Struct_02018300_3;
struct Queue_02038598_5;
struct TextureVRAMArea_0203d028;
struct ZoneFeatures_0201e830;
struct BGControlSave_02074b64;
struct BGControlSave_02074bd0;
struct BGControlSave_02074bf4;
struct EffectManager_02058564_2;

struct Struct_ov003_0217e6b0 {
    unsigned int unknown_0_0_ : 24;
    unsigned int characterBase64K_3_0_ : 3;
    unsigned int screenBase64K_3_3_ : 3;
    unsigned int unknown_3_6_ : 2;
};

struct Struct_ov003_0217e6b0_2 {
    char unknown_0_;
    unsigned char isFinished_1_;
    char unknown_2_[6];
    SafeAllocator allocator_8_;
    void* pCompanionCreationMenu_1c_;
    int state_20_;
    char bgControlSave_24_[0x10];
    unsigned char isMainSaved_34_;
    unsigned char isSubSaved_35_;
    char unknown_36_[2];
    int savedMainScreenLayers_38_;
    int savedSubScreenLayers_3c_;
    int savedMainBGVRAMBanks_40_;
    int savedSubBGVRAMBanks_44_;
    int savedMainObjVRAMBanks_48_;
    int savedSubObjVRAMBanks_4c_;
    int savedTextureImageVRAMBanks_50_;
    int savedTexturePaletteVRAMBanks_54_;
    int savedScreenBase64K_58_;
    int savedCharacterBase64K_5c_;
    int savedObjMappingBits_60_;
    int savedSubObjMappingBits_64_;
    int savedTextureImageAllocation_68_[10];
    int savedTexturePaletteAllocation_90_[2];
    unsigned int savedTextureImageVRAMSize_98_;
    unsigned int savedTexturePaletteVRAMSize_9c_;
    unsigned short savedClearColor_a0_;
    char unknown_a2_[2];
    int unknown_a4_;
    int unknown_a8_;
    int unknown_ac_;
    void* pSavedCamera_b0_;
    unsigned char vocation_b4_;
};

extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3* object, int standStill);
extern "C" int IsQueueEmpty_02046b08(void** queue);
void SetBrightness(GameResources* resources, int brightness, int duration);
void SetMainBrightness(GameResources* resources, int brightness, int duration);
int IsBrightnessTransitionActive(GameResources* resources);
extern "C" void SaveMainBGControl_02074af4(void* save);
extern "C" void SaveSubBGControl_02074b64(BGControlSave_02074b64* save);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" unsigned short GetZoneClearColor_0201e830(ZoneFeatures_0201e830* zoneFeatures);
extern "C" void UnloadZone_ov017_0219bf74(void);
extern "C" void LoadOverlay_020a1940(unsigned int overlayId);
extern "C" void PushSubOverlay_020a1ef0(int subOverlayEntry);
extern "C" void func_ov009_0218454c(void* arg0, int arg1, int arg2);
extern "C" void func_ov008_021842a0(void* arg0, SafeAllocator* arg1);
extern "C" void InitPartyMemberData_02082828(void* memberData);
extern "C" void SetCamera_020100c4(GameState* gameState, int camera);
extern "C" void SetMainScreenOnTop_ov003_0217eea8(int isOnTop);
void LockStagedTextureVRAMCopying(void);
void UnlockStagedTextureVRAMCopying(void);
void UpdateVRAMStagingVRAMBanks(void);
extern "C" void SetMainDisplayAndBGMode_020c391c(int displayMode, int bgMode, int isBG03D);
extern "C" void SetSubBGMode_020c3984(unsigned int bgMode);
extern "C" void Set3DClearColorAndDepth_020c5588(int color, int alpha, int depth, int polygonId, int isFogEnabled);
extern "C" void func_020c54a4(int arg0, unsigned int arg1, unsigned int arg2, unsigned short arg3);
extern "C" void* func_0203bd08(void);
extern "C" void ResetOAMManager_0203bd24(char* oamManager);
extern "C" int* GetSpriteTextManager_0203bd14(void);
extern "C" int func_0203be4c(void* arg0);
extern "C" void LoadSpriteTextPalettes_0203c35c(int* spriteTextManager);
extern "C" int func_ov009_02184a18(void* arg0);
extern "C" void RestoreMainBGControl_02074bd0(BGControlSave_02074bd0* save);
extern "C" void RestoreSubBGControl_02074bf4(BGControlSave_02074bf4* save);
extern "C" void func_02053c6c(unsigned char* arg0);
extern "C" void StageAllPartyMemberTextures_ov017_0218f79c(void* gameResources);
extern "C" void StageMonsterModelTemplateTextures_ov017_021a2840(GameResources* arg0);
extern "C" void* GetEffectManager_02057924(void);
extern "C" void RestageEffectResourceTextures_02058564(EffectManager_02058564_2* effectManager);
extern "C" void LoadFieldIcons_ov017_0219b624(GameResources* gameResources);
extern "C" void LoadCommonFieldResources_ov017_0219ba0c(GameResources* gameResources, int isIconsOnly);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void InitMessageGlyphs_020432c4(void* window);
extern "C" void QueuePattyMenuAfterCreation_ov017_021b66b8(char* gameResources);
extern "C" void QueuePattyMenuAfterCancel_ov017_021b66f0(unsigned char* gameResources);
extern "C" void CloseCompanionCreation_ov003_0217e67c(void* task);
extern "C" void QueueZoneReload_ov017_0219bd1c(int isPrepended, int loadFlags, int isInsertedAfterHead, int isQuestersRestLevelApplied);
extern "C" void QueueAllPartyMemberModelLoads_ov017_0218f758(void* gameResources);
extern "C" int IsTypeInQueue_02046b60(Queue_02038598_5* queue, int type);
extern "C" void EnablePlayerControl_020397c0(void* object);

enum Enum_ov003_0217e6b0 {
    Enum_ov003_0217e6b0_0 = 0
};

static inline void inline_ov003_0217e6b0_2(Enum_ov003_0217e6b0 arg0) {
    DISPCNT = (unsigned int)((DISPCNT & ~0x300010) | arg0);
}

static inline void inline_ov003_0217e6b0_3(Enum_ov003_0217e6b0 arg0) {
    DISPCNTSUB = (unsigned int)((DISPCNTSUB & ~0x300010) | arg0);
}

static inline Struct_ov003_0217e6b0 inline_ov003_0217e6b0(void) {
    return *(volatile Struct_ov003_0217e6b0*)&DISPCNT;
}

// USA: UpdateCompanionCreationTask_ov003_0217e6b0
extern "C" ARM void UpdateCompanionCreationTask_ov003_0217e6b0(Struct_ov003_0217e6b0_2* task) {
    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetGameResources();
    GameObject* object = gameState->GetUnknownGameObject();
    DisablePlayerControl_020397cc((Struct_02018300_3*)object, 1);

    if (task->state_20_ == 0) {
        if (!IsQueueEmpty_02046b08((void**)gameResources->unknown_ptr_array_36fc[1])) {
            return;
        }
        SetFlags00(gameResources, 0x10);
        SetFlags04(gameResources, 0xc0);
        SetBrightness(gameResources, -0x10, 0xf);
        task->state_20_++;
    } else if (task->state_20_ == 1) {
        if (IsBrightnessTransitionActive(gameResources)) {
            return;
        }
        task->isMainSaved_34_ = 0;
        task->isSubSaved_35_ = 0;
        SaveMainBGControl_02074af4(task->bgControlSave_24_);
        task->savedMainScreenLayers_38_ = (DISPCNT & 0x1f00) >> 8;
        SaveSubBGControl_02074b64((BGControlSave_02074b64*)task->bgControlSave_24_);
        task->savedSubScreenLayers_3c_ = (DISPCNTSUB & 0x1f00) >> 8;
        task->savedMainBGVRAMBanks_40_ = GetMainBGVRAMBanks();
        task->savedSubBGVRAMBanks_44_ = GetSubBGVRAMBanks();
        task->savedMainObjVRAMBanks_48_ = GetMainObjVRAMBanks();
        task->savedSubObjVRAMBanks_4c_ = GetSubObjVRAMBanks();
        task->savedTextureImageVRAMBanks_50_ = GetTextureImageVRAMBanks();
        task->savedTexturePaletteVRAMBanks_54_ = GetTexturePaletteVRAMBanks();
        task->savedTextureImageVRAMSize_98_ = GetTextureImageAssignedVRAMSize();
        task->savedTexturePaletteVRAMSize_9c_ = GetTexturePaletteAssignedVRAMSize();
        SaveTextureImageAllocationState((unsigned int*)(task->savedTextureImageAllocation_68_));
        SaveTexturePaletteAllocationState((unsigned int*)(task->savedTexturePaletteAllocation_90_));
        Struct_ov003_0217e6b0 displayControl = inline_ov003_0217e6b0();
        task->savedScreenBase64K_58_ = displayControl.screenBase64K_3_3_;
        task->savedCharacterBase64K_5c_ = displayControl.characterBase64K_3_0_;
        task->savedObjMappingBits_60_ = DISPCNT & 0x300010;
        task->savedSubObjMappingBits_64_ = DISPCNTSUB & 0x300010;
        task->savedClearColor_a0_ = GetZoneClearColor_0201e830((ZoneFeatures_0201e830*)((char*)GetZone3D_02012fe4() + Enum_ov003_0217e6b0_108));
        task->unknown_a4_ = GetFlags00(gameResources);
        task->unknown_a8_ = GetFlags04(gameResources);
        task->unknown_ac_ = GetFlags08(gameResources);
        SetFlags00(gameResources, 4);
        SetFlags04(gameResources, 0x8de);
        UnloadZone_ov017_0219bf74();
        gameResources->allocator_array_38[0].Reset();
        ((TextureArena*)((TextureVRAMArea_0203d028*)gameResources->unknown_2cc_))->Reset();
        task->allocator_8_.CreateTypeA(gameResources->allocator_array_38[0].Allocate(Enum_ov003_0217e6b0_238492), Enum_ov003_0217e6b0_238492);
        task->allocator_8_.Reset();
        task->pCompanionCreationMenu_1c_ = task->allocator_8_.Allocate(Enum_ov003_0217e6b0_3512);
        LoadOverlay_020a1940(OVERLAY_ID(9));
        PushSubOverlay_020a1ef0(1);
        func_ov009_0218454c(task->pCompanionCreationMenu_1c_, task->vocation_b4_, 1);
        func_ov008_021842a0(task->pCompanionCreationMenu_1c_, &task->allocator_8_);
        void* memberData = task->allocator_8_.Allocate(Enum_ov003_0217e6b0_2404);
        if (memberData) {
            InitPartyMemberData_02082828(memberData);
            *(void**)((char*)task->pCompanionCreationMenu_1c_ + Enum_ov003_0217e6b0_3464) = memberData;
        }
        task->pSavedCamera_b0_ = func_020100bc(gameState);
        SetMainScreenOnTop_ov003_0217eea8(1);
        task->state_20_++;
    } else if (task->state_20_ == 2) {
        LockStagedTextureVRAMCopying();
        DisableSubBGVRAMBanks();
        DisableMainObjVRAMBanks();
        DisableSubObjVRAMBanks();
        DisableTextureImageVRAMBanks();
        MapVRAMBanksToTextureImage(1);
        InitializeTextureImageAllocation(1, 1);
        MapVRAMBanksToSubBG(4);
        MapVRAMBanksToMainObj(0x20);
        DISPCNT = (DISPCNT & 0xffcfffef) | 0x10;
        MapVRAMBanksToSubObj(8);
        DISPCNTSUB = (DISPCNTSUB & 0xffcfffef) | 0x10;
        UpdateVRAMStagingVRAMBanks();
        UnlockStagedTextureVRAMCopying();
        DISPCNT = (DISPCNT & ~0x1f00) | 0x1f00;
        SetMainDisplayAndBGMode_020c391c(1, 0, 1);
        BG1CNT = (BG1CNT & 0x43) | 0x1d00;
        BG2CNT = (BG2CNT & 0x43) | 0x1e08;
        BG3CNT = (BG3CNT & 0x43) | 0x1f0c;
        BG0CNT = (BG0CNT & ~3) | 2;
        BG1CNT = (BG1CNT & ~3) | 3;
        BG2CNT = (BG2CNT & ~3) | 1;
        BG3CNT = BG3CNT & ~3;
        DISPCNTSUB = (DISPCNTSUB & ~0x1f00) | 0x1700;
        SetSubBGMode_020c3984(0);
        BG0CNTSUB = (BG0CNTSUB & 0x43) | 0x1d00;
        BG1CNTSUB = (BG1CNTSUB & 0x43) | 0x1e10;
        BG2CNTSUB = (BG2CNTSUB & 0x43) | 0x1f18;
        BG0CNTSUB = (BG0CNTSUB & ~3) | 2;
        BG1CNTSUB = (BG1CNTSUB & ~3) | 1;
        BG2CNTSUB = BG2CNTSUB & ~3;
        Set3DClearColorAndDepth_020c5588(0, 0, 0x7fff, 0, 0);
        func_020c54a4(0, 0, 0, 0);
        char* oamManager = (char*)func_0203bd08();
        ResetOAMManager_0203bd24(oamManager);
        *(int*)oamManager = 0;
        int* spriteTextManager = GetSpriteTextManager_0203bd14();
        *spriteTextManager = func_0203be4c(oamManager) + 0x200;
        LoadSpriteTextPalettes_0203c35c(spriteTextManager);
        spriteTextManager[Enum_ov003_0217e6b0_1288 / 4] = 0x7000;
        task->state_20_++;
    } else if (task->state_20_ == 3) {
        if (func_ov009_02184a18(task->pCompanionCreationMenu_1c_)) {
            task->state_20_++;
        }
    } else if (task->state_20_ == 4) {
        SetMainScreenOnTop_ov003_0217eea8(0);
        DisableSubBGVRAMBanks();
        DisableMainObjVRAMBanks();
        DisableSubObjVRAMBanks();
        DisableTextureImageVRAMBanks();
        MapVRAMBanksToSubBG(task->savedSubBGVRAMBanks_44_);
        MapVRAMBanksToMainObj(task->savedMainObjVRAMBanks_48_);
        MapVRAMBanksToSubObj(task->savedSubObjVRAMBanks_4c_);
        MapVRAMBanksToTextureImage(task->savedTextureImageVRAMBanks_50_);
        InitializeTextureImageAllocation((unsigned short)(task->savedTextureImageVRAMSize_98_ >> 17), 1);
        RestoreTextureImageAllocationState((const unsigned int*)(task->savedTextureImageAllocation_68_));
        inline_ov003_0217e6b0_2((Enum_ov003_0217e6b0)task->savedObjMappingBits_60_);
        inline_ov003_0217e6b0_3((Enum_ov003_0217e6b0)task->savedSubObjMappingBits_64_);
        DISPCNT = (DISPCNT & ~0x1f00) | (task->savedMainScreenLayers_38_ << 8);
        DISPCNTSUB = (DISPCNTSUB & ~0x1f00) | (task->savedSubScreenLayers_3c_ << 8);
        RestoreMainBGControl_02074bd0((BGControlSave_02074bd0*)task->bgControlSave_24_);
        RestoreSubBGControl_02074bf4((BGControlSave_02074bf4*)task->bgControlSave_24_);
        Set3DClearColorAndDepth_020c5588(task->savedClearColor_a0_, 0x10, 0x7fff, 0, 0);
        char blankTile[0x20];
        memset(blankTile, 0, 0x20);
        CleanInvalidateCacheRange((const void*)(blankTile), 0x20);
        LoadToMainBG1CharacterData(blankTile, 0, 0x20);
        ClearFlags00(gameResources, -1);
        ClearFlags04(gameResources, -1);
        ClearFlags08(gameResources, -1);
        SetFlags00(gameResources, task->unknown_a4_);
        SetFlags04(gameResources, task->unknown_a8_);
        SetFlags08(gameResources, task->unknown_ac_);
        SetFlags00(gameResources, 4);
        SetFlags04(gameResources, 2);
        func_02053c6c((unsigned char*)gameState->GetProtagonist());
        StageAllPartyMemberTextures_ov017_0218f79c(gameResources);
        StageMonsterModelTemplateTextures_ov017_021a2840(gameResources);
        RestageEffectResourceTextures_02058564((EffectManager_02058564_2*)GetEffectManager_02057924());
        SetCamera_020100c4(gameState, (int)task->pSavedCamera_b0_);
        LoadFieldIcons_ov017_0219b624(gameResources);
        LoadCommonFieldResources_ov017_0219ba0c(gameResources, 0);
        char* textureArena = gameResources->unknown_2cc_;
        void* messageWindow = (void*)GetMessageWindow_020421a0();
        ((TextureArena*)((TextureVRAMArea_0203d028*)(textureArena + 0x5b0)))->Reset();
        ((TextureArena*)(textureArena + 0x5b0))->Restore();
        InitMessageGlyphs_020432c4(messageWindow);
        ((TextureArena*)(textureArena + 0x5b0))->Save();
        task->state_20_++;
    } else if (task->state_20_ == 5) {
        if (*(int*)((char*)task->pCompanionCreationMenu_1c_ + Enum_ov003_0217e6b0_3484) & 0x400) {
            QueuePattyMenuAfterCreation_ov017_021b66b8((char*)gameResources);
        } else {
            QueuePattyMenuAfterCancel_ov017_021b66f0((unsigned char*)gameResources);
        }
        CloseCompanionCreation_ov003_0217e67c(task);
        ClearFlags00(gameResources, 0x10);
        QueueZoneReload_ov017_0219bd1c(1, 0, 0, 0);
        task->state_20_++;
    } else if (task->state_20_ == 6) {
        if (*(int*)((char*)GetZone3D_02012fe4() + Enum_ov003_0217e6b0_1060) != 0) {
            return;
        }
        ClearFlags04(gameResources, 2);
        QueueAllPartyMemberModelLoads_ov017_0218f758(gameResources);
        SetMainBrightness(gameResources, 0, 0xf);
        task->state_20_++;
    } else {
        if (IsBrightnessTransitionActive(gameResources)) {
            return;
        }
        task->isFinished_1_ = 1;
        if (IsTypeInQueue_02046b60((Queue_02038598_5*)gameResources->unknown_ptr_array_36fc[0], 0x17)) {
            return;
        }
        EnablePlayerControl_020397c0(object);
        ClearFlags04(gameResources, 0xc0);
        return;
    }
    DisablePlayerControl_020397cc((Struct_02018300_3*)object, 1);
}
