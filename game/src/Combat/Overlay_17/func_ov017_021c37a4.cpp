#include <globaldefs.h>
#include "GameState/GameState.h"
#include "std_library_functions.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif


struct Struct_ov017_021c37a4_6 {
    char unknown_0_[0x100d];
    unsigned char playerCount_100d_;
    char unknown_100e_[0x1029 - 0x100e];
    unsigned char unknown_1029_;
};

struct Struct_ov017_021c37a4_7 {
    unsigned int statusFlags_0_;
    unsigned short currHP_4_;
};

struct Struct_ov017_021c37a4_8 {
    char unknown_0_[0x130];
    Struct_ov017_021c37a4_7* pStatus_130_;
    char* pBaseStats_134_;
#if defined(jpn)
    char unknown_138_[0x180 - 0x138];
#else
    char unknown1_138_[0x18c - 0x138];
#endif
    unsigned int flags_18c_;
};

struct Struct_ov017_021c37a4_9 {
    unsigned char unknown_0_[6];
    signed char senderId_6_;
    unsigned char isReceivingRecord_7_;
    unsigned char byteOffset_8_;
    signed char recordIndex_9_;
};

struct Struct_ov017_021c37a4_10 {
#if defined(jpn)
    char unknown_0_[0x5a6c];
#else
    char unknown1_0_[0x5ccc];
#endif
    unsigned int requestFlags_5ccc_;
#if defined(jpn)
    char unknown_5a70_[0x7280 - 0x5a70];
#else
    char unknown_5cd0_[0x74c0 - 0x5cd0];
#endif
    Struct_ov017_021c37a4_9 receiveSlots_74c0_[3];
    char unknown_74de_[0x7e74 - 0x74de];
    int savedReturnZoneId_7e74_;
};

struct Struct_ov017_021c37a4 {
    char unknown_0_[0xf78];
    unsigned char memberObjectIndices_f78_[4];
    unsigned char memberCount_f7c_;
    char unknown_f7d_[0x2c94 - 0xf7d];
    int returnZoneId_2c94_;
};

struct Struct_ov017_021c37a4_2 {
    unsigned char fromObjectIndex_0_;
    unsigned char toObjectIndex_1_;
};

struct Struct_ov017_021c37a4_3 {
#if defined(jpn)
    char unknown_0_[0x1b64];
#else
    char unknown1_0_[0x64];
#endif
    unsigned short unknown_64_;
};

struct Struct_ov017_021c37a4_4 {
#if defined(jpn)
    char unknown_0_[0x860];
#else
    char unknown1_0_[0x2340];
#endif
    Struct_ov017_021c37a4_3 unknown_2340_;
#if defined(jpn)
    char unknown_23c6_[0x2860 - 0x23c6];
#else
    char unknown_23a6_[0x2820 - 0x23a6];
#endif
    unsigned char isVisitedMarkingSuppressed_2820_;
    Struct_ov017_021c37a4_3* inline_ov017_021c37a4() { return &unknown_2340_; }};

struct Struct_02109bf4_11 {
    char unknown_0_[0xc8];
    unsigned char musicFlags_c8_;
};

struct Struct_ov017_021c37a4_5 {
#if defined(jpn)
    char unknown_0_[0x1790];
#else
    char unknown1_0_[0x1962];
#endif
    unsigned char isDisplayWindowEnabled_1962_;
};

struct Struct_02039d84;
struct FlagManager_0205faf4_13;
struct Struct_0206e2a0;
struct Struct_02061c04_7;
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
struct Struct_020e3004;
struct Struct_020e358c;
struct EventSyncEntry_020e3814;
struct MusicManager_02109bf4_4;
struct Struct_02109bf4_3;
struct GlobalFlags_02038598_4;

