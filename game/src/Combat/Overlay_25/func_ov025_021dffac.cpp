#include "Resource/ActionDataTables.h"
#include <globaldefs.h>
#include "GameState/GameState.h"
#include "std_library_functions.h"

struct Struct_ov025_021dffac { char unknown_0_[0x20]; unsigned short combatantIndex_20_; };
struct Struct_ov025_021dffac_2 { char unknown_0_[0xe]; short combatantIndex_e_; };
struct Struct_ov025_021dffac_3 {
    unsigned short actionId_0_; char unknown_2_[0xe]; Struct_ov025_021dffac* pFirstActor_10_; Struct_ov025_021dffac_2* pFirstTarget_14_; char unknown_18_[0x10];
};
struct Struct_ov025_021dffac_4 { char unknown_0_[0x821c]; Struct_ov025_021dffac_3 actions_821c_[77]; int actionCount_8e24_; };
#if defined(jpn)
struct Struct_ov025_021dffac_5 { char unknown_0_[0x218]; Struct_ov025_021dffac_4* pBattle_29c_; char unknown_21c_[0x57c8-0x21c]; int actionIndex_55d8_; };
#else
struct Struct_ov025_021dffac_5 { char unknown_0_[0x29c]; Struct_ov025_021dffac_4* pBattle_29c_; char unknown_2a0_[0x5338]; int actionIndex_55d8_; };
#endif
union Struct_ov025_021dffac_6 { Vector3fix vector_0_; int components_0_[3]; };
struct Struct_ov025_021dffac_7 { unsigned char unknown_0_; char unknown_1_[3]; int isDisplaced_4_; GameObject* pCombatant_8_; };
struct Struct_ov025_021dffac_8 { int x_0_, z_4_; };
extern "C" int IsAttackAction_ov000_02163690(int);
extern "C" void* FindActionData_02079e2c(char*, int);
extern "C" int func_ov000_021627fc(void*);
extern "C" int CollectCombatantEntries_ov025_021e1048(Struct_ov025_021dffac_4*, Struct_ov025_021dffac_7*);
extern "C" unsigned char GetCombatantCell_020493a4(unsigned char*);
extern "C" unsigned char GetCombatantDestinationCell_020493c8(unsigned char*);
extern "C" unsigned char GetCombatantReservedCell_020493ec(unsigned char*);
extern "C" void SetCombatantCell_02049390(unsigned char*, unsigned char);
extern "C" void SetCombatantDestinationCell_020493b8(unsigned char*, unsigned char);
extern "C" void SetCombatantReservedCell_020493dc(unsigned char*, unsigned char);
extern "C" void func_02049400(unsigned char*, unsigned char);
extern "C" int FindNearestCell_ov025_021e1540(int);
extern "C" Struct_ov025_021dffac_7* func_ov025_021e1010(unsigned char*, int, int);
extern "C" void func_ov025_021e110c(unsigned char*, Struct_ov025_021dffac_7*, int);
extern "C" int IsCombatantImmobile_02048bd0(unsigned char*);
extern "C" Struct_ov025_021dffac_8 GetCellPosition_ov000_0216f74c(int*);
extern "C" void __clear(void*, int);
extern "C" int GetDistanceToSegment_02031468(const Vector3fix*, const Vector3fix*, const Vector3fix*, Vector3fix*);
extern "C" void func_ov025_021e1ff4(unsigned char*, unsigned char, unsigned char*, GameObject*, GameObject*, Struct_ov025_021dffac_7*, int);
extern "C" int func_ov025_021e1f40(GameObject*, int);
extern "C" void PlanCombatantDestination_ov025_021e16c8(Struct_ov025_021dffac_7*, Struct_ov025_021dffac_7*, unsigned char*, Struct_ov025_021dffac_3*, void*, Struct_ov025_021dffac_7*, int);
extern "C" void func_ov025_021e1d54(Struct_ov025_021dffac_7*, unsigned char*);
extern "C" int func_ov025_021e1f08(unsigned char*, unsigned char*);
extern "C" int func_ov000_021628c8(void*, int, int*);
extern "C" int func_ov025_021dfbd4(int);

inline int inline_ov025_021dffac(unsigned char arg0) {
    return arg0 >= 0xc0 && arg0 <= 0xc7;
}
inline int inline_ov025_021dffac_2(unsigned char arg0) {
    return arg0 >= 0xf2;
}

inline Struct_ov025_021dffac_3* inline_ov025_021dffac_3(Struct_ov025_021dffac_4* arg0, int arg1) { return &arg0->actions_821c_[arg1]; }

