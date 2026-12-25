#include <globaldefs.h>
#include <GameState/GameState.h>
#include <World/Zone3D.h>
#include "World/Zone3DTypes.h"
#include <NitroSDK/Cache.h>
#include <std_library_functions.h>
#include "Resource/Brightness.h"
#include "Graphics/TextureArena.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_020a1df8 func_020a3b70
#endif

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

struct MusicManager_02109bf4_4;
struct Struct_0209c3b4_2;
struct Struct_02018300_3;
struct VRAMBankSwitch_020979c0;
struct BGControlSave_02074b64;
struct BGControlSave_02074bd0;
struct BGControlSave_02074bf4;
struct TextureVRAMArea_0203d028;
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
struct Struct_ov017_021b1564_7 {
    unsigned char unknown_0_, isFinished_1_;
    char unknown_2_[6];
    SafeAllocator allocator_8_;
    VRAMBankSwitch_020979c0* pBankSwitch_1c_;
    char bgControlSave_20_[0x10];
    unsigned char isMainSaved_30_, isSubSaved_31_;
    char unknown_32_[2];
    unsigned int savedMainScreenLayers_34_, savedSubScreenLayers_38_;
    unsigned int unknown_3c_, unknown_40_, unknown_44_;
    unsigned char state_48_, isOpenedFromRecordsMenu_49_, hasHostDisconnected_4a_;
};
struct Struct_ov017_021b1564_8 {
#if defined(jpn)
    char unknown_0_[0x28];
#else
    char unknown1_0_[0x5c];
#endif
    signed char* pTextBuffer_5c_;
#if defined(jpn)
    char unknown_2c_[0x868 - 0x2c];
#else
    char unknown_60_[0x998 - 0x60];
#endif
    int isOpen_998_;
};
struct Struct_ov017_021b1564 { char unknown_0_[0x394]; unsigned short flags_394_; char unknown_396_[0x9e]; unsigned char hasHostDisconnected_434_; };
struct Struct_ov017_021b1564_2 { char unknown_0_[0x1000]; char characterData_1000_[1]; };
struct Struct_ov017_021b1564_3 { char unknown_0_[0x820]; Struct_ov017_021b1564_2 characterDataBlock_820_; };
struct Struct_ov017_021b1564_4 { char unknown_0_[0xae]; short targetFacing_ae_; };
struct Struct_ov017_021b1564_5 { char unknown_0_[0x5b0]; char textureArena_5b0_[1]; };
struct Struct_ov017_021b1564_6 { char unknown_0_[0x114]; void* pNPCData_114_; char unknown_118_[0xc]; int scriptKey_124_; char unknown_128_[0x11]; unsigned char isStartSoundSkipped_139_; };
extern "C" GameResources* GetResources_0200fb8c(int*);
extern "C" unsigned int* func_020d6c00();
extern "C" Struct_ov017_021b1564_8* GetMessageWindow_020421a0();
extern "C" unsigned char* GetFollowCamera_020100f8(char*);
extern "C" void DisableCameraTurning_020a27b8(unsigned char*);
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3*, int);
#if defined(jpn)
extern "C" void StartMessage_0204500c(void*, signed char*, int);
enum { Enum_ov017_021b1564_248832 = 0x3b000, Enum_ov017_021b1564_255008 = 0x3c820 };
#else
extern "C" void StartMessage_0204500c(void*, signed char*, int, int);
enum { Enum_ov017_021b1564_248832 = 0x3cc00, Enum_ov017_021b1564_255008 = 0x3e420 };
#endif
extern "C" void ResetMessageWindow_02043204(char*);
extern "C" int GetMessageChoice_020457e0(void*);
extern "C" void EnableCameraTurning_020a27ac(void*);
void SetBrightness(GameResources*, int, int);
extern "C" void StopMusic_0209c678(MusicManager_02109bf4_4*, int);
extern "C" void SetGlobalFlags_020466e4(unsigned int*, unsigned int);
int IsBrightnessTransitionActive(GameResources*);
extern "C" void SuspendMapDisplay_020dc2bc();
extern "C" void ReleaseFileTablesForSpace_020a0cc4(unsigned int);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion*, unsigned int);
extern "C" void LoadFileTables_020a0c0c();
extern "C" void CloseMessageWindow_02043124(void*);
extern "C" void func_020a1df8(int);
extern "C" void PushSubOverlay_020a1ef0(int);
extern "C" void SetMainScreenOnTop_ov017_021b1ca8(int);
extern "C" void InitVRAMBankSwitch_020979c0(VRAMBankSwitch_020979c0*, unsigned char);
extern "C" void InitKrakPotMenu_ov006_02157a60(Struct_ov017_021b1564*);
extern "C" void AllocateKrakPotMenuBuffers_ov006_021576a0(Struct_ov017_021b1564*, SafeAllocator*, void*);
extern "C" int UpdateVRAMBankSwitchLoad_02097a04(VRAMBankSwitch_020979c0*);
extern "C" void SaveMainBGControl_02074af4(void*);
extern "C" void SaveSubBGControl_02074b64(BGControlSave_02074b64*);
extern "C" void* GetNPCManager_0203cf4c();
extern "C" Zone3D* GetZone3D_02012fe4();
extern "C" void SaveNPCStates_0203e0a0(void*, unsigned short);
extern "C" void UnloadZone_ov017_0219bf74();
extern "C" int IsQuestersRestZone_020981e4(int, int);
extern "C" void UnloadFieldObjects_ov017_021a316c(GameResources*);
extern "C" void SuspendNPCGraphics_0203d008(unsigned char*);
extern "C" int UpdateKrakPotMenu_ov006_02157d7c(Struct_ov017_021b1564*, unsigned int);
extern "C" void ReleaseKrakPotMenu_ov006_02157cc0(Struct_ov017_021b1564*);
extern "C" void RestoreVRAMBanks_02097b34(VRAMBankSwitch_020979c0*);
extern "C" void FreeKrakPotTaskMemory_ov017_021b14ec(Struct_ov017_021b1564_7*);
extern "C" void PlayMusic_0209c3b4(Struct_0209c3b4_2*, int);
extern "C" void RestoreMainBGControl_02074bd0(BGControlSave_02074bd0*);
extern "C" void RestoreSubBGControl_02074bf4(BGControlSave_02074bf4*);
extern "C" void LoadToMainBG1CharacterData(void*, int, unsigned int);
extern "C" void LoadToMainBG2CharacterData(void*, int, unsigned int);
extern "C" void LoadToMainBG1ScreenData(void*, int, unsigned int);
extern "C" void LoadToMainBG2ScreenData(void*, int, unsigned int);
extern "C" void func_02012da4(AllocatorUnion*, void*);
extern "C" void StageAllPartyMemberTextures_ov017_0218f79c(void*);
void SetAndLockMainBrightness(GameResources*, int, int);
extern "C" void func_ov017_021921fc(Vector3i*, short, int);
extern "C" void QueueZoneReload_ov017_0219bd1c(int, int, int, int);
extern "C" void ReloadFieldObjects_ov017_021a2fa0(GameResources*);
extern "C" void LoadFieldIcons_ov017_0219b624(GameResources*);
extern "C" void LoadCommonFieldResources_ov017_0219ba0c(GameResources*, int);
extern "C" void InitMessageGlyphs_020432c4(void*);
void UnlockAndSetMainBrightness(GameResources*, int, int);
extern "C" int* FindNPCById_0203df78(void*, int);
extern "C" void* GetNPCData_02040528(int*);
extern "C" void ResetTalkTask_ov017_021b8d1c(Struct_ov017_021b1564_6*);
extern "C" void AppendToQueue_020469b4(Queue_0201bdac_2*, QueueNode_0201bdac*);
extern "C" void EnablePlayerControl_020397c0(void*);
extern char gMusicManager_02109bf4[];
extern AllocatorUnion gMainHeap_02114e20;
extern Struct_ov017_021b1564* data_ov017_021d83ec;
#define REG_MAIN_DISPLAY (*(volatile unsigned int*)0x04000000)
#define REG_SUB_DISPLAY (*(volatile unsigned int*)0x04001000)