extern "C" void* func_0202ae18(void);
extern "C" void* func_0202ae24(void);
extern "C" void* GetWirelessLockTable_020e2ff8(void);
extern "C" void* GetJoinLock_020e3580(void);
extern "C" void* GetEventSyncTable_020e3808(void);
extern "C" void* func_020d6c00(void);
extern "C" int IsLocalWirelessGuest_0202c540(void* wireless);
extern "C" int GetLocalWirelessState_0202ba00(int* wireless);
extern "C" void AddElapsedPlayTime_020ac4f8(int isMultiplayerTimeIncluded);
extern "C" void __clear(void* arg0, int arg1);
extern "C" void ClearPitfallZoneIdAndPositions_02012084(unsigned char* gameState);
extern "C" void func_02011af0(void* arg0);
extern "C" void RemoveFromQueue_02046a8c(void* queue, void* node);
extern "C" void func_020d84e0(void);
extern "C" void StopLocalWireless_0202b0f4(void* wireless);
extern "C" void ResetLocalWirelessPacketQueue_0205e22c(void* packetQueue);
extern "C" unsigned char GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" int IsOnLadder_02039d7c(char* object);
extern "C" void StopLadderAction_02039d84(Struct_02039d84* object);
extern "C" GameObject* GetCompanionByIndex_0200ff58(GameState* gameState, int index);
extern "C" int GetLeaderObjectIndex_020546a8(void* companion);
extern "C" void RemovePartyMember_ov017_02190264(void* gameResources, int memberIndex);
extern "C" void func_ov017_021c32b0(Struct_ov017_021c37a4_2* arg0, int arg1);
extern "C" void UpdateLocalWirelessPlayerCount_0202c288(void* wireless);
extern "C" void SetProtagonistObjectIndex_020100a0(GameState* gameState, int protagonistObjectIndex);
extern "C" void AddJoiningPattyMembers_020dcd40(void);
extern "C" void LoadPartyMemberColors_020dc7e8(int destination, int partyMemberIndex);
extern "C" void RebuildPartyOrders_ov017_02191234(void* gameResources);
extern "C" void RebuildFieldPartyOrder_ov017_02191108(void* gameResources, int resumeFollowing, int updatePlayerControl, int clearFollowTrails, int recomputeCameraOffset);
extern "C" void SetLeaderObjectIndex_020546a0(void* companion, int leaderObjectIndex);
extern "C" void SetFollowedObjectIndex_02039858(unsigned char* object, int index);
extern "C" void ResetFollowTrail_02039d24(unsigned char* object);
extern "C" void* GetFollowCamera_020100f8(char* gameState);
extern "C" void SetCameraTargetObjectIndex_020a2770(void* camera, short targetObjectIndex);
extern "C" void* func_0205ec34(void);
extern "C" int IsQuestUnlocked_0206e2dc(FlagManager_0205faf4_13* flagManager, int questId);
extern "C" void RestoreStateFromSave_020abd20(int arg0);
extern "C" void UnlockQuest_0206e2a0(Struct_0206e2a0* flagManager, int questId);
extern "C" void func_020d9ae8(Struct_02061c04_7* arg0, int arg1);
extern "C" void func_020d9dc4(char* arg0, char* arg1);
extern "C" void AppendToQueue_020469b4(Queue_0201bdac_2* queue, QueueNode_0201bdac* node);
extern "C" void RemoveItemFromBagsOrHeldItems_02086d88(unsigned char* party, int itemId);
extern "C" void func_ov017_0218d500(void* arg0);
extern "C" void StopFollowingTreasureMap_020116c8(void* gameState);
extern "C" void RevivePartyMember_02048150(void* gameObject, int hp, int isPartyOrderRebuildAllowed);
extern "C" void SetCombatantAppearanceFlags_ov017_02191aac(void* gameResources, int isSet, int combatantIndex, unsigned char flags);
extern "C" void VectorizedMemset(void* arg0, int arg1, int arg2);
extern "C" char* GetNoticeQueue_020936f8(void);
extern "C" void ClearNoticeQueue_02093a14(char* noticeQueue);
extern "C" Struct_ov017_021c37a4_4* GetZone3D_02012fe4(void);
extern "C" void ClearJoinRecord_ov017_02195748(unsigned char* gameResources);
extern "C" void ResetFollowCameraAngle_020a2718(char* camera);
extern "C" void func_020e3004(Struct_020e3004* arg0);
extern "C" void func_020e358c(Struct_020e358c* arg0);
extern "C" void ResetEventSyncTable_020e3814(EventSyncEntry_020e3814* entry);
extern "C" int GetMusicVolume_0209c3ac(char* manager);
extern "C" void SetMusicVolume_0209c2e0(void* manager, int volume, int fadeDuration);
extern "C" void StopMusic_0209c678(MusicManager_02109bf4_4* manager, int fadeDuration);
extern "C" void UpdateSound_020bbd9c(void);
extern "C" int func_0209c6bc(void* arg0);
extern "C" void ResetMusic_0209c20c(Struct_02109bf4_3* manager);
extern "C" void ClearGlobalFlags_020466f4(GlobalFlags_02038598_4* globalFlags, unsigned int mask);
extern "C" Struct_ov017_021c37a4_5* GetMessageWindow_020421a0(void);

