#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_ov017_021b8478 func_ov017_021b8988
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void __clear(void* arg0, int arg1);
extern "C" int GetObjectZeroAndCompanionIndices_02010038(GameState* gameState, unsigned char* outMemberObjectIndices);
struct PartyMember_02053f7c_3;
extern "C" void SetPartyMemberBattleId_02053f7c(PartyMember_02053f7c_3*, unsigned short, int);
extern "C" void* func_0202ae18(void);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
extern "C" void SendDayTimer_ov017_021cdaa0(void);
extern "C" int func_ov017_021c5bf8(int arg0, int arg1);
extern "C" void func_ov017_021c5e28(int, int);
extern "C" void func_ov017_021c5a8c(int arg0, int arg1);
extern "C" int func_ov017_021c5a1c(int arg0);
extern "C" void* GetBattleJoinTable_0207d78c(void);
extern "C" int SetBattleJoinDecision_0207d7f4(void* battleJoinTable, unsigned short battleId, int memberIndex, int isJoining,
                             signed char ownerObjectIndex, unsigned short battleZoneId, unsigned char surpriseSide);
extern "C" int TryJoinFieldBattle_ov017_021c5c5c(int protagonistObjectIndex, int battleId, int requestProtagonistObjectIndex);
extern "C" void func_ov017_021c5b44(unsigned char arg0, int arg1, unsigned int arg2, unsigned char arg3, unsigned char arg4);
extern "C" void StartJoinedBattle_0207dcf0(unsigned short battleId);
extern "C" GameObject* FindFieldMonsterById_ov017_021a278c(void* gameResources, int fieldMonsterId);
extern "C" void SetFieldMonsterState_02076ccc(void* monster, int state);
struct Struct_ov017_021c530c;
extern "C" Struct_ov017_021c530c* func_ov017_021b8478(void* arg0);
extern "C" int IsQueueEmpty_02046b08(void** queue);
struct Struct_ov017_021c530c_2 { unsigned short battleId_0_; unsigned short battleZoneId_2_; unsigned char isJoined_4_; unsigned char isScriptedBattle_5_; unsigned char isShipEncounter_6_; };
extern "C" void func_ov017_021c5f00(Struct_ov017_021c530c_2* arg0);
struct Queue_02046b38;
struct QueueNode_02046b38_2;
extern "C" int IsNodeInQueue_02046b38(struct Queue_02046b38* queue, struct QueueNode_02046b38_2* node);
extern "C" void ResetBattleManager_ov017_021b6f18(void* battleManager);
extern "C" void func_ov017_02196c08(unsigned char* arg0);
extern "C" bool SetTreasureMapBossFlags_ov017_021b6e70(void* request, int monsterIndex);
extern "C" void ApplyBattleRequest_ov017_021b7104(void* battleManager, void* request);
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
extern "C" void AppendToQueue_020469b4(struct Queue_0201bdac_2* queue, struct QueueNode_0201bdac* node);
extern "C" void func_ov017_021a7a74(void* arg0, void* arg1);
extern "C" int func_ov017_0219735c(unsigned char* arg0, unsigned short arg1);
extern "C" void func_ov017_021972f8(void* arg0, unsigned short arg1);
struct Queue_02038598_5;
extern "C" int IsTypeInQueue_02046b60(struct Queue_02038598_5* queue, int type);
extern "C" unsigned short func_ov017_021bb9f4(void* arg0);
extern "C" short func_ov017_021bb9fc(void* arg0);
extern "C" void func_ov017_021bb9ec(void* arg0, unsigned short arg1);
extern "C" void* GetZone3D_02012fe4(void);

struct Struct_ov017_021c530c_3 {
    unsigned char unknown_0_[4];
    unsigned short battleId_4_;
    unsigned short battleZoneId_6_;
    unsigned char protagonistObjectIndex_8_;
    unsigned char isShipEncounter_9_;
    unsigned short encounterGroupId_a_;
    unsigned char surpriseSide_c_;
    unsigned char isJoiningLate_d_;
    unsigned short scriptedBattleId_e_;
    unsigned char timeOfDayIndex_10_;
};

struct Struct_ov017_021c530c {
    unsigned char unknown_0_[8];
    unsigned short fieldMonsterId_8_;
};

struct Struct_ov017_021c530c_4 {
    unsigned char unknown_0_[2];
    unsigned char isQueued_2_;
};

