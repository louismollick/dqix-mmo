#include <globaldefs.h>
#include "GameState/Field3b0.h"

#if defined(jpn)
enum { Enum_ov017_021c0850_123784 = 0x1e384, Enum_ov017_021c0850_2888 = 0xb44, Enum_ov017_021c0850_108 = 0x8c, Enum_ov017_021c0850_1288 = 0x608, Enum_ov017_021c0850_728 = 0x228, Enum_ov017_021c0850_742 = 0x236 };
#else
enum { Enum_ov017_021c0850_123784 = 0x1e388, Enum_ov017_021c0850_2888 = 0xb48, Enum_ov017_021c0850_108 = 0x6c, Enum_ov017_021c0850_1288 = 0x508, Enum_ov017_021c0850_728 = 0x2d8, Enum_ov017_021c0850_742 = 0x2e6 };
#endif

#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "Resource/GameResources.h"
#include "NitroSDK/Cache.h"
#include "NitroSDK/ColorEffects.h"
#include "NitroSDK/Graphics.h"
#include "NitroSDK/LoadToVRAM.h"
#include "NitroSDK/OverlayId.h"
#include "NitroSDK/VRAM.h"
#include "World/Object3D.h"
#include "Resource/Brightness.h"
#include "Graphics/TextureArena.h"
#include "NitroSDK/VRAMAllocation.h"

#if defined(jpn)
#define func_020c54a4 func_020c6f70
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

struct AllocatorUnion;
struct Struct_02018300_3;
struct Struct_ov017_021c0580;
struct ZoneFeatures_0201e830;
struct BGControlSave_02074b64;
struct BGControlSave_02074bd0;
struct BGControlSave_02074bf4;
struct Queue_020469f8;
struct QueueNode_020469f8_2;

struct Struct_ov003_0217e6b0 {
    unsigned int unknown_0_0_ : 24;
    unsigned int characterBase64K_3_0_ : 3;
    unsigned int screenBase64K_3_3_ : 3;
    unsigned int unknown_3_6_ : 2;
};

struct Struct_ov017_021c0850 {
    char unknown_0_[0xb13];
    unsigned char selectedList_b13_;
    short commentId_b14_;
    short commentFileId_b16_;
    union {
        unsigned int flags_b18_;
        struct {
            unsigned int unknown_0_0_ : 1;
            unsigned int unknown_0_1_ : 17;
            unsigned int unknown_2_2_ : 1;
            unsigned int unknown_2_3_ : 13;
        } unknown1_b18_;
    };
    char unknown_b1c_[0xc];
    unsigned char listId_b28_;
    unsigned char firstVisibleIndex_b29_;
};

struct Struct_ov017_021c0850_2 {
    char unknown_0_;
    unsigned char isFinished_1_;
    char unknown_2_[6];
    SafeAllocator allocator_8_;
    Struct_ov017_021c0850* pBattleRecords_1c_;
    int state_20_;
    unsigned char listId_24_;
    unsigned char firstVisibleIndex_25_;
    unsigned char isCompletionMessageShown_26_;
    char unknown_27_;
    short commentId_28_;
    short commentFileId_2a_;
    char bgControlSave_2c_[0x10];
    unsigned char isMainSaved_3c_;
    unsigned char isSubSaved_3d_;
    char unknown_3e_[2];
    int savedMainScreenLayers_40_;
    int savedSubScreenLayers_44_;
    int savedMainBGVRAMBanks_48_;
    int savedSubBGVRAMBanks_4c_;
    char unknown_50_[8];
    int savedTextureImageVRAMBanks_58_;
    int savedTexturePaletteVRAMBanks_5c_;
    int savedScreenBase64K_60_;
    int savedCharacterBase64K_64_;
    int savedObjMappingBits_68_;
    char unknown_6c_[4];
    int savedTextureImageAllocation_70_[10];
    int savedTexturePaletteAllocation_98_[2];
    unsigned int savedTextureImageVRAMSize_a0_;
    unsigned int savedTexturePaletteVRAMSize_a4_;
    unsigned short savedClearColor_a8_;
    char unknown_aa_[2];
    int unknown_ac_;
    int unknown_b0_;
    int unknown_b4_;
    void* pSavedCamera_b8_;
    unsigned char isOpenedFromField_bc_;
};

extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3* object, int standStill);
extern "C" void ReleaseFileTablesForSpace_020a0cc4(unsigned int neededSize);
extern "C" void LoadFileTables_020a0c0c(void);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern "C" void LoadOverlay_020a1940(unsigned int overlayId);
extern "C" void PushSubOverlay_020a1ef0(int subOverlayEntry);
extern "C" void InitBattleRecords_ov008_021843f8(void* battleRecords);
extern "C" void func_ov008_021842a0(void* arg0, SafeAllocator* arg1);
struct Struct_0209cae8;
extern "C" int GetMusicIndex_0209cae8(Struct_0209cae8*);
struct MusicManager_02109bf4_4;
extern "C" void StopMusic_0209c678(MusicManager_02109bf4_4*, int);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" void* GetNPCManager_0203cf4c(void);
extern "C" void SaveNPCStates_0203e0a0(void* manager, unsigned short zoneId);
void SetBrightness(GameResources* resources, int brightness, int duration);
void SetMainBrightness(GameResources* resources, int brightness, int duration);
int IsBrightnessTransitionActive(GameResources* resources);
extern "C" void SaveMainBGControl_02074af4(void* save);
extern "C" void SaveSubBGControl_02074b64(BGControlSave_02074b64* save);
extern "C" unsigned short GetZoneClearColor_0201e830(ZoneFeatures_0201e830* zoneFeatures);
extern "C" void SetCamera_020100c4(GameState* gameState, int camera);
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
extern "C" int IsLocalWirelessHostDisconnected_ov017_021959b4(void);
extern "C" void func_ov008_02184a2c(char*);
extern "C" int UpdateBattleRecords_ov008_02184754(void* battleRecords);
extern "C" void RestoreMainBGControl_02074bd0(BGControlSave_02074bd0* save);
extern "C" void RestoreSubBGControl_02074bf4(BGControlSave_02074bf4* save);
extern "C" void* DestroyBattleRecords_ov008_021845ac(void* battleRecords);
extern "C" void StageAllPartyMemberTextures_ov017_0218f79c(void* gameResources);
extern "C" void LoadFieldIcons_ov017_0219b624(GameResources* gameResources);
extern "C" int GetMessageWindow_020421a0(void);
struct TextureVRAMArea_0203d028;
extern "C" void InitMessageGlyphs_020432c4(void* window);
extern "C" void QueueZoneReload_ov017_0219bd1c(int isPrepended, int loadFlags, int isInsertedAfterHead, int isQuestersRestLevelApplied);
extern "C" void ResetBattleRecordsTask_ov017_021c0820(Struct_ov017_021c0580*);
struct Struct_ov017_021c0334;
extern "C" void func_ov017_021c0334(Struct_ov017_021c0334*);
struct Struct_ov017_021b146c;
extern "C" void ResetKrakPotTask_ov017_021b14a0(Struct_ov017_021b146c*);
extern "C" void SetKrakPotTaskIsOpenedFromRecordsMenu_ov017_021b1d3c(void* task, int isOpenedFromRecordsMenu);
extern "C" void PrependToQueue_020469f8(Queue_020469f8* queue, QueueNode_020469f8_2* node);
extern "C" void OpenBattleRecordsList_ov017_021c0580(void* recordsMenu, int listId, const char* fileName, void* setupFunction);
extern "C" int GetZoneMusicIndex_0209cd50(int zoneId);
struct Struct_0209c3b4_2;
extern "C" void PlayMusic_0209c3b4(Struct_0209c3b4_2*, int);
extern "C" void EnablePlayerControl_020397c0(void* object);
extern "C" void FreeBattleRecordsTaskMemory_ov017_021c07d0(void* recordsMenu);
extern "C" int SetupWardrobeMenu_ov004_0215502c(SafeAllocator* allocator, int menu);
extern "C" int SetupItemListMenu_ov004_021560b0(SafeAllocator* allocator, int menu);
extern "C" int SetupAccoladesMenu_ov004_02156dc8(SafeAllocator* allocator, int menu);
extern "C" int SetupQuestListMenu_ov004_021677b4(SafeAllocator* allocator, void* menu);
extern "C" int func_ov004_0216aa70(SafeAllocator* arg0, void* arg1);

extern AllocatorUnion gMainHeap_02114e20;
extern int gMusicManager_02109bf4;
extern char data_ov017_021d7f00[];
extern char data_ov017_021d7f07[];
extern char data_ov017_021d7f12[];
extern char data_ov017_021d7f19[];
extern char data_ov017_021d7f22[];