extern Struct_02109bf4_11 gMusicManager_02109bf4;

// USA: EndLocalWirelessSession_ov017_021c37a4
extern "C" ARM void EndLocalWirelessSession_ov017_021c37a4(void) {
    GameState* gameState = GameState::GetInstance();
    Struct_ov017_021c37a4_10* gameStateView = (Struct_ov017_021c37a4_10*)gameState;
    Struct_ov017_021c37a4_6* wireless = (Struct_ov017_021c37a4_6*)func_0202ae18();
    GameResources* gameResources = GetGameResources();
    void* packetQueue = func_0202ae24();
    void* lockTable = GetWirelessLockTable_020e2ff8();
    void* joinLock = GetJoinLock_020e3580();
    void* eventSyncTable = GetEventSyncTable_020e3808();
    void* globalFlags = func_020d6c00();
    int isGuest = IsLocalWirelessGuest_0202c540(wireless);
    int wirelessState = GetLocalWirelessState_0202ba00((int*)wireless);
    int playerCount = wireless->playerCount_100d_;
#if defined(jpn)
    char nameBuffer[0xb];
#else
    char nameBuffer[0x30];
#endif
    unsigned char questBits[0x1a];
    Struct_ov017_021c37a4_2 protagonistObjectMove;
    Struct_ov017_021c37a4_2 emptySlotObjectMove;

    if ((wirelessState == 5 && playerCount > 1) || wirelessState == 6) {
        AddElapsedPlayTime_020ac4f8(1);
    }

#if !defined(jpn)
    __clear(nameBuffer, 0x30);
#endif
    if (isGuest) {
#if defined(jpn)
        Struct_ov017_021c37a4_8* firstPartyMember = (Struct_ov017_021c37a4_8*)gameState->GetPartyMemberByIndex(0);
        memset(nameBuffer, 0, sizeof(nameBuffer));
        char* baseStats = firstPartyMember->pBaseStats_134_;
#else
        char* baseStats = ((Struct_ov017_021c37a4_8*)gameState->GetPartyMemberByIndex(0))->pBaseStats_134_;
#endif
        memcpy(nameBuffer, baseStats, strlen(baseStats));
        ClearPitfallZoneIdAndPositions_02012084((unsigned char*)gameState);
        func_02011af0(gameState);
        RemoveFromQueue_02046a8c(gameResources->unknown_ptr_array_36fc[0], gameResources->unknown_ptr_array_3afc[0x14]);
    }

    SetFlags00(gameResources, 2);
    func_020d84e0();
    StopLocalWireless_0202b0f4(wireless);
    ResetLocalWirelessPacketQueue_0205e22c(packetQueue);
#if !defined(jpn)
    wireless->unknown_1029_ &= ~0x10;
#endif

    for (int i = 0; i < 4; i++) {
        if (i == GetProtagonistObjectIndex_020100a8(gameState)) {
            GameObject* object = gameState->GetPartyMemberByIndex(i);
            if (isGuest && object && IsOnLadder_02039d7c((char*)object)) {
                StopLadderAction_02039d84((Struct_02039d84*)object);
            }
        } else {
            GameObject* companion = GetCompanionByIndex_0200ff58(gameState, i);
            if (companion && GetLeaderObjectIndex_020546a8(companion) == GetProtagonistObjectIndex_020100a8(gameState)) {
                continue;
            }
            RemovePartyMember_ov017_02190264(gameResources, i);
        }
    }

    protagonistObjectMove.fromObjectIndex_0_ = GetProtagonistObjectIndex_020100a8(gameState);
    protagonistObjectMove.toObjectIndex_1_ = 0;
    if (protagonistObjectMove.fromObjectIndex_0_ != protagonistObjectMove.toObjectIndex_1_) {
        func_ov017_021c32b0(&protagonistObjectMove, 1);
    }

    for (int i = 3; i >= 0; i--) {
        GameObject* object = gameState->GetGameObjectByIndex(i);
        if (object && (object->obj3D_.unknown_0_ & 0x1000)) {
            int emptyIndex = -1;
            for (int j = 3; i < j; j--) {
                if (gameState->GetGameObjectByIndex(j) == NULL) {
                    emptyIndex = j;
                    break;
                }
            }
            if (emptyIndex != -1) {
                emptySlotObjectMove.fromObjectIndex_0_ = i;
                emptySlotObjectMove.toObjectIndex_1_ = emptyIndex;
                if (emptySlotObjectMove.fromObjectIndex_0_ != emptySlotObjectMove.toObjectIndex_1_) {
                    func_ov017_021c32b0(&emptySlotObjectMove, 1);
                }
            }
        }
    }

    UpdateLocalWirelessPlayerCount_0202c288(wireless);
    SetProtagonistObjectIndex_020100a0(gameState, 0);
    if (isGuest) {
        AddJoiningPattyMembers_020dcd40();
        LoadPartyMemberColors_020dc7e8(6, -1);
        LoadPartyMemberColors_020dc7e8(7, -1);
        RebuildPartyOrders_ov017_02191234(gameResources);
        RebuildFieldPartyOrder_ov017_02191108(gameResources, 1, 1, 1, 1);
    }

    for (int i = 0; i < 4; i++) {
        GameObject* companion = GetCompanionByIndex_0200ff58(gameState, i);
        if (companion) {
            SetLeaderObjectIndex_020546a0(companion, GetProtagonistObjectIndex_020100a8(gameState));
            SetFollowedObjectIndex_02039858((unsigned char*)companion, GetProtagonistObjectIndex_020100a8(gameState));
            ResetFollowTrail_02039d24((unsigned char*)companion);
        }
    }

    void* camera = GetFollowCamera_020100f8((char*)gameState);
    if (camera) {
        SetCameraTargetObjectIndex_020a2770(camera, 0);
    }
    RebuildFieldPartyOrder_ov017_02191108(gameResources, 1, 0, 1, 1);
    RebuildPartyOrders_ov017_02191234(gameResources);
    gameStateView->requestFlags_5ccc_ |= 2;

    Struct_ov017_021c37a4* party = (Struct_ov017_021c37a4*)GetParty_02010828(gameState);
    if (isGuest) {
        void* flagManager = func_0205ec34();
        memset(questBits, 0, 0x1a);
        unsigned char* questByte = questBits;
        unsigned char bitIndex = 0;
        for (int i = 0; i < 0xcc; i++) {
            if (IsQuestUnlocked_0206e2dc((FlagManager_0205faf4_13*)flagManager, i)) {
                *questByte |= 1 << bitIndex;
            }
            bitIndex++;
            if (bitIndex == 8) {
                questByte++;
                bitIndex = 0;
            }
        }
        RestoreStateFromSave_020abd20(0);
        party->returnZoneId_2c94_ = gameStateView->savedReturnZoneId_7e74_;

        bitIndex = 0;
        questByte = questBits;
        bool hasNewQuest = false;
        for (int i = 0; i < 0xcc; i++) {
            if (*questByte & (1 << bitIndex)) {
                if (!IsQuestUnlocked_0206e2dc((FlagManager_0205faf4_13*)flagManager, i)) {
                    hasNewQuest = true;
                }
                UnlockQuest_0206e2a0((Struct_0206e2a0*)flagManager, i);
            }
            bitIndex++;
            if (bitIndex == 8) {
                questByte++;
                bitIndex = 0;
            }
        }
        if (hasNewQuest) {
            void* queue;
            void* node = gameResources->unknown_ptr_array_3afc[0x31];
            queue = gameResources->unknown_ptr_array_36fc[0];
            func_020d9ae8((Struct_02061c04_7*)node, 0);
            func_020d9dc4((char*)node, nameBuffer);
            AppendToQueue_020469b4((Queue_0201bdac_2*)queue, (QueueNode_0201bdac*)node);
        }
    }

    RemoveItemFromBagsOrHeldItems_02086d88((unsigned char*)party, 0x5612);
    func_ov017_0218d500(gameResources);
    if (isGuest) {
        StopFollowingTreasureMap_020116c8(gameState);
    }

    Struct_ov017_021c37a4_8* gameObject = (Struct_ov017_021c37a4_8*)gameState->GetPartyMemberByIndex(0);
    if (gameObject && (gameObject->pStatus_130_->statusFlags_0_ & 1)) {
        RevivePartyMember_02048150(gameObject, 0, 1);
        gameObject->pStatus_130_->currHP_4_ = 1;
        gameObject->flags_18c_ &= ~1;
    }

    Struct_ov017_021c37a4* partyForMemberLoop = (Struct_ov017_021c37a4*)GetParty_02010828(gameState);
    for (int i = 0; i < partyForMemberLoop->memberCount_f7c_; i++) {
        unsigned char combatantIndex = partyForMemberLoop->memberObjectIndices_f78_[i];
        if (GetPartyMemberBaseByIndex_0200ff1c(gameState, combatantIndex)) {
            SetCombatantAppearanceFlags_ov017_02191aac(gameResources, 0, combatantIndex, 2);
        }
    }

    Struct_ov017_021c37a4_9* entry = gameStateView->receiveSlots_74c0_;
    for (int i = 0; i < 3; i++, entry++) {
        VectorizedMemset(entry, 0, 6);
        entry->senderId_6_ = -1;
        entry->isReceivingRecord_7_ = 0;
        entry->byteOffset_8_ = 0;
        entry->recordIndex_9_ = -1;
    }

    ClearNoticeQueue_02093a14(GetNoticeQueue_020936f8());
    Struct_ov017_021c37a4_4* zone = GetZone3D_02012fe4();
    Struct_ov017_021c37a4_3* var44 = zone->inline_ov017_021c37a4();
    var44->unknown_64_ = 0;
    gameResources->unknown_42e2_ = 0;
    ClearJoinRecord_ov017_02195748((unsigned char*)gameResources);
    ResetFollowCameraAngle_020a2718((char*)camera);
    func_020e3004((Struct_020e3004*)lockTable);
    func_020e358c((Struct_020e358c*)joinLock);
    ResetEventSyncTable_020e3814((EventSyncEntry_020e3814*)eventSyncTable);
    zone->isVisitedMarkingSuppressed_2820_ = 1;

    if (GetMusicVolume_0209c3ac((char*)&gMusicManager_02109bf4) != 0x7f) {
        SetMusicVolume_0209c2e0(&gMusicManager_02109bf4, 0x7f, 0);
        StopMusic_0209c678((MusicManager_02109bf4_4*)&gMusicManager_02109bf4, 0);
        UpdateSound_020bbd9c();
    }
    gMusicManager_02109bf4.musicFlags_c8_ &= ~4;
    if (!func_0209c6bc(&gMusicManager_02109bf4)) {
        ResetMusic_0209c20c((Struct_02109bf4_3*)&gMusicManager_02109bf4);
    }
    ClearGlobalFlags_020466f4((GlobalFlags_02038598_4*)globalFlags, 0x800);
    GetMessageWindow_020421a0()->isDisplayWindowEnabled_1962_ = 0;
}