struct Struct_ov017_021c530c_5 {
    Object3D obj3D_0_;
    unsigned char unknown_ac_[0xb2 - 0xac];
    unsigned short moveSpeed_b2_;
    unsigned char unknown_b4_[0xc3 - 0xb4];
    unsigned char battleCooldown_c3_;
};

struct Struct_ov017_021c530c_6 {
    unsigned short battleId_0_;
    unsigned short scriptedBattleId_2_;
};

struct Struct_ov017_021c530c_7 {
#if defined(jpn)
    unsigned char unknown_0_[0x34ec];
#else
    unsigned char unknown1_0_[0x36fc];
#endif
    void* pTaskQueue_36fc_;
    unsigned char unknown_3700_[0x3718 - 0x3700];
    Struct_ov017_021c530c_4* pBattleManager_3718_;
    unsigned char unknown_371c_[0x3734 - 0x371c];
    void* pEventTask_3734_;
#if defined(jpn)
    unsigned char unknown_3528_[0x38f4 - 0x3528];
#else
    unsigned char unknown_3738_[0x3b14 - 0x3738];
#endif
    void* pEvacTask_3b14_;
    unsigned char unknown_3b18_[0x3b90 - 0x3b18];
    void* pStarflightBoardingTask_3b90_;
#if defined(jpn)
    unsigned char unknown_3974_[0x41fe - 0x3974];
#else
    unsigned char unknown_3b94_[0x44ae - 0x3b94];
#endif
    Struct_ov017_021c530c_6 pendingBattle_44ae_;
};

struct Struct_ov017_021c530c_8 {
    unsigned char unknown_0_;
    unsigned char protagonistObjectIndex_1_;
    unsigned short monsterIndex_2_;
    unsigned short battleId_4_;
    unsigned char unknown_6_[2];
    int scriptedBattleId_8_;
    unsigned char unknown_c_;
    unsigned char unknown_d_;
    unsigned char isShipEncounter_e_;
    unsigned char surpriseSide_f_;
    short encounterGroupId_10_;
    unsigned char timeOfDayIndex_12_;
    unsigned char unknown_13_;
    int unknown_14_;
};

struct Struct_ov017_021c530c_9 {
    unsigned short unknown_0_;
};

static inline int inline_ov017_021c530c(int arg0) {
    return arg0 >= 0x8005 && arg0 <= 0x8005 + 1000;
}

static inline unsigned short inline_ov004_02163304(Struct_ov017_021c530c_9* arg0) {
    return arg0->unknown_0_;
}

