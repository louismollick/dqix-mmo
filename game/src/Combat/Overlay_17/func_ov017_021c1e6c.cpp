#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "std_library_functions.h"
#include "Resource/GameResources.h"
#include "Graphics/TextureArena.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
struct Struct_020d3c28 { char unknown_0_[0xa4]; };
#else
struct Struct_020d3c28 { char unknown_0_[0xb8]; };
#endif
struct Struct_02013fb4;
struct Struct_020d3d90;
struct TextureVRAMArea_0203d028;
struct Struct_02054664;
struct Struct_02059cfc_2;
struct Struct_02059cfc_3;
struct Struct_02033834;
struct Struct_02010604;
#if defined(jpn)
struct Struct_ov017_021c1e6c_7 { char unknown_0_[0xb]; unsigned char npcCompanionKind_10_0_:3, isPartyMember_10_3_:1, unknown_b_4_:4; unsigned char unknown_c_; char unknown_d_[0x13]; };
#else
struct Struct_ov017_021c1e6c_7 { char unknown_0_[0x10]; unsigned char npcCompanionKind_10_0_:3, isPartyMember_10_3_:1, unknown_10_4_:4; unsigned char chrModelNumber_11_; char unknown_12_[0x12]; };
#endif
struct Struct_01ff8b48_14 {
    char unknown_0_[0x56b]; unsigned char unknown_56b_0_:4, unknown_56b_4_:4;
    void inline_ov017_021c1e6c_2(int arg0) { unsigned char var0 = arg0; unknown_56b_0_ = var0; }
};
#if defined(jpn)
struct Struct_ov017_021c1e6c { GameObject gameObject_0_; char unknown_13c_[0x144 - 0x13c]; Struct_01ff8b48_14* pPartyMemberData_150_; char unknown_148_[0x1c4 - 0x154]; Struct_ov017_021c1e6c_7* pNPCCompanionRecord_1c4_; };
#else
struct Struct_ov017_021c1e6c { GameObject gameObject_0_; char unknown_13c_[0x150 - 0x13c]; Struct_01ff8b48_14* pPartyMemberData_150_; char unknown_154_[0x1c4 - 0x154]; Struct_ov017_021c1e6c_7* pNPCCompanionRecord_1c4_; };
#endif
struct Struct_ov017_021c1e6c_2 { char unknown_0_[0xf7d]; unsigned char npcCompanionKind_f7d_; };
#if defined(jpn)
struct Struct_ov017_021c1e6c_3 { char unknown_0_[0x7c88]; int companionFacing_7f5c_; Vector3i companionPosition_7f60_; };
#else
struct Struct_ov017_021c1e6c_3 { char unknown_0_[0x7f5c]; int companionFacing_7f5c_; Vector3i companionPosition_7f60_; };
#endif
#if defined(jpn)
struct Struct_ov017_021c1e6c_4 { char unknown_0_[0xc00]; };
#else
struct Struct_ov017_021c1e6c_4 { char unknown_0_[0x1000]; };
#endif
struct Struct_ov017_021c1e6c_5 {
#if defined(jpn)
    char unknown_0_[0x3c4]; Struct_ov017_021c1e6c_4 unknown_1d4_[2];
#else
    char unknown1_0_[0x1d4]; Struct_ov017_021c1e6c_4 unknown_1d4_[2];
#endif
    Struct_ov017_021c1e6c_4* inline_ov017_021c1e6c(int arg0) { return &unknown_1d4_[arg0]; }
};
struct Struct_ov017_021c1e6c_6 { char unknown_0_; unsigned char isFinished_1_; char unknown_2_[6]; short loadTaskId_8_; unsigned char step_a_, npcCompanionKind_b_; };
extern "C" unsigned short* GetZone3D_02012fe4();
extern "C" void ClearNPCCompanionTable_020d3c08(char*);
extern "C" void func_020d3c84(Struct_020d3c28*, Struct_02013fb4*, int);
extern "C" Struct_ov017_021c1e6c_7* func_020d3d90(Struct_020d3d90*, int);
extern "C" void CreatePartyMemberObject_ov017_0218f064(GameResources*, int, int, int, int);
extern "C" unsigned char func_ov017_02191764(int, int);
extern "C" void* func_0202ae18();
extern "C" int IsNotLocalWirelessGuest_0202c508(void*);
extern "C" void InitPartyMemberData_02082828(void*);
extern "C" void func_02054664(Struct_02054664*);
extern "C" void AttachPartyMemberData_02053c4c(char*, char*);
extern "C" void SetGameObjectByIndex_0200fd38(GameState*, int, GameObject*);
extern "C" GameObject* GetCompanionByIndex_0200ff58(GameState*, int);
extern "C" void SetLeaderObjectIndex_020546a0(void*, int);
extern "C" void SetFollowerIndex_020546b4(void*, int);
extern "C" void SetObject3DPositionFromVector_02059f38(Struct_02059cfc_2*, Struct_02059cfc_3*);
extern "C" void SetFacingInstantly_02033874(Struct_02033834*, int);
extern "C" void ApplyNPCCompanionRecord_ov017_02191508(int, Struct_ov017_021c1e6c_7*);
extern "C" void ApplyPlayerControlRequest_02039830(void*);
extern "C" void RebuildFieldPartyOrder_ov017_02191108(GameResources*, int, int, int, int);
extern "C" void RebuildPartyOrders_ov017_02191234(GameResources*);
extern "C" int IsLocalWirelessGuest_0202c540(void*);
extern "C" void LinkPartyFollowers_ov017_021907dc(int, int, int, int, int);
extern "C" void SetMotion_02033b88(Struct_02010604*, int);
extern "C" void ClearFadeInOnMove_02039d58(unsigned char*);
extern "C" int IsFadeInOnMove_02039d68(unsigned char*);
extern "C" void SetFadeInOnMove_02039d48(unsigned char*);
#if defined(jpn)
extern char gNPCCompanionTablePath_ov017_jpn_021d87c4[], gCompanionModelPathFormat_ov017_jpn_021d87d8[];
#else
extern char gNPCCompanionTablePath_ov017_021d7f2c[], gNPCCompanionTableFileName_ov017_021d7f40[], gCompanionModelPathFormat_ov017_021d7f50[];
#endif

