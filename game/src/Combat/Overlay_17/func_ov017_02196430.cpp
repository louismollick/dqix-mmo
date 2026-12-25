#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/LightingManager.h"
#include "Graphics/Vector.h"
#include "Input/Input.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_ov009_0218aa28;
struct QueueNode_02015438;
struct Struct_02077788_2;
struct Party_02048150;
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;

struct Struct_ov017_02196430_7 {
    unsigned short zoneId_0_;
    unsigned short monsterSlotGroup_2_0_ : 2;
};

#if defined(jpn)
enum { Enum_ov017_02196430_14072 = 0x34e8, Enum_ov017_02196430_14080 = 0x34f0, Enum_ov017_02196430_14104 = 0x3508,
       Enum_ov017_02196430_17122 = 0x40c2, Enum_ov017_02196430_17126 = 0x40c6, Enum_ov017_02196430_17582 = 0x41fe,
       Enum_ov017_02196430_396 = 0x180 };
#define data_ov017_021d6438 data_ov017_021d6888
#else
enum { Enum_ov017_02196430_14072 = 0x36f8, Enum_ov017_02196430_14080 = 0x3700, Enum_ov017_02196430_14104 = 0x3718,
       Enum_ov017_02196430_17122 = 0x42e2, Enum_ov017_02196430_17126 = 0x42e6, Enum_ov017_02196430_17582 = 0x44ae,
       Enum_ov017_02196430_396 = 0x18c };
#endif

struct Struct_ov017_02196430_8 {
    char unknown_0_[Enum_ov017_02196430_14072];
    Struct_ov017_02196430_7* pActiveZone_36f8_;
    void* pTaskQueue_36fc_;
    char unknown_3700_[Enum_ov017_02196430_14104 - Enum_ov017_02196430_14080];
    void* pBattleManager_3718_;
    char unknown_371c_[Enum_ov017_02196430_17122 - (Enum_ov017_02196430_14104 + 4)];
    unsigned char isHostLost_42e2_;
    char unknown_42e3_[Enum_ov017_02196430_17126 - (Enum_ov017_02196430_17122 + 1)];
    unsigned char isJoinPromptAccepted_42e6_;
    unsigned char unknown_42e7_;
    unsigned char isSpawningMonster_42e8_;
    char unknown_42e9_[Enum_ov017_02196430_17582 - (Enum_ov017_02196430_17126 + 3)];
    unsigned short pendingBattleId_44ae_;
    unsigned short pendingScriptedBattleId_44b0_;
};

struct Struct_ov017_02196430 {
    Object3D obj3D_0_;
    char unknown_ac_[0xbe - 0xac];
    unsigned char motion_be_;
    char unknown_bf_[0xc3 - 0xbf];
    unsigned char unknown_c3_;
    char unknown_c4_[0x130 - 0xc4];
    int state_130_;
    char unknown_134_[0x166 - 0x134];
    unsigned short targetObjectIndex_166_;
    char unknown_168_[0x16a - 0x168];
    unsigned short id_16a_;
    char unknown_16c_[0x17d - 0x16c];
    unsigned char monsterFlags_17d_;
    char unknown_17e_[Enum_ov017_02196430_396 - 0x17e];
    unsigned int memberFlags_18c_;

    int inline_ov017_02196430() const { return unknown_c3_; }
};

struct Struct_ov017_02196430_2 {
    char unknown_0_[2];
    unsigned char isZoneChangeRequested_2_;
};

struct Struct_ov017_02196430_3 {
    unsigned short currentZoneID_0_;
};

struct Struct_ov017_02196430_4 {
    unsigned char kind_0_;
    unsigned char unknown_1_;
    short targetIndex_2_;
    unsigned char unknown_4_;
    char unknown_5_[3];
    int unknown_8_;
    int unknown_c_;
    short angleOffset_10_;
    short unknown_12_;
};