#define POWCNT1 (*(volatile unsigned short*)0x04000304)

static inline void inline_ov017_021c0850(int arg0) {
    POWCNT1 = (unsigned short)((POWCNT1 & ~0x8000) | (arg0 << 15));
}

static inline void inline_ov017_021c0850_2(int arg0) {
    BG3CNT = (unsigned short)((BG3CNT & ~3) | arg0);
}

static inline void inline_ov017_021c0850_3(int arg0) {
    DISPCNTSUB = (DISPCNTSUB & ~0x1f00) | (arg0 << 8);
}

static inline Struct_ov003_0217e6b0 inline_ov003_0217e6b0(void) {
    return *(volatile Struct_ov003_0217e6b0*)&DISPCNT;
}

// USA: UpdateBattleRecordsTask_ov017_021c0850
extern "C" ARM void UpdateBattleRecordsTask_ov017_021c0850(Struct_ov017_021c0850_2* recordsMenu) {
    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetGameResources();
    GameObject* object = gameState->GetUnknownGameObject();
    DisablePlayerControl_020397cc((Struct_02018300_3*)object, 1);

    if (recordsMenu->state_20_ == 0) {
        ReleaseFileTablesForSpace_020a0cc4(Enum_ov017_021c0850_123784);
        void* bufferStart = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, Enum_ov017_021c0850_123784);
        if (bufferStart == NULL) {
            LoadFileTables_020a0c0c();
            recordsMenu->isFinished_1_ = 1;
            return;
        }
        recordsMenu->allocator_8_.CreateTypeA(bufferStart, Enum_ov017_021c0850_123784);
        recordsMenu->allocator_8_.Reset();
        recordsMenu->pBattleRecords_1c_ = (Struct_ov017_021c0850*)recordsMenu->allocator_8_.Allocate(Enum_ov017_021c0850_2888);
        if (recordsMenu->pBattleRecords_1c_ == NULL) {
            LoadFileTables_020a0c0c();
            recordsMenu->isFinished_1_ = 1;
            return;
        }
        LoadOverlay_020a1940(OVERLAY_ID(8));
        PushSubOverlay_020a1ef0(1);
        InitBattleRecords_ov008_021843f8(recordsMenu->pBattleRecords_1c_);
        func_ov008_021842a0(recordsMenu->pBattleRecords_1c_, &recordsMenu->allocator_8_);
        recordsMenu->pBattleRecords_1c_->listId_b28_ = recordsMenu->listId_24_;
        recordsMenu->pBattleRecords_1c_->firstVisibleIndex_b29_ = recordsMenu->firstVisibleIndex_25_;
        recordsMenu->pBattleRecords_1c_->commentId_b14_ = recordsMenu->commentId_28_;
        recordsMenu->pBattleRecords_1c_->commentFileId_b16_ = recordsMenu->commentFileId_2a_;
        Struct_ov017_021c0850* battleRecords = recordsMenu->pBattleRecords_1c_;
        if (recordsMenu->isCompletionMessageShown_26_) {
            battleRecords->flags_b18_ |= 0x40000;
        } else {
            battleRecords->flags_b18_ &= ~0x40000;
        }
        if (recordsMenu->isOpenedFromField_bc_) {
            recordsMenu->pBattleRecords_1c_->flags_b18_ |= 1;
            if (GetMusicIndex_0209cae8((Struct_0209cae8*)&gMusicManager_02109bf4) != 0x29) {
                StopMusic_0209c678((MusicManager_02109bf4_4*)&gMusicManager_02109bf4, 0xf);
            }
        }
        unsigned short* zone = (unsigned short*)GetZone3D_02012fe4();
        SaveNPCStates_0203e0a0(GetNPCManager_0203cf4c(), *zone);
        if (GetBrightness((GameResources*)gameResources, false) != -0x10
            || GetBrightness((GameResources*)gameResources, true) != -0x10) {
            SetBrightness(gameResources, -0x10, 0xf);
        }
        recordsMenu->state_20_++;
    } else if (recordsMenu->state_20_ == 1) {
        if (IsBrightnessTransitionActive(gameResources)) {
            return;
        }
        if (!recordsMenu->isOpenedFromField_bc_) {
            recordsMenu->state_20_++;
            return;
        }
        recordsMenu->isMainSaved_3c_ = 0;
        recordsMenu->isSubSaved_3d_ = 0;
        SaveMainBGControl_02074af4(recordsMenu->bgControlSave_2c_);
        recordsMenu->savedMainScreenLayers_40_ = (DISPCNT & 0x1f00) >> 8;
        SaveSubBGControl_02074b64((BGControlSave_02074b64*)recordsMenu->bgControlSave_2c_);
        recordsMenu->savedSubScreenLayers_44_ = (DISPCNTSUB & 0x1f00) >> 8;
        recordsMenu->savedMainBGVRAMBanks_48_ = GetMainBGVRAMBanks();
        recordsMenu->savedSubBGVRAMBanks_4c_ = GetSubBGVRAMBanks();
        recordsMenu->savedTextureImageVRAMBanks_58_ = GetTextureImageVRAMBanks();
        recordsMenu->savedTexturePaletteVRAMBanks_5c_ = GetTexturePaletteVRAMBanks();
        recordsMenu->savedTextureImageVRAMSize_a0_ = GetTextureImageAssignedVRAMSize();
        recordsMenu->savedTexturePaletteVRAMSize_a4_ = GetTexturePaletteAssignedVRAMSize();
        SaveTextureImageAllocationState((unsigned int*)(recordsMenu->savedTextureImageAllocation_70_));
        SaveTexturePaletteAllocationState((unsigned int*)(recordsMenu->savedTexturePaletteAllocation_98_));
        Struct_ov003_0217e6b0 displayControl = inline_ov003_0217e6b0();
        recordsMenu->savedScreenBase64K_60_ = displayControl.screenBase64K_3_3_;
        recordsMenu->savedCharacterBase64K_64_ = displayControl.characterBase64K_3_0_;
        recordsMenu->savedObjMappingBits_68_ = DISPCNT & 0x300010;
        recordsMenu->savedClearColor_a8_ = GetZoneClearColor_0201e830((ZoneFeatures_0201e830*)((char*)GetZone3D_02012fe4() + Enum_ov017_021c0850_108));
        recordsMenu->unknown_ac_ = GetFlags00(gameResources);
        recordsMenu->unknown_b0_ = GetFlags04(gameResources);
        recordsMenu->unknown_b4_ = GetFlags08(gameResources);
        recordsMenu->pSavedCamera_b8_ = func_020100bc(gameState);
        recordsMenu->state_20_++;
    } else if (recordsMenu->state_20_ == 2) {
        LockStagedTextureVRAMCopying();
        DisableSubBGVRAMBanks();
        DisableSubObjVRAMBanks();
        DisableTextureImageVRAMBanks();
        inline_ov017_021c0850(0);
        MapVRAMBanksToTextureImage(1);
        InitializeTextureImageAllocation(1, 1);
        MapVRAMBanksToSubBG(4);
        MapVRAMBanksToSubObj(0x100);
        DISPCNTSUB = (DISPCNTSUB & 0xffcfffef) | 0x10;
        UpdateVRAMStagingVRAMBanks();
        UnlockStagedTextureVRAMCopying();
        DISPCNT = (DISPCNT & ~0x1f00) | 0x1300;
        SetMainDisplayAndBGMode_020c391c(1, 0, 1);
        BG1CNT = (BG1CNT & 0x43) | 0x1e00;
        BG0CNT = (BG0CNT & ~3) | 1;
        BG1CNT = (BG1CNT & ~3) | 2;
        BG2CNT = (BG2CNT & ~3) | 3;
        inline_ov017_021c0850_2(0);
        ColorEffect_ConfigureAlphaBlend(0x04000050, 1, 2, 0xf, 0x1f);
        inline_ov017_021c0850_3(0x13);
        SetSubBGMode_020c3984(0);
        BG0CNTSUB = (BG0CNTSUB & 0x43) | 0xe00;
        BG1CNTSUB = (BG1CNTSUB & 0x43) | 0xf08;
        BG0CNTSUB = (BG0CNTSUB & ~3) | 1;
        BG1CNTSUB = BG1CNTSUB & ~3;
        BG2CNTSUB = (BG2CNTSUB & ~3) | 2;
        BG3CNTSUB = (BG3CNTSUB & ~3) | 3;
        SetFlags00(gameResources, 4);
        SetFlags04(gameResources, 0x8de);
        Set3DClearColorAndDepth_020c5588(0, 0, 0x7fff, 0, 0);
        func_020c54a4(0, 0, 0, 0);
        char* oamManager = (char*)func_0203bd08();
        ResetOAMManager_0203bd24(oamManager);
        *(int*)oamManager = 0;
        int* spriteTextManager = GetSpriteTextManager_0203bd14();
        *spriteTextManager = func_0203be4c(oamManager) + 0x200;
        LoadSpriteTextPalettes_0203c35c(spriteTextManager);
        spriteTextManager[Enum_ov017_021c0850_1288 / 4] = 0x7000;
        recordsMenu->state_20_++;
    } else if (recordsMenu->state_20_ == 3) {
        if (IsLocalWirelessHostDisconnected_ov017_021959b4()) {
            func_ov008_02184a2c((char*)recordsMenu->pBattleRecords_1c_);
        }
        if (UpdateBattleRecords_ov008_02184754(recordsMenu->pBattleRecords_1c_)) {
            recordsMenu->state_20_++;
        }
    } else if (recordsMenu->state_20_ == 4) {
        LockStagedTextureVRAMCopying();
        DisableSubBGVRAMBanks();
        DisableTextureImageVRAMBanks();
        MapVRAMBanksToSubBG(recordsMenu->savedSubBGVRAMBanks_4c_);
        MapVRAMBanksToTextureImage(recordsMenu->savedTextureImageVRAMBanks_58_);
        InitializeTextureImageAllocation((unsigned short)(recordsMenu->savedTextureImageVRAMSize_a0_ >> 17), 1);
        RestoreTextureImageAllocationState((const unsigned int*)(recordsMenu->savedTextureImageAllocation_70_));
        UpdateVRAMStagingVRAMBanks();
        UnlockStagedTextureVRAMCopying();
        DISPCNT = (DISPCNT & ~0x1f00) | (recordsMenu->savedMainScreenLayers_40_ << 8);
        DISPCNTSUB = (DISPCNTSUB & ~0x1f00) | (recordsMenu->savedSubScreenLayers_44_ << 8);
        RestoreMainBGControl_02074bd0((BGControlSave_02074bd0*)recordsMenu->bgControlSave_2c_);
        RestoreSubBGControl_02074bf4((BGControlSave_02074bf4*)recordsMenu->bgControlSave_2c_);
        Set3DClearColorAndDepth_020c5588(recordsMenu->savedClearColor_a8_, 0x10, 0x7fff, 0, 0);
        DestroyBattleRecords_ov008_021845ac(recordsMenu->pBattleRecords_1c_);
        char blankTile[0x20];
        memset(blankTile, 0, 0x20);
        CleanInvalidateCacheRange((const void*)(blankTile), 0x20);
        LoadToMainBG1CharacterData(blankTile, 0, 0x20);
        ClearFlags00(gameResources, -1);
        ClearFlags04(gameResources, -1);
        ClearFlags08(gameResources, -1);
        SetFlags00(gameResources, recordsMenu->unknown_ac_);
        SetFlags04(gameResources, recordsMenu->unknown_b0_);
        SetFlags08(gameResources, recordsMenu->unknown_b4_);
        StageAllPartyMemberTextures_ov017_0218f79c(gameResources);
        SetCamera_020100c4(gameState, (int)recordsMenu->pSavedCamera_b8_);
        GameState* gameState = GameState::GetInstance();
        int idx = 0x70;
        for (int i = 0; i < 0x30; i++) {
            GameObject* monster = gameState->GetMaybeFieldMonsterByIndex(idx);
            if (monster) {
                monster->obj3D_.StageTextureData();
            }
            idx++;
        }
        LoadFieldIcons_ov017_0219b624(gameResources);
        char* textureArena = gameResources->unknown_2cc_;
        void* messageWindow = (void*)GetMessageWindow_020421a0();
        ((TextureArena*)((TextureVRAMArea_0203d028*)(textureArena + 0x5b0)))->Reset();
        ((TextureArena*)(textureArena + 0x5b0))->Restore();
        InitMessageGlyphs_020432c4(messageWindow);
        ((TextureArena*)(textureArena + 0x5b0))->Save();
        if (recordsMenu->pBattleRecords_1c_->selectedList_b13_ == 0) {
            QueueZoneReload_ov017_0219bd1c(1, 0, 0, 0);
        }
        recordsMenu->state_20_++;
    } else if (recordsMenu->state_20_ == 5) {
        recordsMenu->isMainSaved_3c_ = 0;
        recordsMenu->isSubSaved_3d_ = 0;
        SaveMainBGControl_02074af4(recordsMenu->bgControlSave_2c_);
        SaveSubBGControl_02074b64((BGControlSave_02074b64*)recordsMenu->bgControlSave_2c_);
        recordsMenu->firstVisibleIndex_25_ = recordsMenu->pBattleRecords_1c_->firstVisibleIndex_b29_;
        recordsMenu->isCompletionMessageShown_26_ = (recordsMenu->pBattleRecords_1c_->flags_b18_ & 0x40000) != 0;
        recordsMenu->commentId_28_ = recordsMenu->pBattleRecords_1c_->commentId_b14_;
        recordsMenu->commentFileId_2a_ = recordsMenu->pBattleRecords_1c_->commentFileId_b16_;
        GameResources* var16 = GetGameResources();
        Queue_020469f8* queue = (Queue_020469f8*)var16->unknown_ptr_array_36fc[0];
        QueueNode_020469f8_2* node;
        switch (recordsMenu->pBattleRecords_1c_->selectedList_b13_) {
        case 1:
            ResetBattleRecordsTask_ov017_021c0820((Struct_ov017_021c0580*)recordsMenu);
            recordsMenu->listId_24_ = 0;
            node = (QueueNode_020469f8_2*)var16->unknown_ptr_array_3afc[15];
            func_ov017_021c0334((Struct_ov017_021c0334*)node);
            PrependToQueue_020469f8(queue, node);
            return;
        case 2:
            OpenBattleRecordsList_ov017_021c0580(recordsMenu, 1, data_ov017_021d7f00, (void*)SetupWardrobeMenu_ov004_0215502c);
            return;
        case 3:
            OpenBattleRecordsList_ov017_021c0580(recordsMenu, 2, data_ov017_021d7f07, (void*)SetupItemListMenu_ov004_021560b0);
            return;
        case 4:
            ResetBattleRecordsTask_ov017_021c0820((Struct_ov017_021c0580*)recordsMenu);
            recordsMenu->listId_24_ = 3;
            node = (QueueNode_020469f8_2*)var16->unknown_ptr_array_3afc[18];
            ResetKrakPotTask_ov017_021b14a0((Struct_ov017_021b146c*)node);
            SetKrakPotTaskIsOpenedFromRecordsMenu_ov017_021b1d3c(node, 1);
            PrependToQueue_020469f8(queue, node);
            return;
        case 5:
            OpenBattleRecordsList_ov017_021c0580(recordsMenu, 4, data_ov017_021d7f12, (void*)SetupAccoladesMenu_ov004_02156dc8);
            return;
        case 6:
            OpenBattleRecordsList_ov017_021c0580(recordsMenu, 5, data_ov017_021d7f19, (void*)SetupQuestListMenu_ov004_021677b4);
            return;
        case 7:
            OpenBattleRecordsList_ov017_021c0580(recordsMenu, 6, data_ov017_021d7f22, (void*)func_ov004_0216aa70);
            return;
        case 0: {
            SetMainBrightness(gameResources, 0, 0xf);
            PlayMusic_0209c3b4((Struct_0209c3b4_2*)&gMusicManager_02109bf4, GetZoneMusicIndex_0209cd50(*(unsigned short*)GetZone3D_02012fe4()));
            char* messageWindow = (char*)GetMessageWindow_020421a0();
            *(int*)(messageWindow + Enum_ov017_021c0850_728) = 0;
            *(unsigned char*)(messageWindow + Enum_ov017_021c0850_742) = 1;
            break;
        }
        }
        recordsMenu->state_20_++;
    } else {
        if (IsBrightnessTransitionActive(gameResources)) {
            return;
        }
        if (recordsMenu->pBattleRecords_1c_->selectedList_b13_ == 0) {
            EnablePlayerControl_020397c0(object);
        } else {
            DisablePlayerControl_020397cc((Struct_02018300_3*)object, 1);
        }
        FreeBattleRecordsTaskMemory_ov017_021c07d0(recordsMenu);
        LoadFileTables_020a0c0c();
        recordsMenu->isFinished_1_ = 1;
    }
}