// USA: HandleBattleRequestPacket_ov017_021c530c
extern "C" ARM void HandleBattleRequestPacket_ov017_021c530c(int protagonistObjectIndex, Struct_ov017_021c530c_3* packet, GameState* gameState, unsigned char* gameResources, void* wireless) {
    unsigned char memberObjectIndices[4] = {0};
    GameObject* member;
    bool isHostJoined;
    GameObject* monster;
    int battleId;
    Struct_ov017_021c530c_5* currentLeader;
    Struct_ov017_021c530c* battleSetup;
    Struct_ov017_021c530c_7* gameResourcesForBattleCheck;
    Struct_ov017_021c530c_4* battleManager;
    void* queueOrNode;
    unsigned short zoneId;
    Struct_ov017_021c530c_7* gameResourcesForRequest;
    Struct_ov017_021c530c_5* leaderToStop;
    GameObject* monsterSeenByGuest;
    int rangeCheckedBattleId;
    int isFieldMonsterId;
    Struct_ov017_021c530c_7* gameResourcesForScriptedBattle;
    void* queue;
    int isScriptedBattleJoined;
    GameObject* requestProtagonist;
    Struct_ov017_021c530c_9* zone;
    int isEvacTaskQueued;
    int isStarflightBoardingTaskQueued;
    Struct_ov017_021c530c_6* pendingBattle;
    int memberCount;
    int i;
    void* battleJoinTable;
    int joinDecision;
    int isFieldBattleJoined;
    void* eventTask;
    unsigned char requestProtagonistObjectIndex;
    unsigned short requestBattleId;
    short encounterGroupId;
    unsigned char surpriseSide;
    unsigned char timeOfDayIndex;
    void* taskQueue;
    void* battleManagerNode;

    memberObjectIndices[0] = protagonistObjectIndex;
    memberCount = 1;
    if (protagonistObjectIndex == 0) {
        memberCount = GetObjectZeroAndCompanionIndices_02010038(gameState, memberObjectIndices);
    }
    for (i = 0; i < memberCount; i++) {
        member = gameState->GetPartyMemberByIndex(memberObjectIndices[i]);
        if (member != NULL) {
            SetPartyMemberBattleId_02053f7c((PartyMember_02053f7c_3*)member, packet->battleId_4_, 1);
        }
    }

    if (IsNotLocalWirelessGuest_0202c508(wireless)) {
        SendDayTimer_ov017_021cdaa0();
        if (!inline_ov017_021c530c(packet->battleId_4_)) {
            if (packet->isShipEncounter_9_ != 0) {
                if (func_ov017_021c5bf8(protagonistObjectIndex, packet->battleId_4_) == 0) {
                    func_ov017_021c5e28(protagonistObjectIndex, packet->battleId_4_);
                } else {
                    func_ov017_021c5a8c(protagonistObjectIndex, packet->battleId_4_);
                }
            } else if (func_ov017_021c5a1c(packet->battleId_4_)) {
                if (func_ov017_021c5bf8(protagonistObjectIndex, packet->battleId_4_) == 0) {
                    if (!IsNotLocalWirelessGuest_0202c508(func_0202ae18())) {
                        isHostJoined = false;
                    } else {
                        battleJoinTable = GetBattleJoinTable_0207d78c();
                        SetBattleJoinDecision_0207d7f4(battleJoinTable, packet->battleId_4_, protagonistObjectIndex, 1, protagonistObjectIndex, packet->battleZoneId_6_, packet->surpriseSide_c_);
                        isHostJoined = TryJoinFieldBattle_ov017_021c5c5c(protagonistObjectIndex, packet->battleId_4_, protagonistObjectIndex) != 0;
                        SetBattleJoinDecision_0207d7f4(battleJoinTable, packet->battleId_4_, 0, isHostJoined, protagonistObjectIndex, packet->battleZoneId_6_, packet->surpriseSide_c_);
                    }
                    if (isHostJoined) {
                        func_ov017_021c5b44(packet->protagonistObjectIndex_8_, packet->battleId_4_, -1, packet->surpriseSide_c_, packet->timeOfDayIndex_10_);
                    }
                    StartJoinedBattle_0207dcf0(packet->battleId_4_);
                    monster = FindFieldMonsterById_ov017_021a278c(gameResources, packet->battleId_4_);
                    if (monster != NULL) {
                        SetFieldMonsterState_02076ccc(monster, 9);
                    }
                } else {
                    func_ov017_021c5a8c(protagonistObjectIndex, packet->battleId_4_);
                }
            } else {
                func_ov017_021c5e28(protagonistObjectIndex, packet->battleId_4_);
            }
        } else {
            func_ov017_021c5a8c(protagonistObjectIndex, packet->battleId_4_);
        }
        return;
    }

    if (packet->isJoiningLate_d_ != 0) {
        return;
    }

    battleId = packet->battleId_4_;
    if (!inline_ov017_021c530c(packet->battleId_4_)) {
        if (packet->isShipEncounter_9_ != 0) {
            Struct_ov017_021c530c_8 request;
            currentLeader = (Struct_ov017_021c530c_5*)GameState::GetInstance()->GetUnknownGameObject();
            if (currentLeader == NULL) {
                joinDecision = 0;
            } else {
                gameResourcesForBattleCheck = (Struct_ov017_021c530c_7*)GetGameResources();
                battleManager = gameResourcesForBattleCheck->pBattleManager_3718_;
                queueOrNode = gameResourcesForBattleCheck->pTaskQueue_36fc_;
                battleSetup = NULL;
                if (battleManager->isQueued_2_ != 0 && (battleSetup = func_ov017_021b8478(battleManager), battleSetup->fieldMonsterId_8_ == battleId)) {
                    joinDecision = 1;
                } else {
                    zoneId = currentLeader->obj3D_0_.GetField06();
                    if (zoneId != 0x170c && zoneId != 0x170d && zoneId != 0x170e && zoneId != 0x170f) {
                        joinDecision = 0;
                    } else if ((int)currentLeader->battleCooldown_c3_ > 0) {
                        joinDecision = 0;
                    } else if (IsQueueEmpty_02046b08((void**)queueOrNode) == 0) {
                        joinDecision = 2;
                    } else {
                        joinDecision = 1;
                    }
                }
            }

            Struct_ov017_021c530c_2 reply;
            reply.battleId_0_ = packet->battleId_4_;
            reply.battleZoneId_2_ = packet->battleZoneId_6_;
            reply.isScriptedBattle_5_ = 0;
            reply.isShipEncounter_6_ = 1;
            if (joinDecision == 1) {
                reply.isJoined_4_ = 1;
            } else {
                reply.isJoined_4_ = 0;
            }
            func_ov017_021c5f00(&reply);

            if (joinDecision == 1) {
                timeOfDayIndex = packet->timeOfDayIndex_10_;
                surpriseSide = packet->surpriseSide_c_;
                encounterGroupId = packet->encounterGroupId_a_;
                requestBattleId = packet->battleId_4_;
                requestProtagonistObjectIndex = packet->protagonistObjectIndex_8_;
                gameResourcesForRequest = (Struct_ov017_021c530c_7*)GetGameResources();
                taskQueue = gameResourcesForRequest->pTaskQueue_36fc_;
                battleManagerNode = gameResourcesForRequest->pBattleManager_3718_;
                if (!IsNodeInQueue_02046b38((Queue_02046b38*)taskQueue, (QueueNode_02046b38_2*)battleManagerNode)) {
                    ResetBattleManager_ov017_021b6f18(battleManagerNode);
                    Struct_ov017_021c530c_8 appliedRequest;
                    func_ov017_02196c08((unsigned char*)&appliedRequest);
                    appliedRequest.unknown_0_ = 0;
                    appliedRequest.protagonistObjectIndex_1_ = requestProtagonistObjectIndex;
                    appliedRequest.battleId_4_ = requestBattleId;
                    appliedRequest.monsterIndex_2_ = 0xffff;
                    appliedRequest.scriptedBattleId_8_ = -1;
                    appliedRequest.isShipEncounter_e_ = 1;
                    appliedRequest.encounterGroupId_10_ = encounterGroupId;
                    appliedRequest.surpriseSide_f_ = surpriseSide;
                    SetTreasureMapBossFlags_ov017_021b6e70(&appliedRequest, appliedRequest.monsterIndex_2_);
                    appliedRequest.timeOfDayIndex_12_ = timeOfDayIndex;
                    ApplyBattleRequest_ov017_021b7104(battleManagerNode, &appliedRequest);
                    AppendToQueue_020469b4((Queue_0201bdac_2*)taskQueue, (QueueNode_0201bdac*)battleManagerNode);
                }
                leaderToStop = (Struct_ov017_021c530c_5*)gameState->GetUnknownGameObject();
                if (leaderToStop != NULL) {
                    leaderToStop->moveSpeed_b2_ = 0;
                }
            } else if (joinDecision == 2 || joinDecision == 0) {
                func_ov017_02196c08((unsigned char*)&request);
                request.unknown_0_ = 1;
                request.protagonistObjectIndex_1_ = packet->protagonistObjectIndex_8_;
                request.battleId_4_ = packet->battleId_4_;
                request.monsterIndex_2_ = 0xffff;
                request.scriptedBattleId_8_ = -1;
                request.isShipEncounter_e_ = 1;
                request.encounterGroupId_10_ = packet->encounterGroupId_a_;
                SetTreasureMapBossFlags_ov017_021b6e70(&request, request.monsterIndex_2_);
                if (joinDecision == 2) {
                    func_ov017_021a7a74(gameResources, &request);
                }
            }
        } else if (func_ov017_021c5a1c(battleId)) {
            if (!func_ov017_0219735c(gameResources, packet->battleId_4_)) {
                func_ov017_021972f8(gameResources, packet->battleId_4_);
                isFieldBattleJoined = TryJoinFieldBattle_ov017_021c5c5c(protagonistObjectIndex, packet->battleId_4_, packet->protagonistObjectIndex_8_);
                Struct_ov017_021c530c_2 reply;
                reply.battleId_0_ = packet->battleId_4_;
                reply.battleZoneId_2_ = packet->battleZoneId_6_;
                reply.isJoined_4_ = isFieldBattleJoined;
                reply.isScriptedBattle_5_ = 0;
                reply.isShipEncounter_6_ = 0;
                func_ov017_021c5f00(&reply);
                if (isFieldBattleJoined) {
                    func_ov017_021c5b44(packet->protagonistObjectIndex_8_, packet->battleId_4_, -1, packet->surpriseSide_c_, packet->timeOfDayIndex_10_);
                } else {
                    monsterSeenByGuest = FindFieldMonsterById_ov017_021a278c(gameResources, packet->battleId_4_);
                    if (monsterSeenByGuest != NULL) {
                        SetFieldMonsterState_02076ccc(monsterSeenByGuest, 9);
                    }
                }
            }
        } else {
#if !defined(jpn)
            if (!func_ov017_0219735c(gameResources, packet->battleId_4_)) {
                func_ov017_021972f8(gameResources, packet->battleId_4_);
            }
#endif
            rangeCheckedBattleId = packet->battleId_4_;
            if (rangeCheckedBattleId < 1) {
                isFieldMonsterId = 0;
            } else if (rangeCheckedBattleId > 0x7fff) {
                isFieldMonsterId = 0;
            } else {
                isFieldMonsterId = 1;
            }
            if (isFieldMonsterId) {
                Struct_ov017_021c530c_2 reply;
                reply.battleId_0_ = packet->battleId_4_;
                reply.battleZoneId_2_ = packet->battleZoneId_6_;
                reply.isJoined_4_ = 0;
                reply.isScriptedBattle_5_ = 0;
                func_ov017_021c5f00(&reply);
            }
        }
        return;
    }

    gameResourcesForScriptedBattle = (Struct_ov017_021c530c_7*)GetGameResources();
    queue = gameResourcesForScriptedBattle->pTaskQueue_36fc_;
    eventTask = gameResourcesForScriptedBattle->pEventTask_3734_;
    isScriptedBattleJoined = 0;
    if (IsTypeInQueue_02046b60((Queue_02038598_5*)queue, 4)) {
        if (func_ov017_021bb9f4(eventTask) == 5 && packet->battleId_4_ == func_ov017_021bb9fc(eventTask) + 0x8005) {
            func_ov017_021bb9ec(eventTask, 6);
            func_ov017_021c5b44(packet->protagonistObjectIndex_8_, packet->battleId_4_, func_ov017_021bb9fc(eventTask), packet->surpriseSide_c_, packet->timeOfDayIndex_10_);
            isScriptedBattleJoined = 1;
        }
    } else {
        requestProtagonist = GetPartyMemberBaseByIndex_0200ff1c(gameState, packet->protagonistObjectIndex_8_);
        zone = (Struct_ov017_021c530c_9*)GetZone3D_02012fe4();
        if (protagonistObjectIndex != 0) {
            return;
        }
        if (requestProtagonist != NULL) {
            if (IsQueueEmpty_02046b08((void**)queue) && requestProtagonist->obj3D_.GetField06() == inline_ov004_02163304(zone)) {
                func_ov017_021c5b44(packet->protagonistObjectIndex_8_, packet->battleId_4_, func_ov017_021bb9fc(eventTask), packet->surpriseSide_c_, packet->timeOfDayIndex_10_);
                isScriptedBattleJoined = 1;
            } else if (requestProtagonist->obj3D_.GetField06() == inline_ov004_02163304(zone)) {
                queueOrNode = gameResourcesForScriptedBattle->pEvacTask_3b14_;
                void* node = gameResourcesForScriptedBattle->pStarflightBoardingTask_3b90_;
                isEvacTaskQueued = IsNodeInQueue_02046b38((Queue_02046b38*)queue, (QueueNode_02046b38_2*)queueOrNode);
                isStarflightBoardingTaskQueued = IsNodeInQueue_02046b38((Queue_02046b38*)queue, (QueueNode_02046b38_2*)node);
                if (!(isEvacTaskQueued | isStarflightBoardingTaskQueued)) {
                    pendingBattle = &gameResourcesForScriptedBattle->pendingBattle_44ae_;
                    pendingBattle->battleId_0_ = packet->battleId_4_;
                    pendingBattle->scriptedBattleId_2_ = packet->scriptedBattleId_e_;
                }
            }
        }
    }
    Struct_ov017_021c530c_2 reply;
    reply.battleId_0_ = packet->battleId_4_;
    reply.battleZoneId_2_ = packet->battleZoneId_6_;
    reply.isJoined_4_ = isScriptedBattleJoined;
    reply.isScriptedBattle_5_ = 1;
    func_ov017_021c5f00(&reply);
}
