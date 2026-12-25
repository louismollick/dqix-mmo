#include <globaldefs.h>
#include <GameState/GameState.h>
#include <Filesystem/BackgroundLoader.h>
#include <World/Zone3D.h>
#include "World/Zone3DTypes.h"
#include "Resource/Brightness.h"
#include "Resource/MessageSystem.h"
#include "Graphics/TextureArena.h"

#if defined(jpn)
#define func_020a1df8 func_020a3b70
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
enum { Enum_ov017_021a1284_1253 = 0x4e1, Enum_ov017_021a1284_1276 = 0x4f8, Enum_ov017_021a1284_1588 = 0x56c, Enum_ov017_021a1284_1608 = 0x578, Enum_ov017_021a1284_716 = 0x27c, Enum_ov017_021a1284_14080 = 0x34f0, Enum_ov017_021a1284_1060 = 0x444, Enum_ov017_021a1284_95744 = 0x16c00, Enum_ov017_021a1284_336 = 0x144 };
#else
enum { Enum_ov017_021a1284_1253 = 0x4e5, Enum_ov017_021a1284_1276 = 0x4fc, Enum_ov017_021a1284_1588 = 0x634, Enum_ov017_021a1284_1608 = 0x648, Enum_ov017_021a1284_716 = 0x2cc, Enum_ov017_021a1284_14080 = 0x3700, Enum_ov017_021a1284_1060 = 0x424, Enum_ov017_021a1284_95744 = 0x17600, Enum_ov017_021a1284_336 = 0x150 };
#endif

struct TextureVRAMArea_0203d028;
struct Struct_02018300_3;
struct Struct_0203de2c_3;
struct EffectManager_02058564_2;
struct Party_02048150;
struct Struct_ov017_021a1284_7;
struct Struct_ov017_021a1284_8 {
    char unknown_0_[4];
    SafeAllocator* pZoneAllocator_4_;
    void* pTextureArena_8_;
    SafeAllocator* pFieldIconAllocator_c_;
    SafeAllocator* pMenuAllocator_10_;
    SafeAllocator* pTaskAllocator_14_;
    char unknown_18_[Enum_ov017_021a1284_1253 - 0x18];
    signed char mode_4e5_;
    signed char state_4e6_;
    char unknown_4e7_[0x15];
    int memberIndex_4fc_;
    char unknown_500_[Enum_ov017_021a1284_1588 - Enum_ov017_021a1284_1276 - 4];
    unsigned short unknown_634_;
};
struct Struct_ov017_021a1284 {
    char unknown_0_[1];
    unsigned char isFinished_1_;
    char unknown_2_[6];
    SafeAllocator allocator_8_;
    Struct_ov017_021a1284_8* pEquipMenu_1c_;
    unsigned char mode_20_;
    unsigned char memberIndex_21_;
    unsigned char step_22_;
};
struct Struct_ov017_021a1284_2 { char unknown_0_[0x5b0]; };
struct Struct_ov017_021a1284_3 {
    char unknown_0_[Enum_ov017_021a1284_716];
    Struct_ov017_021a1284_2 textureArena_2cc_;
    char messageTextureArena_87c_[1];
    char unknown_87d_[Enum_ov017_021a1284_14080 - Enum_ov017_021a1284_716 - 0x5b1];
    void** pModelLoadQueue_3700_;
};
struct Struct_ov017_021a1284_4 {
    char unknown_0_[Enum_ov017_021a1284_1060];
    int isLoadPending_424_;
    char unknown_428_[0x418];
    char questersRest_840_[1];
};
struct Struct_ov017_021a1284_5 {
    char unknown_0_[0xb0];
    unsigned short unknown_b0_;
    unsigned short unknown_b2_;
    unsigned short unknown_b4_;
    char unknown_b6_[Enum_ov017_021a1284_336 - 0xb6];
    void* pPartyMemberData_150_;
};
struct Struct_ov017_021a1284_6 { char unknown_0_[0x56b]; unsigned char npcCompanionKind_56b_0_ : 4; unsigned char unknown_56b_4_ : 4; };