// USA: UpdateNPCCompanionLoadTask_ov017_021c1e6c
extern "C" ARM void UpdateNPCCompanionLoadTask_ov017_021c1e6c(Struct_ov017_021c1e6c_6* task) {
    GameState* gameState = GameState::GetInstance();
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    GameResources* gameResources = GetGameResources();
    unsigned short* zone = GetZone3D_02012fe4();
    if (task->step_a_ == 0) {
#if defined(jpn)
        task->loadTaskId_8_ = loader->QueueLoadFile(gNPCCompanionTablePath_ov017_jpn_021d87c4, 0);
#else
        task->loadTaskId_8_ = loader->QueueLoadFileInGP2(gNPCCompanionTablePath_ov017_021d7f2c, gNPCCompanionTableFileName_ov017_021d7f40, 0);
#endif
        task->step_a_ = 1;
    } else if (task->step_a_ == 1) {
        if (!loader->GetTaskStatus(task->loadTaskId_8_)) return;
        Struct_ov017_021c1e6c_7* companionRecord = 0;
        if (loader->GetDetailedTaskStatus(task->loadTaskId_8_) == 2) {
            void* tableFileData;
            unsigned int tableFileSize;
            loader->GetLoadedFileByID(task->loadTaskId_8_, &tableFileData, &tableFileSize);
            if (tableFileData) {
                Struct_020d3c28 companionTable;
                ClearNPCCompanionTable_020d3c08((char*)&companionTable);
                func_020d3c84(&companionTable, (Struct_02013fb4*)tableFileData, tableFileSize);
                companionRecord = func_020d3d90((Struct_020d3d90*)&companionTable, task->npcCompanionKind_b_);
            }
        }
        loader->RemoveTask(task->loadTaskId_8_);
        task->loadTaskId_8_ = -1;
        if (!companionRecord) { task->isFinished_1_ = 1; return; }
        int companionIndex;
        unsigned char followerIndex;
        if (companionRecord->isPartyMember_10_3_) {
            int npcCompanionKind = companionRecord->npcCompanionKind_10_0_;
            companionIndex = 3;
            CreatePartyMemberObject_ov017_0218f064(gameResources, companionIndex, 4, 1, npcCompanionKind);
            followerIndex = func_ov017_02191764(companionIndex, 0);
            task->isFinished_1_ = 1;
        } else {
            if (IsNotLocalWirelessGuest_0202c508(func_0202ae18())) ((Struct_ov017_021c1e6c_2*)GetParty_02010828(gameState))->npcCompanionKind_f7d_ = task->npcCompanionKind_b_;
            companionIndex = 0xce;
            followerIndex = 4;
            Struct_ov017_021c1e6c_4* textureArena = ((Struct_ov017_021c1e6c_5*)gameResources)->inline_ov017_021c1e6c(1);
            gameResources->allocator_11c0.Reset();
            ((TextureArena*)((TextureVRAMArea_0203d028*)textureArena))->Reset();
            Struct_ov017_021c1e6c_7* companionRecordCopy = (Struct_ov017_021c1e6c_7*)gameResources->allocator_11c0.Allocate(sizeof(Struct_ov017_021c1e6c_7));
            if (!companionRecordCopy) goto configureCombatant;
            memcpy(companionRecordCopy, companionRecord, sizeof(Struct_ov017_021c1e6c_7));
#if defined(jpn)
            void* memberData = gameResources->allocator_11c0.Allocate(0x8cc);
#else
            void* memberData = gameResources->allocator_11c0.Allocate(0x964);
#endif
            if (!memberData) goto configureCombatant;
            InitPartyMemberData_02082828(memberData);
#if defined(jpn)
            Struct_ov017_021c1e6c* npcCompanion = (Struct_ov017_021c1e6c*)gameResources->allocator_11c0.Allocate(0x2c8);
#else
            Struct_ov017_021c1e6c* npcCompanion = (Struct_ov017_021c1e6c*)gameResources->allocator_11c0.Allocate(0x2d4);
#endif
            if (!npcCompanion) goto configureCombatant;
            func_02054664((Struct_02054664*)npcCompanion);
            AttachPartyMemberData_02053c4c((char*)npcCompanion, (char*)memberData);
            unsigned char npcCompanionKind = companionRecordCopy->npcCompanionKind_10_0_;
            if (npcCompanion->pPartyMemberData_150_) npcCompanion->pPartyMemberData_150_->inline_ov017_021c1e6c_2(npcCompanionKind);
            npcCompanion->pNPCCompanionRecord_1c4_ = companionRecordCopy;
            SetGameObjectByIndex_0200fd38(gameState, 0xce, &npcCompanion->gameObject_0_);
            char chrPath[0x50];
#if defined(jpn)
            sprintf(chrPath, gCompanionModelPathFormat_ov017_jpn_021d87d8, companionRecord->unknown_c_);
#else
            sprintf(chrPath, gCompanionModelPathFormat_ov017_021d7f50, companionRecord->chrModelNumber_11_);
#endif
            task->loadTaskId_8_ = loader->QueueLoadFile(chrPath, &gameResources->allocator_11c0);
            task->step_a_ = 2;
        }
configureCombatant:
        GameObject* companion = GetCompanionByIndex_0200ff58(gameState, companionIndex);
        if (companion) {
            SetLeaderObjectIndex_020546a0(companion, 0);
            SetFollowerIndex_020546b4(companion, followerIndex);
            companion->obj3D_.SetField06(*zone);
            if (gameState->GetUnknownGameObject()) {
                SetObject3DPositionFromVector_02059f38((Struct_02059cfc_2*)companion, (Struct_02059cfc_3*)&((Struct_ov017_021c1e6c_3*)gameState)->companionPosition_7f60_);
                SetFacingInstantly_02033874((Struct_02033834*)companion, ((Struct_ov017_021c1e6c_3*)gameState)->companionFacing_7f5c_);
            }
            if (companionRecord->isPartyMember_10_3_) ApplyNPCCompanionRecord_ov017_02191508(companionIndex, companionRecord);
            GameObject* currentLeader = gameState->GetUnknownGameObject();
            if (currentLeader) ApplyPlayerControlRequest_02039830(currentLeader);
            RebuildFieldPartyOrder_ov017_02191108(gameResources, 1, 1, 1, 1);
            RebuildPartyOrders_ov017_02191234(gameResources);
            if (IsLocalWirelessGuest_0202c540(func_0202ae18())) LinkPartyFollowers_ov017_021907dc((int)gameResources, 0, 1, 1, 1);
        } else task->isFinished_1_ = 1;
    } else if (task->step_a_ == 2) {
        if (!loader->GetTaskStatus(task->loadTaskId_8_)) return;
        if (loader->GetDetailedTaskStatus(task->loadTaskId_8_) == 2) {
            void* chrFileData;
            unsigned int chrFileSize;
            loader->GetLoadedFileByID(task->loadTaskId_8_, &chrFileData, &chrFileSize);
            if (chrFileData) {
                ObjectArchiveLoadInfo loadInfo;
                loadInfo.allocator = &gameResources->allocator_11c0;
                loadInfo.unk_0 = 0;
                loadInfo.unk_10 = 0; loadInfo.unk_14 = 0; loadInfo.unk_18 = 0; loadInfo.packageID = 0;
                loadInfo.fileData = chrFileData;
                loadInfo.unk_8 = chrFileSize;
                char* modelTextureArena = gameResources->unknown_11d4_;
                GameObject* npcCompanion = GetCompanionByIndex_0200ff58(gameState, 0xce);
                if (npcCompanion) {
                    ((TextureArena*)(modelTextureArena))->Restore();
                    npcCompanion->obj3D_.LoadFromCCHROrCMOTArchive(&loadInfo, 0);
                    ((TextureArena*)(modelTextureArena))->Save();
                    npcCompanion->obj3D_.SetScale(0x10a, 0x10a, 0x10a);
                    SetLeaderObjectIndex_020546a0(npcCompanion, 0);
                    SetMotion_02033b88((Struct_02010604*)npcCompanion, 0);
                    ClearFadeInOnMove_02039d58((unsigned char*)npcCompanion);
                    for (int i = 0; i < 4; i++) {
                        GameObject* companion = GetCompanionByIndex_0200ff58(gameState, i);
                        if (companion && IsFadeInOnMove_02039d68((unsigned char*)companion)) SetFadeInOnMove_02039d48((unsigned char*)npcCompanion);
                    }
                    GameObject* firstMember = gameState->GetGameObjectByIndex(0);
                    if (firstMember) {
                        SetObject3DPositionFromVector_02059f38((Struct_02059cfc_2*)npcCompanion, (Struct_02059cfc_3*)&((Struct_ov017_021c1e6c_3*)gameState)->companionPosition_7f60_);
                        SetFacingInstantly_02033874((Struct_02033834*)npcCompanion, ((Struct_ov017_021c1e6c_3*)gameState)->companionFacing_7f5c_);
                        npcCompanion->obj3D_.SetField06(firstMember->obj3D_.GetField06());
                    }
                }
            }
        }
        loader->RemoveTask(task->loadTaskId_8_);
        task->loadTaskId_8_ = -1;
        task->isFinished_1_ = 1;
    }
}