struct Struct_ov017_02196430_5 {
    unsigned char unknown_0_;
    unsigned char protagonistObjectIndex_1_;
    unsigned short monsterIndex_2_;
    unsigned short battleId_4_;
    unsigned char unknown_6_[2];
    int unknown_8_;
    unsigned char unknown_c_;
    unsigned char unknown_d_;
    unsigned char isShipEncounter_e_;
    unsigned char surpriseSide_f_;
    unsigned short unknown_10_;
    unsigned char timeOfDayIndex_12_;
    unsigned char unknown_13_;
    int isJoiningBattle_14_;
};

struct Struct_ov017_02196430_6 {
    char unknown_0_[4];
    signed char unknown_4_;
};

struct Struct_ov017_021d6438 {
    unsigned char monsterIds_0_[3];
};

extern "C" void* func_0202ae18(void);
extern "C" Struct_ov017_02196430_3* GetZone3D_02012fe4(void);
extern "C" void* GetZoneEntry_0200fd0c(GameState* gameState);
extern "C" int IsQueueEmpty_02046b08(void** queue);
extern "C" int GetQueueHeadType_02046b24(QueueNode_02015438** queue);
extern "C" int func_02053cdc(int* arg0);
extern "C" int IsOnLadder_02039d7c(char* object);
extern "C" int func_02039760(void* arg0);
extern "C" int GetFieldMonsterSize_02077a20(Struct_02077788_2* monster);
extern "C" void ResetInteractionPrompt_ov017_0219a674(unsigned char* prompt);
extern "C" short GetAbsoluteAngleToTarget_ov017_021a4754(Vector3fix* position, int facing, Vector3fix* targetPosition);
extern "C" void SubmitInteractionPrompt_ov017_0219b33c(Struct_ov017_02196430_8* gameResources, Struct_ov017_02196430_4* candidate);
extern "C" int func_ov017_0219735c(unsigned char* arg0, unsigned short arg1);
extern "C" int func_020795cc(unsigned char* arg0);
extern "C" int IsInParty_02086ef0(Party_02048150* party, int objectIndex);
extern "C" int AreObjectsTouching_ov017_02196fc8(GameObject* object, GameObject* other, int margin);
extern "C" int IsPerformingGesture_020535c8(signed char* gameObject);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" void SetFieldMonsterState_02076ccc(void* monster, int state);
extern "C" unsigned short func_ov017_021971c4(Struct_ov017_02196430_8* arg0);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
extern "C" int IsLocalWirelessGuest_0202c540(void* wireless);
struct BattleJoinRecord_0207d7f4;
extern "C" BattleJoinRecord_0207d7f4* GetBattleJoinTable_0207d78c();
extern "C" Struct_ov017_02196430_6* FindBattleJoinRecord_0207d9bc(BattleJoinRecord_0207d7f4* battleJoinTable, unsigned short battleId);
extern "C" void ResetBattleManager_ov017_021b6f18(void* battleManager);
extern "C" void func_ov017_02196c08(unsigned char* arg0);
extern "C" void SetTreasureMapBossFlags_ov017_021b6e70(Struct_ov017_02196430_5* request, int monsterIndex);
extern "C" int RollSurpriseSide_ov017_021970a0(int surpriseSide);
extern "C" void ApplyBattleRequest_ov017_021b7104(void* battleManager, Struct_ov017_02196430_5* request);
extern "C" void AppendToQueue_020469b4(Queue_0201bdac_2* queue, QueueNode_0201bdac* node);

extern Struct_ov017_021d6438 data_ov017_021d6438;