struct NPCManager_0203dce4_2;
extern "C" NPCManager_0203dce4_2* GetNPCManager_0203cf4c();
extern "C" Zone3D* GetZone3D_02012fe4();
extern "C" EffectManager_02058564_2* GetEffectManager_02057924();
extern "C" int* func_0202ae18();
extern "C" GameResources* GetResources_0200fb8c(int*);
extern "C" void* GetMessageWindow_020421a0();
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3*, int);
void SetBrightness(GameResources*, int, int);
int IsBrightnessTransitionActive(GameResources*);
extern "C" int func_02039850(void*);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState*);
extern "C" void func_ov017_021a1178(GameResources*, int);
extern "C" void func_0203983c(unsigned char*, int);
extern "C" void ResetMessageWindow_02043204(char*);
extern "C" void SuspendNPCGraphics_0203d008(unsigned char*);
extern "C" void SaveNPCStates_0203e0a0(NPCManager_0203dce4_2*, unsigned short);
extern "C" void ReleaseFileTablesForSpace_020a0cc4(unsigned int);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion*, unsigned int);
extern "C" void LoadFileTables_020a0c0c();
extern "C" void UnloadZone_ov017_0219bf74();
extern "C" void UnloadFieldIcons_ov017_0219b938(GameResources*);
extern "C" int IsQuestersRestZone_020981e4(int, int);
extern "C" void UnloadFieldObjects_ov017_021a316c(GameResources*);
extern "C" void func_020a1df8(int);
extern "C" void PushSubOverlay_020a1ef0(int);
extern "C" void func_ov023_021e2dd8(Struct_ov017_021a1284_8*);
extern "C" void __clear(void*, unsigned int);
extern "C" int GetOwnPartyOrder_02011494(char*, void*);
extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState*, int);
extern "C" void func_ov023_021e31b0(Struct_ov017_021a1284_7*, unsigned char*, int);
extern "C" int IsLocalWirelessHostDisconnected_ov017_021959b4();
extern "C" void func_ov023_021e338c(char*);
extern "C" void UpdateEquipMenu_ov023_021e3030(Struct_ov017_021a1284_8*);
extern "C" void ReleaseEquipMenu_ov017_021a18c8(Struct_ov017_021a1284*);
extern "C" void LoadFieldIcons_ov017_0219b624(GameResources*);
extern "C" void ResumeNPCGraphics_0203d018(unsigned char*);
extern "C" void func_0203de2c(Struct_0203de2c_3*);
extern "C" void StageAllPartyMemberTextures_ov017_0218f79c(void*);
extern "C" void StageMonsterModelTemplateTextures_ov017_021a2840(GameResources*);
extern "C" void RestageEffectResourceTextures_02058564(EffectManager_02058564_2*);
extern "C" void SetMessageWindowTextureArena_02042b30(void*, void*);
extern "C" void InitMessageGlyphs_020432c4(void*);
extern "C" int QueuePartyMemberModelLoad_ov017_0218f5a4(GameResources*, int, int, int, int);
extern "C" int IsLocalWirelessOn_0202b7d8(int*);
extern "C" int IsInParty_02086ef0(Party_02048150*, int);
extern "C" void SendPartyMemberEquippedItems_ov017_021c3fb4(int, int);
extern "C" void SendPartyMemberBodyAppearance_ov017_021c4418(int, int);
extern "C" void LoadCommonFieldResources_ov017_0219ba0c(GameResources*, int);
extern "C" int IsQueueEmpty_02046b08(void**);
extern "C" void RefreshAllPartyMemberColors_020732a8();
extern "C" void QueueZoneReload_ov017_0219bd1c(int, int, int, int);
extern "C" unsigned char* GetFollowCamera_020100f8(char*);
extern "C" void ClearCameraFlags_020a28b0(unsigned char*, int);
extern "C" void EnablePlayerControl_020397c0(void*);
extern AllocatorUnion gMainHeap_02114e20;