// USA: PlanCombatantDestinations_ov025_021dffac
extern "C" ARM int PlanCombatantDestinations_ov025_021dffac(Struct_ov025_021dffac_5* battleScene) {
    GameState* gameState = GameState::GetInstance();
    Struct_ov025_021dffac_4* battle = battleScene->pBattle_29c_;
    int actorIndex;
    Struct_ov025_021dffac_3* currentAction = inline_ov025_021dffac_3(battle, battleScene->actionIndex_55d8_);
    int actionId = currentAction->actionId_0_;
    if (IsAttackAction_ov000_02163690(actionId)) actionId = 1;
    void* actionData = FindActionData_02079e2c((char*)GetActionTables_020797dc(), (short)actionId);
    if (!actionData) return 0;
    if (!func_ov000_021627fc(battleScene)) return 0;
    Struct_ov025_021dffac_7 combatants[12];
    int combatantCount = CollectCombatantEntries_ov025_021e1048(battle, combatants);
    Struct_ov025_021dffac_3* actions = battle->actions_821c_;
    int actionCount = battle->actionCount_8e24_;
    int currentActionIndex = battleScene->actionIndex_55d8_;
    for (int i = 0; i < combatantCount; ++i) {
        SetCombatantDestinationCell_020493b8((unsigned char*)combatants[i].pCombatant_8_, GetCombatantCell_020493a4((unsigned char*)combatants[i].pCombatant_8_));
        func_02049400((unsigned char*)combatants[i].pCombatant_8_, 0xff);
    }
    for (int i = 0; i < combatantCount; ++i) {
        GameObject* combatant = combatants[i].pCombatant_8_;
        int cell = GetCombatantCell_020493a4((unsigned char*)combatant);
        if (cell == GetCombatantReservedCell_020493ec((unsigned char*)combatant))
            SetCombatantCell_02049390((unsigned char*)combatant, (unsigned char)FindNearestCell_ov025_021e1540(combatant->obj3D_.unknown_4_));
    }
    actorIndex = 0;
    if (currentAction->pFirstActor_10_) actorIndex = currentAction->pFirstActor_10_->combatantIndex_20_;
    Struct_ov025_021dffac_7* actorEntry = func_ov025_021e1010((unsigned char*)combatants, combatantCount, actorIndex);
    if (!actorEntry) return 0;
    int targetIndex = -1;
    if (currentAction->pFirstTarget_14_) targetIndex = currentAction->pFirstTarget_14_->combatantIndex_e_;
    Struct_ov025_021dffac_7* targetEntry = func_ov025_021e1010((unsigned char*)combatants, combatantCount, targetIndex);
    if (!targetEntry) return 0;
    if (actorIndex == targetIndex) return 1;
    unsigned char cellMap[81];
    unsigned char lineCells[81];
    unsigned char plannedSlots[12];
    int actorIndices[12];
    Struct_ov025_021dffac_6 cellPosition;
    Struct_ov025_021dffac_6 nearestPoint;
    Struct_ov025_021dffac_6 targetPosition;
    Struct_ov025_021dffac_6 actorPosition;
    memset(cellMap, 0, sizeof(cellMap));
    memset(plannedSlots, 0, sizeof(plannedSlots));
    Struct_ov025_021dffac_3* action;
    Struct_ov025_021dffac_3* earlierAction;
    int actorCount;
    Struct_ov025_021dffac_7* earlierActorEntry;
    Struct_ov025_021dffac* actor;
    for (int i = currentActionIndex; i < actionCount; ++i) {
        func_ov025_021e110c(cellMap, combatants, combatantCount);
        action = &actions[i];
        actor = action->pFirstActor_10_;
        if (!actor || !action->pFirstTarget_14_) continue;
        int loopActorIndex = actor->combatantIndex_20_;
        unsigned char slot = loopActorIndex;
        if (inline_ov025_021dffac(slot)) slot -= 0xbc;
        if (slot < 12) {
            if (plannedSlots[slot]) continue;
            plannedSlots[slot] = 1;
        }
        GameObject* actorObject = gameState->GetCombatantByIndex(loopActorIndex);
        if (!actorObject) continue;
        if (currentActionIndex == i) {
            GameObject* targetObject = gameState->GetCombatantByIndex(targetIndex);
            unsigned short currentActionId = action->actionId_0_;
            if (actorObject && targetObject && IsCombatantImmobile_02048bd0((unsigned char*)actorObject) && (unsigned int)(currentActionId - 9) <= 2) {
                COPY_ARRAY(actorPosition.components_0_, ((const Struct_ov025_021dffac_6*)&actorObject->obj3D_.position_)->components_0_);
                COPY_ARRAY(targetPosition.components_0_, ((const Struct_ov025_021dffac_6*)&targetObject->obj3D_.position_)->components_0_);
                int lineCellCount = 0;
                for (int j = 0; j < 81; ++j) {
                    if (j % 18 == 17) continue;
                    Struct_ov025_021dffac_8 planarPosition = GetCellPosition_ov000_0216f74c(&j);
                    __clear(&cellPosition, 12);
                    cellPosition.vector_0_.x = planarPosition.x_0_;
                    cellPosition.vector_0_.z = planarPosition.z_4_;
                    if (GetDistanceToSegment_02031468(&actorPosition.vector_0_, &targetPosition.vector_0_, &cellPosition.vector_0_, &nearestPoint.vector_0_) < 0x1800)
                        lineCells[lineCellCount++] = j;
                }
                func_ov025_021e1ff4(lineCells, (unsigned char)lineCellCount, cellMap, actorObject, targetObject, combatants, combatantCount);
            }
        }
        if (!func_ov025_021e1f40(actorObject, targetIndex)) continue;
        if (currentActionIndex == i) {
            PlanCombatantDestination_ov025_021e16c8(actorEntry, targetEntry, cellMap, &actions[currentActionIndex], actionData, combatants, combatantCount);
            func_02049400((unsigned char*)actorEntry->pCombatant_8_, GetCombatantDestinationCell_020493c8((unsigned char*)targetEntry->pCombatant_8_));
        } else {
            Struct_ov025_021dffac_7* laterActorEntry = func_ov025_021e1010((unsigned char*)combatants, combatantCount, actor->combatantIndex_20_);
            if (laterActorEntry && laterActorEntry->isDisplaced_4_) func_ov025_021e1d54(laterActorEntry, cellMap);
            else if (laterActorEntry && GetCombatantCell_020493a4((unsigned char*)laterActorEntry->pCombatant_8_) != 0xff) {
                int laterTargetIndex = func_ov025_021e1f08((unsigned char*)laterActorEntry->pCombatant_8_, (unsigned char*)action);
                Struct_ov025_021dffac_7* laterTargetEntry = func_ov025_021e1010((unsigned char*)combatants, combatantCount, laterTargetIndex);
                if (!laterTargetEntry) continue;
                PlanCombatantDestination_ov025_021e16c8(laterActorEntry, laterTargetEntry, cellMap, &actions[currentActionIndex], actionData, combatants, combatantCount);
                func_02049400((unsigned char*)laterActorEntry->pCombatant_8_, GetCombatantDestinationCell_020493c8((unsigned char*)laterTargetEntry->pCombatant_8_));
            }
        }
    }
    for (int i = 0; i < currentActionIndex; ++i) {
        func_ov025_021e110c(cellMap, combatants, combatantCount);
        earlierAction = &actions[i];
        if (!earlierAction->pFirstActor_10_ || !earlierAction->pFirstTarget_14_) continue;
        actorCount = func_ov000_021628c8(battleScene, i, actorIndices);
        for (int j = 0; j < actorCount; ++j) {
            int earlierActorIndex = actorIndices[j];
            unsigned char earlierSlot = earlierActorIndex;
            if (inline_ov025_021dffac(earlierSlot)) earlierSlot -= 0xbc;
            if (earlierSlot < 12) {
                if (plannedSlots[earlierSlot]) continue;
                plannedSlots[earlierSlot] = 1;
            }
            earlierActorEntry = func_ov025_021e1010((unsigned char*)combatants, combatantCount, earlierActorIndex);
            GameObject* earlierActor = gameState->GetCombatantByIndex(earlierActorIndex);
            if (!earlierActor || !earlierActorEntry || !func_ov025_021e1f40(earlierActor, targetIndex)) continue;
            unsigned char reservedCell = GetCombatantReservedCell_020493ec((unsigned char*)earlierActor);
            if (reservedCell < 81 && (!inline_ov025_021dffac_2(cellMap[reservedCell]) || cellMap[reservedCell] == func_ov025_021dfbd4(earlierActor->obj3D_.unknown_4_)))
                SetCombatantDestinationCell_020493b8((unsigned char*)earlierActor, reservedCell);
            else func_ov025_021e1d54(earlierActorEntry, cellMap);
            SetCombatantReservedCell_020493dc((unsigned char*)earlierActor, 0xff);
            int earlierTargetIndex = func_ov025_021e1f08((unsigned char*)earlierActor, (unsigned char*)earlierAction);
            GameObject* earlierTarget = gameState->GetCombatantByIndex(earlierTargetIndex);
            if (earlierTarget) func_02049400((unsigned char*)earlierActor, GetCombatantDestinationCell_020493c8((unsigned char*)earlierTarget));
        }
    }
    return 1;
}