// USA: TryStartFieldBattle_ov017_02196430
// JPN: func_ov017_02196ff8
extern "C" ARM int TryStartFieldBattle_ov017_02196430(GameResources* gameResources) {
    Struct_ov017_02196430_8* resourcesView = (Struct_ov017_02196430_8*)gameResources;
    GameState* gameState = GameState::GetInstance();
    void* wireless = func_0202ae18();
    Struct_ov017_02196430_7* activeZone = resourcesView->pActiveZone_36f8_;
    Struct_ov017_02196430* currentLeader = (Struct_ov017_02196430*)gameState->GetUnknownGameObject();
    Struct_ov017_02196430_8* globalResources = (Struct_ov017_02196430_8*)GetGameResources();
    Struct_ov017_02196430_3* zone = GetZone3D_02012fe4();
    LightingManager* lightingManager = LightingManager::GetInstance();
    Party_02048150* party = (Party_02048150*)GetParty_02010828(gameState);
    unsigned short activeZoneId;
    int isShipEncounter;
    int surpriseSide;
    int monsterIndex;
    int i;
    int isSpawningMonster = globalResources->isSpawningMonster_42e8_;
    Struct_ov017_02196430_4 bossPrompt;
    Struct_ov017_02196430_4 monsterJoinPrompt;
    Struct_ov017_02196430_4 memberJoinPrompt;
    Struct_ov017_02196430_5 request;
    Vector3fix pushedPosition;
    Vector3fix pushOffset;
    Vector3fix pushDirection;
    Struct_ov017_021d6438 noSurpriseMonsterIds;

    if (resourcesView->isHostLost_42e2_ != 0) {
        return 2;
    }
    if (IsQueueEmpty_02046b08((void**)resourcesView->pTaskQueue_36fc_) == 0) {
        return GetQueueHeadType_02046b24((QueueNode_02015438**)resourcesView->pTaskQueue_36fc_) == 0x45 ? 0 : 2;
    }
    if (activeZone == NULL) {
        return 2;
    }
    if (func_02053cdc((int*)currentLeader)) {
        return 2;
    }
    if (currentLeader->memberFlags_18c_ & 1) {
        return 2;
    }
    if (IsOnLadder_02039d7c((char*)currentLeader) != 0) {
        return 2;
    }
    if (TestFlags04((GameResources*)resourcesView, 0x10)) {
        return 2;
    }
    if (globalResources->unknown_42e7_ != 0) {
        return 2;
    }
    if (((Struct_ov017_02196430_2*)GetZoneEntry_0200fd0c(gameState))->isZoneChangeRequested_2_ != 0) {
        return 2;
    }
    if (func_02039760(currentLeader) != 0 && isSpawningMonster == 0) {
        return 0;
    }

    int isBattleStarting = 0;
    isShipEncounter = 0;
    int isInCooldown = 0;
    int isJoiningBattle = 0;
    surpriseSide = 0;
    activeZoneId = activeZone->zoneId_0_;
    if (currentLeader->inline_ov017_02196430() > 0 && isSpawningMonster == 0) {
        isInCooldown = 1;
    }
    unsigned short battleId = 0;
    monsterIndex = -1;
    if (isInCooldown == 0) {
        for (i = 0; i < 12; i++) {
            isJoiningBattle = 0;
            monsterIndex = i + (activeZone->monsterSlotGroup_2_0_ * 12 + 0x70);
            Struct_ov017_02196430* monster = (Struct_ov017_02196430*)gameState->GetMaybeFieldMonsterByIndex(monsterIndex);
            if (monster == NULL) {
                continue;
            }
            if (monster->motion_be_ != 2 && ((monster->monsterFlags_17d_ & 2) || (monster->monsterFlags_17d_ & 4))) {
                int isInPromptRange;
                int leaderHeight = currentLeader->obj3D_0_.GetHeight();
                int monsterHeight = monster->obj3D_0_.GetHeight();
                if (currentLeader->obj3D_0_.position_.y + leaderHeight < monster->obj3D_0_.position_.y ||
                    monster->obj3D_0_.position_.y + monsterHeight < currentLeader->obj3D_0_.position_.y) {
                    isInPromptRange = 0;
                } else {
                    int contactDistance = (currentLeader->obj3D_0_.GetRadius() >> 1) + (GetFieldMonsterSize_02077a20((Struct_02077788_2*)monster) >> 1);
                    int distance = Vector3fix_Distance(&currentLeader->obj3D_0_.position_, &monster->obj3D_0_.position_);
                    Vector3fix_Subtract(&currentLeader->obj3D_0_.position_, &monster->obj3D_0_.position_, &pushDirection);
                    Vector3fix_Normalize(&pushDirection, &pushDirection);
                    if (distance < contactDistance) {
                        Vector3fixMultiplyScalar(&pushDirection, contactDistance, &pushOffset);
                        Vector3fix_Add(&monster->obj3D_0_.position_, &pushOffset, &pushedPosition);
                        currentLeader->obj3D_0_.position_.x = pushedPosition.x;
                        currentLeader->obj3D_0_.position_.y = pushedPosition.y;
                        currentLeader->obj3D_0_.position_.z = pushedPosition.z;
                    }
                    isInPromptRange = distance < contactDistance + 0x1000;
                }
                if (isInPromptRange && IsNotLocalWirelessGuest_0202c508(wireless)) {
                    ResetInteractionPrompt_ov017_0219a674((unsigned char*)&bossPrompt);
                    bossPrompt.kind_0_ = 9;
                    bossPrompt.targetIndex_2_ = monster->obj3D_0_.unknown_4_;
                    bossPrompt.angleOffset_10_ = GetAbsoluteAngleToTarget_ov017_021a4754(&currentLeader->obj3D_0_.position_, (short)currentLeader->obj3D_0_.rotation_.y, &monster->obj3D_0_.position_);
                    if (bossPrompt.angleOffset_10_ < 0x1922) {
                        SubmitInteractionPrompt_ov017_0219b33c(resourcesView, &bossPrompt);
                    }
                }
                continue;
            }
            if (monster->motion_be_ != 2) {
                if (monster->monsterFlags_17d_ & 1) {
                    continue;
                }
#if !defined(jpn)
                if (func_ov017_0219735c((unsigned char*)resourcesView, monster->id_16a_)) {
                    continue;
                }
#endif
                if (!((unsigned char)(monster->monsterFlags_17d_ & 8) &&
                      IsInParty_02086ef0(party, func_020795cc((unsigned char*)monster)))) {
                    if (isSpawningMonster != 0) {
                        continue;
                    }
                    if (!AreObjectsTouching_ov017_02196fc8((GameObject*)currentLeader, (GameObject*)monster, 0)) {
                        continue;
                    }
                }
            } else {
                if (!AreObjectsTouching_ov017_02196fc8((GameObject*)currentLeader, (GameObject*)monster, 0x1000)) {
                    continue;
                }
                if (!monster->obj3D_0_.IsVisible()) {
                    continue;
                }
                ResetInteractionPrompt_ov017_0219a674((unsigned char*)&monsterJoinPrompt);
                monsterJoinPrompt.kind_0_ = 0xe;
                SubmitInteractionPrompt_ov017_0219b33c(resourcesView, &monsterJoinPrompt);
                if (g_keyManager.TestKeysPressed(1) == 0 && resourcesView->isJoinPromptAccepted_42e6_ == 0) {
                    continue;
                }
                if (IsPerformingGesture_020535c8((signed char*)currentLeader)) {
                    continue;
                }
                isJoiningBattle = 1;
            }
            if (monster->obj3D_0_.GetInheritedAlpha() != 0x1f) {
                continue;
            }
            if (monster->motion_be_ == 6) {
                continue;
            }
            if (!monster->obj3D_0_.IsVisible()) {
                continue;
            }
            if (activeZoneId != monster->obj3D_0_.GetField06()) {
                continue;
            }
            if (isJoiningBattle == 0 && (monster->monsterFlags_17d_ & 8)) {
                if (!IsInParty_02086ef0(party, func_020795cc((unsigned char*)monster))) {
                    continue;
                }
            }
            if (monster->state_130_ == 0 && !(monster->monsterFlags_17d_ & 8)) {
                continue;
            }
            if (monster->state_130_ != 8 && monster->state_130_ != 9 && monster->state_130_ != 0) {
                monster->targetObjectIndex_166_ = GetProtagonistObjectIndex_020100a8(gameState);
                SetFieldMonsterState_02076ccc(monster, 8);
            }
            battleId = monster->id_16a_;
            isBattleStarting = 1;
            if (9007.6f < (float)GetAbsoluteAngleToTarget_ov017_021a4754(&monster->obj3D_0_.position_, (short)monster->obj3D_0_.rotation_.y, &currentLeader->obj3D_0_.position_)) {
                surpriseSide = 1;
                break;
            }
            if (9007.6f < (float)GetAbsoluteAngleToTarget_ov017_021a4754(&currentLeader->obj3D_0_.position_, (short)currentLeader->obj3D_0_.rotation_.y, &monster->obj3D_0_.position_)) {
                surpriseSide = 2;
            }
            break;
        }
    }

    unsigned short memberBattleId = func_ov017_021971c4(resourcesView);
    if (memberBattleId != 0) {
        ResetInteractionPrompt_ov017_0219a674((unsigned char*)&memberJoinPrompt);
        memberJoinPrompt.kind_0_ = 0xe;
        SubmitInteractionPrompt_ov017_0219b33c(resourcesView, &memberJoinPrompt);
    }
    if (!IsPerformingGesture_020535c8((signed char*)currentLeader) &&
        (g_keyManager.TestKeysPressed(1) != 0 || resourcesView->isJoinPromptAccepted_42e6_ != 0) && memberBattleId != 0) {
        isBattleStarting = 1;
        isJoiningBattle = 1;
        battleId = memberBattleId;
        if ((unsigned int)(zone->currentZoneID_0_ - 0x170c) <= 3) {
            isShipEncounter = 1;
        }
    }
    if (isBattleStarting) {
        if (battleId < 1 || battleId > 0x8004) {
            isBattleStarting = 0;
        }
    }
    if (isBattleStarting && isJoiningBattle && IsNotLocalWirelessGuest_0202c508(wireless)) {
        Struct_ov017_02196430_6* joinRecord = FindBattleJoinRecord_0207d9bc(GetBattleJoinTable_0207d78c(), battleId);
        if (joinRecord != NULL && joinRecord->unknown_4_ < 0) {
            isBattleStarting = 0;
        }
    }
    if (IsLocalWirelessGuest_0202c540(wireless) && IsQueueEmpty_02046b08((void**)resourcesView->pTaskQueue_36fc_) && resourcesView->pendingBattleId_44ae_ != 0) {
        battleId = resourcesView->pendingBattleId_44ae_;
        resourcesView->pendingBattleId_44ae_ = 0;
        resourcesView->pendingScriptedBattleId_44b0_ = 0;
        isBattleStarting = 1;
        isJoiningBattle = 1;
        monsterIndex = -1;
    }
    if (isBattleStarting) {
        ResetBattleManager_ov017_021b6f18(resourcesView->pBattleManager_3718_);
        func_ov017_02196c08((unsigned char*)&request);
        request.unknown_0_ = 1;
        if (isShipEncounter) {
            request.isShipEncounter_e_ = 1;
        }
        request.protagonistObjectIndex_1_ = GetProtagonistObjectIndex_020100a8(gameState);
        request.battleId_4_ = battleId;
        request.monsterIndex_2_ = monsterIndex;
        SetTreasureMapBossFlags_ov017_021b6e70(&request, monsterIndex);
        if (isJoiningBattle) {
            request.surpriseSide_f_ = 0;
        } else {
            request.surpriseSide_f_ = RollSurpriseSide_ov017_021970a0(surpriseSide);
        }
        GameObject* battleMonster = gameState->GetMaybeFieldMonsterByIndex(monsterIndex);
        if (battleMonster != NULL) {
            noSurpriseMonsterIds = data_ov017_021d6438;
            unsigned char* exemptMonsterId = noSurpriseMonsterIds.monsterIds_0_;
            for (int j = 0; j < 3; j++, exemptMonsterId++) {
                if (*exemptMonsterId == battleMonster->obj3D_.unknown_2_) {
                    request.surpriseSide_f_ = 0;
                    break;
                }
            }
        }
        request.isJoiningBattle_14_ = isJoiningBattle;
        request.timeOfDayIndex_12_ = lightingManager->timeOfDayIndex_;
        ApplyBattleRequest_ov017_021b7104(resourcesView->pBattleManager_3718_, &request);
        AppendToQueue_020469b4((Queue_0201bdac_2*)resourcesView->pTaskQueue_36fc_, (QueueNode_0201bdac*)resourcesView->pBattleManager_3718_);
        return 1;
    }
    return 0;
}