static inline int inline_ov017_021b1564(Zone3D* arg0) { SDK_NULL_ASSERT(arg0); return arg0->currentZoneID_; }

// USA: UpdateKrakPotTask_ov017_021b1564
extern "C" ARM void UpdateKrakPotTask_ov017_021b1564(Struct_ov017_021b1564_7* task, Queue_0201bdac_2* queue) {
    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetResources_0200fb8c((int*)gameState);
    unsigned int* globalFlags = func_020d6c00();
    Struct_ov017_021b1564_8* messageWindow = GetMessageWindow_020421a0();
    unsigned char* camera = GetFollowCamera_020100f8((char*)gameState);
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    if (camera) DisableCameraTurning_020a27b8(camera);
    if (task->state_48_ == 0) {
        task->unknown_3c_ = GetFlags00(gameResources);
        task->unknown_40_ = GetFlags04(gameResources);
        task->unknown_44_ = GetFlags08(gameResources);
        SetFlags04(gameResources, 0x40);
        if (!task->isOpenedFromRecordsMenu_49_) {
            GameObject* currentLeader = gameState->GetUnknownGameObject();
            if (currentLeader) DisablePlayerControl_020397cc((Struct_02018300_3*)currentLeader, 1);
            if (*messageWindow->pTextBuffer_5c_) {
#if defined(jpn)
                StartMessage_0204500c(messageWindow, messageWindow->pTextBuffer_5c_, 0);
#else
                StartMessage_0204500c(messageWindow, messageWindow->pTextBuffer_5c_, 0, 0xe3);
#endif
                messageWindow->isOpen_998_ = 1;
            } else ResetMessageWindow_02043204((char*)messageWindow);
            task->state_48_ = 100;
            return;
        }
        ++task->state_48_;
        return;
    } else if (task->state_48_ == 100) {
        if (messageWindow->isOpen_998_) return;
        if (GetMessageChoice_020457e0(messageWindow) == 1) {
            ResetMessageWindow_02043204((char*)messageWindow);
            task->isFinished_1_ = 1;
            if (camera) EnableCameraTurning_020a27ac(camera);
            return;
        }
        ResetMessageWindow_02043204((char*)messageWindow);
        SetBrightness(gameResources, -16, 16);
        StopMusic_0209c678((MusicManager_02109bf4_4*)gMusicManager_02109bf4, 15);
        SetGlobalFlags_020466e4(globalFlags, 1);
        task->state_48_ = 1;
        return;
    } else if (task->state_48_ == 1) {
        if (IsBrightnessTransitionActive(gameResources)) return;
        SuspendMapDisplay_020dc2bc();
        ++task->state_48_;
        return;
    } else if (task->state_48_ == 2) {
        ReleaseFileTablesForSpace_020a0cc4(Enum_ov017_021b1564_255008);
        Struct_ov017_021b1564_3* bufferStart = (Struct_ov017_021b1564_3*)AllocateRoundedSize_02012d88(&gMainHeap_02114e20, Enum_ov017_021b1564_255008);
        if (!bufferStart) {
            LoadFileTables_020a0c0c();
            task->isFinished_1_ = 1;
            if (camera) EnableCameraTurning_020a27ac(camera);
            return;
        }
        Struct_ov017_021b1564_2* characterDataBlock = &bufferStart->characterDataBlock_820_;
        Struct_ov017_021b1564_8* messageWindow = GetMessageWindow_020421a0();
        ResetMessageWindow_02043204((char*)messageWindow);
        CloseMessageWindow_02043124(messageWindow);
        task->allocator_8_.CreateTypeA(bufferStart, Enum_ov017_021b1564_248832);
        task->allocator_8_.Reset();
        task->pBankSwitch_1c_ = (VRAMBankSwitch_020979c0*)task->allocator_8_.Allocate(0x20);
        data_ov017_021d83ec = (Struct_ov017_021b1564*)task->allocator_8_.Allocate(0x438);
        if (!task->pBankSwitch_1c_ || !data_ov017_021d83ec) {
            LoadFileTables_020a0c0c();
            task->isFinished_1_ = 1;
            if (camera) EnableCameraTurning_020a27ac(camera);
            return;
        }
        func_020a1df8(6);
        PushSubOverlay_020a1ef0(1);
        SetMainScreenOnTop_ov017_021b1ca8(1);
        InitVRAMBankSwitch_020979c0(task->pBankSwitch_1c_, 2);
        InitKrakPotMenu_ov006_02157a60(data_ov017_021d83ec);
        if (task->isOpenedFromRecordsMenu_49_) data_ov017_021d83ec->flags_394_ |= 2;
        AllocateKrakPotMenuBuffers_ov006_021576a0(data_ov017_021d83ec, &task->allocator_8_, characterDataBlock->characterData_1000_);
        ++task->state_48_;
        return;
    } else if (task->state_48_ == 3) {
        if (!UpdateVRAMBankSwitchLoad_02097a04(task->pBankSwitch_1c_)) return;
        ++task->state_48_;
        task->isMainSaved_30_ = 0;
        task->isSubSaved_31_ = 0;
        SaveMainBGControl_02074af4(task->bgControlSave_20_);
        task->savedMainScreenLayers_34_ = (REG_MAIN_DISPLAY & 0x1f00) >> 8;
        SaveSubBGControl_02074b64((BGControlSave_02074b64*)task->bgControlSave_20_);
        task->savedSubScreenLayers_38_ = (REG_SUB_DISPLAY & 0x1f00) >> 8;
        SetFlags04(gameResources, 0x8de);
        void* npcManager = GetNPCManager_0203cf4c();
        Zone3D* zone3D = GetZone3D_02012fe4();
        SaveNPCStates_0203e0a0(npcManager, zone3D->currentZoneID_);
        UnloadZone_ov017_0219bf74();
        if (IsQuestersRestZone_020981e4((int)zone3D->unk_840, inline_ov017_021b1564(zone3D))) {
            UnloadFieldObjects_ov017_021a316c(gameResources);
            gameResources->allocator_array_38[7].Reset();
        }
        SuspendNPCGraphics_0203d008((unsigned char*)npcManager);
        SetFlags00(gameResources, 16);
        return;
    } else if (task->state_48_ == 4) {
        SuspendNPCGraphics_0203d008((unsigned char*)GetNPCManager_0203cf4c());
        unsigned int tickCount = GameState::GetInstance()->GetTickCount();
        if (!UpdateKrakPotMenu_ov006_02157d7c(data_ov017_021d83ec, tickCount)) return;
        task->hasHostDisconnected_4a_ = data_ov017_021d83ec->hasHostDisconnected_434_;
        ++task->state_48_;
        return;
    } else if (task->state_48_ == 5) {
        if (task->isOpenedFromRecordsMenu_49_) {
            ReleaseKrakPotMenu_ov006_02157cc0(data_ov017_021d83ec);
            RestoreVRAMBanks_02097b34(task->pBankSwitch_1c_);
            FreeKrakPotTaskMemory_ov017_021b14ec(task);
            LoadFileTables_020a0c0c();
            task->isFinished_1_ = 1;
            if (camera) EnableCameraTurning_020a27ac(camera);
            return;
        }
        PlayMusic_0209c3b4((Struct_0209c3b4_2*)gMusicManager_02109bf4, 7);
        ReleaseKrakPotMenu_ov006_02157cc0(data_ov017_021d83ec);
        data_ov017_021d83ec = 0;
        SetMainScreenOnTop_ov017_021b1ca8(0);
        RestoreVRAMBanks_02097b34(task->pBankSwitch_1c_);
        RestoreMainBGControl_02074bd0((BGControlSave_02074bd0*)task->bgControlSave_20_);
        REG_MAIN_DISPLAY = (REG_MAIN_DISPLAY & ~0x1f00) | (task->savedMainScreenLayers_34_ << 8);
        RestoreSubBGControl_02074bf4((BGControlSave_02074bf4*)task->bgControlSave_20_);
        REG_SUB_DISPLAY = (REG_SUB_DISPLAY & ~0x1f00) | (task->savedSubScreenLayers_38_ << 8);
        void* blankScreenData = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x800);
        if (blankScreenData) {
            memset(blankScreenData, 0, 0x800);
            CleanInvalidateCacheRange((const void*)(blankScreenData), 0x20);
            LoadToMainBG1CharacterData(blankScreenData, 0, 0x20);
            LoadToMainBG2CharacterData(blankScreenData, 0, 0x20);
            CleanInvalidateCacheRange((const void*)(blankScreenData), 0x800);
            LoadToMainBG1ScreenData(blankScreenData, 0, 0x800);
            LoadToMainBG2ScreenData(blankScreenData, 0, 0x800);
            func_02012da4(&gMainHeap_02114e20, blankScreenData);
        }
        ClearFlags00(gameResources, ~0u);
        ClearFlags04(gameResources, ~0u);
        ClearFlags08(gameResources, ~0u);
        SetFlags00(gameResources, task->unknown_3c_);
        SetFlags04(gameResources, task->unknown_40_);
        SetFlags08(gameResources, task->unknown_44_);
        StageAllPartyMemberTextures_ov017_0218f79c(gameResources);
        SetAndLockMainBrightness(gameResources, -16, 1);
        func_ov017_021921fc(&currentLeader->obj3D_.position_, ((Struct_ov017_021b1564_4*)currentLeader)->targetFacing_ae_, 1);
        QueueZoneReload_ov017_0219bd1c(1, 0, 0, 0);
        ReloadFieldObjects_ov017_021a2fa0(gameResources);
        LoadFieldIcons_ov017_0219b624(gameResources);
        LoadCommonFieldResources_ov017_0219ba0c(gameResources, 0);
        Struct_ov017_021b1564_5* textureArena = (Struct_ov017_021b1564_5*)gameResources->unknown_2cc_;
        Struct_ov017_021b1564_8* messageWindow = GetMessageWindow_020421a0();
        ((TextureArena*)((TextureVRAMArea_0203d028*)textureArena->textureArena_5b0_))->Reset();
        ((TextureArena*)(textureArena->textureArena_5b0_))->Restore();
        InitMessageGlyphs_020432c4(messageWindow);
        ((TextureArena*)(textureArena->textureArena_5b0_))->Save();
        ++task->state_48_;
        return;
    } else if (task->state_48_ == 6) {
        FreeKrakPotTaskMemory_ov017_021b14ec(task);
        if (task->isOpenedFromRecordsMenu_49_) SetBrightness(gameResources, 0, 8);
        ++task->state_48_;
        return;
    } else if (task->state_48_ == 7) {
        int isReadyToFinish = 0;
        if (task->isOpenedFromRecordsMenu_49_) {
            if (!IsBrightnessTransitionActive(gameResources)) isReadyToFinish = 1;
        } else {
            UnlockAndSetMainBrightness(gameResources, 0, 15);
            isReadyToFinish = 1;
            if (!task->hasHostDisconnected_4a_) {
                int* npc = FindNPCById_0203df78(GetNPCManager_0203cf4c(), 100);
                void* npcData;
                if (npc) npcData = GetNPCData_02040528(npc);
                Struct_ov017_021b1564_6* talkTask = (Struct_ov017_021b1564_6*)gameResources->unknown_ptr_array_36fc[5];
                ResetTalkTask_ov017_021b8d1c(talkTask);
                talkTask->pNPCData_114_ = npcData;
                talkTask->scriptKey_124_ = 0xc4;
                talkTask->isStartSoundSkipped_139_ = 1;
                AppendToQueue_020469b4(queue, (QueueNode_0201bdac*)talkTask);
            }
        }
        if (!isReadyToFinish) return;
        GameObject* currentLeader = gameState->GetUnknownGameObject();
        if (currentLeader) EnablePlayerControl_020397c0(currentLeader);
        LoadFileTables_020a0c0c();
        task->isFinished_1_ = 1;
    }
}