// USA: UpdateEquipMenuTask_ov017_021a1284
extern "C" ARM void UpdateEquipMenuTask_ov017_021a1284(Struct_ov017_021a1284* task, void* queue) {
    GameState* gameState = GameState::GetInstance();
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    Zone3D* zone = GetZone3D_02012fe4();
    NPCManager_0203dce4_2* npcManager = GetNPCManager_0203cf4c();
    EffectManager_02058564_2* effectManager = GetEffectManager_02057924();
    int* wireless = func_0202ae18();
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    GameResources* resources = GetResources_0200fb8c((int*)gameState);
    void* messageWindow = GetMessageWindow_020421a0();
    DisablePlayerControl_020397cc((Struct_02018300_3*)currentLeader, 1);
    ((Struct_ov017_021a1284_5*)currentLeader)->unknown_b2_ = 0;
    if (task->step_22_ == 0) {
        SetBrightness(resources, -16, 15);
        task->step_22_ = 1;
    } else if (task->step_22_ == 1) {
        if (!IsBrightnessTransitionActive(resources)) task->step_22_ = 2;
    } else if (task->step_22_ == 2) {
        if (loader->GetNumQueuedTasks() > 0) return;
        if (func_02039850(currentLeader)) {
            currentLeader->obj3D_.unknown_2_ = -1;
            ((Struct_ov017_021a1284_5*)currentLeader)->unknown_b0_ = 0x324;
            ((Struct_ov017_021a1284_5*)currentLeader)->unknown_b4_ = 0x189;
            currentLeader->obj3D_.SetHeight(0x1800);
            currentLeader->obj3D_.SetRadius(0x1000);
            func_ov017_021a1178(resources, GetProtagonistObjectIndex_020100a8(gameState));
            func_0203983c((unsigned char*)currentLeader, 0);
        }
        unsigned char emptyText = 0;
#if defined(jpn)
        StartMessage_0204500c((MessageWindow_02021b84*)messageWindow, (char*)&emptyText, 0);
#else
        StartMessage_0204500c((MessageWindow_02021b84*)messageWindow, (char*)&emptyText, 0, 0xe3);
#endif
        ResetMessageWindow_02043204((char*)messageWindow);
        SuspendNPCGraphics_0203d008((unsigned char*)npcManager);
        SaveNPCStates_0203e0a0(npcManager, zone->currentZoneID_);
        SetFlags00(resources, 0x10);
        ReleaseFileTablesForSpace_020a0cc4(Enum_ov017_021a1284_95744);
        void* heapBlock = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, Enum_ov017_021a1284_95744);
        if (!heapBlock) {
            LoadFileTables_020a0c0c();
            task->step_22_ = 4;
            return;
        }
        task->allocator_8_.CreateTypeA(heapBlock, Enum_ov017_021a1284_95744);
        task->allocator_8_.Reset();
        UnloadZone_ov017_0219bf74();
        SafeAllocator* menuAllocator;
        SafeAllocator* zoneAllocator = &resources->allocator_array_38[0];
        Struct_ov017_021a1284_2* textureArena = &((Struct_ov017_021a1284_3*)resources)->textureArena_2cc_;
        zoneAllocator->Reset();
        ((TextureArena*)((TextureVRAMArea_0203d028*)textureArena))->Reset();
        UnloadFieldIcons_ov017_0219b938(resources);
        SafeAllocator* fieldIconAllocator = &resources->allocator_array_38[5];
        fieldIconAllocator->Reset();
        menuAllocator = zoneAllocator;
        if (((Struct_ov017_021a1284_4*)zone)->questersRest_840_ && IsQuestersRestZone_020981e4((int)((Struct_ov017_021a1284_4*)zone)->questersRest_840_, zone->currentZoneID_)) {
            UnloadFieldObjects_ov017_021a316c(resources);
            menuAllocator = &resources->allocator_array_38[7];
            menuAllocator->Reset();
        }
        func_020a1df8(5);
        PushSubOverlay_020a1ef0(1);
        task->pEquipMenu_1c_ = (Struct_ov017_021a1284_8*)menuAllocator->Allocate(Enum_ov017_021a1284_1608);
        task->pEquipMenu_1c_->mode_4e5_ = task->mode_20_;
        task->pEquipMenu_1c_->memberIndex_4fc_ = task->memberIndex_21_;
        func_ov023_021e2dd8(task->pEquipMenu_1c_);
        task->pEquipMenu_1c_->pZoneAllocator_4_ = zoneAllocator;
        task->pEquipMenu_1c_->pFieldIconAllocator_c_ = fieldIconAllocator;
        task->pEquipMenu_1c_->pMenuAllocator_10_ = menuAllocator;
        task->pEquipMenu_1c_->pTaskAllocator_14_ = &task->allocator_8_;
        task->pEquipMenu_1c_->pTextureArena_8_ = textureArena;
        task->pEquipMenu_1c_->unknown_634_ |= 0x2000;
        if (task->pEquipMenu_1c_->mode_4e5_ == 3) {
            unsigned char partyOrder[4];
            __clear(partyOrder, 4);
            unsigned char selectableMembers[4];
            unsigned char selectableCount = 0;
            for (int i = 0; i < 4; ++i) selectableMembers[i] = 0xff;
            int orderCount = GetOwnPartyOrder_02011494((char*)gameState, partyOrder);
            for (int i = 0; i < orderCount; ++i) {
                GameObject* partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(gameState, partyOrder[i]);
                if (!partyMemberBase) continue;
                Struct_ov017_021a1284_6* memberData = (Struct_ov017_021a1284_6*)((Struct_ov017_021a1284_5*)partyMemberBase)->pPartyMemberData_150_;
                int isNPCCompanion;
                if (memberData) isNPCCompanion = memberData->npcCompanionKind_56b_0_ ? 1 : 0;
                else isNPCCompanion = 0;
                if (!isNPCCompanion) selectableMembers[selectableCount++] = partyOrder[i];
            }
            func_ov023_021e31b0((Struct_ov017_021a1284_7*)task->pEquipMenu_1c_, selectableMembers, selectableCount);
        }
        task->step_22_ = 3;
    } else if (task->step_22_ == 3) {
        if (IsLocalWirelessHostDisconnected_ov017_021959b4()) func_ov023_021e338c((char*)task->pEquipMenu_1c_);
        UpdateEquipMenu_ov023_021e3030(task->pEquipMenu_1c_);
        if (task->pEquipMenu_1c_->state_4e6_ < 0) task->step_22_ = 4;
    } else if (task->step_22_ == 4) {
        ReleaseEquipMenu_ov017_021a18c8(task);
        UnloadFieldObjects_ov017_021a316c(resources);
        resources->allocator_array_38[7].Reset();
        LoadFieldIcons_ov017_0219b624(resources);
        ResumeNPCGraphics_0203d018((unsigned char*)npcManager);
        func_0203de2c((Struct_0203de2c_3*)npcManager);
        StageAllPartyMemberTextures_ov017_0218f79c(resources);
        StageMonsterModelTemplateTextures_ov017_021a2840(resources);
        RestageEffectResourceTextures_02058564(effectManager);
        SetMessageWindowTextureArena_02042b30(messageWindow, ((Struct_ov017_021a1284_3*)resources)->messageTextureArena_87c_);
        ((TextureArena*)((TextureVRAMArea_0203d028*)((Struct_ov017_021a1284_3*)resources)->messageTextureArena_87c_))->Reset();
        ((TextureArena*)(((Struct_ov017_021a1284_3*)resources)->messageTextureArena_87c_))->Restore();
        InitMessageGlyphs_020432c4(messageWindow);
        ((TextureArena*)(((Struct_ov017_021a1284_3*)resources)->messageTextureArena_87c_))->Save();
        Party_02048150* party = (Party_02048150*)GetParty_02010828(gameState);
        for (int i = 0; i < 4; ++i) {
            if (QueuePartyMemberModelLoad_ov017_0218f5a4(resources, i, 0, 0, 0) && IsLocalWirelessOn_0202b7d8(wireless) && IsInParty_02086ef0(party, i)) {
                SendPartyMemberEquippedItems_ov017_021c3fb4(i, 1);
                SendPartyMemberBodyAppearance_ov017_021c4418(i, -1);
            }
        }
        ClearFlags00(resources, 0x10);
        LoadCommonFieldResources_ov017_0219ba0c(resources, 0);
        task->step_22_ = 5;
    } else if (task->step_22_ == 5) {
        if (!IsQueueEmpty_02046b08(((Struct_ov017_021a1284_3*)resources)->pModelLoadQueue_3700_)) return;
        RefreshAllPartyMemberColors_020732a8();
        QueueZoneReload_ov017_0219bd1c(1, 0, 0, 0);
        if (zone->currentZoneID_ == 0x2710 || zone->currentZoneID_ == 0x2774) {
            ClearFlags04(resources, 0x601fe);
            SetFlags04(resources, 0x10004);
        } else ClearFlags04(resources, 0x601fe);
        task->step_22_ = 6;
    } else if (task->step_22_ == 6) {
        if (((Struct_ov017_021a1284_4*)GetZone3D_02012fe4())->isLoadPending_424_) return;
        ClearCameraFlags_020a28b0(GetFollowCamera_020100f8((char*)gameState), 3);
        task->step_22_ = 7;
    } else if (task->step_22_ == 7) {
        if (task->mode_20_ == 3) EnablePlayerControl_020397c0(currentLeader);
        task->isFinished_1_ = 1;
    }
}
