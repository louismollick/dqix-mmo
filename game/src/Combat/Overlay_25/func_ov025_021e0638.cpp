#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "Combat/Main/BattleList.h"
#include "std_library_functions.h"

#if defined(jpn)
#define func_020c9be0 func_020cb6ac
#endif

#if defined(jpn)
enum { Enum_ov025_021e0638_668 = 0x218, Enum_ov025_021e0638_21976 = 0x57c8, Enum_ov025_021e0638_396 = 0x180, Enum_ov025_021e0638_3704 = 0xdf4 };
#else
enum { Enum_ov025_021e0638_668 = 0x29c, Enum_ov025_021e0638_21976 = 0x55d8, Enum_ov025_021e0638_396 = 0x18c, Enum_ov025_021e0638_3704 = 0xe78 };
#endif

struct Struct_0203d028_2 {
    int unknown_0_;
    int unknown_4_;
    struct Struct_0203d028_3* unknown_8_[0xe9];
};
struct Struct_0203d028_3 {
    unsigned short unknown_0_;
    char unknown_2_[0x132];
    struct BaseCombatStats* unknown_134_;
    struct ModifiableCombatStats* unknown_138_;
};

struct Combatant_02048c90;
struct Struct_02049410;
struct Struct_02048f64;
struct Struct_02048f64_2;
struct BattleAction_ov000_0215440c_2;
struct BattleAction_ov000_0215440c;

struct Struct_ov025_021e0638_11 {
    unsigned char combatantIndex_0_;
    unsigned char unknown_1_;
    char unknown_2_[6];
    unsigned char* pCombatant_8_;
};

struct Struct_ov025_021e0638_12 {
    unsigned char combatantCells_0_[12];
    Struct_ov025_021e0638_12* pNext_c_;
};

struct Struct_ov025_021e0638 {
    unsigned char cells_0_[16];
    unsigned char isCellSkipped_10_[16];
    unsigned char cellCount_20_;
};

struct Struct_ov025_021e0638_2 {
    void* unknown_0_;
    int unknown_4_;
    unsigned char unknown_8_[12];
    unsigned char unknown_14_;
};

struct Struct_ov025_021e0638_3 {
    unsigned char adjacentCells_0_[6];
};

struct Struct_ov025_021e0638_4 { int x_0_; int y_4_; int z_8_; };
struct Struct_ov025_021e0638_5 { int coordinates_0_[2]; };

struct Struct_ov025_021e0638_6 {
    char unknown_0_[8];
    unsigned char actorCount_8_;
    unsigned char targetCount_9_;
    char unknown_a_[6];
    unsigned char* pFirstActor_10_;
    unsigned char* pFirstTarget_14_;
    char unknown_18_[0x10];
};

struct Struct_ov025_021e0638_7 {
    char unknown_0_[0x8000];
    Struct_ov025_021e0638_6 actions_8000_[77];
};

struct Struct_ov025_021e0638_8 {
    char unknown_0_[0x21c];
    Struct_ov025_021e0638_7 actionBuffer_21c_;
    int actionCount_8e24_;
};

static inline Struct_ov025_021e0638_7* inline_ov025_021e0638(Struct_ov025_021e0638_8* arg0) { return &arg0->actionBuffer_21c_; }
static inline Struct_ov025_021e0638_6* inline_ov025_021e0638_2(Struct_ov025_021e0638_7* arg0) { return arg0->actions_8000_; }

struct Struct_ov025_021e0638_9 {
    char unknown_0_[0x10];
    unsigned int unknown_10_;
};

struct Struct_ov025_021e0638_10 {
    Struct_ov025_021e0638_4 start_0_;
    Struct_ov025_021e0638_4 end_c_;
    int radius_18_;
    unsigned char isSet_1c_;
};

extern "C" int CollectCombatantEntries_ov025_021e1048(void* battle, void* combatants);
extern "C" void func_ov025_021e20ec(void* arg0, SafeAllocator* arg1);
extern "C" int func_ov025_021e2148(void* arg0, int arg1, int arg2, void* arg3, int arg4);
extern "C" void func_ov025_021e120c(void* arg0, int arg1, int arg2, int arg3, int arg4);
extern "C" void func_020c9be0(void);
extern "C" void GetAdjacentCells_ov000_0216f82c(Struct_ov025_021e0638_3* outAdjacentCells, const int* cell);
extern "C" void GetCellPosition_ov000_0216f74c(Struct_ov025_021e0638_5* cell, const int* arg1);
struct Vector3i;
extern "C" void __clear(void* arg0, int arg1);

extern "C" void InitPathfinder_ov025_021e20d8(void* pathfinder);
extern "C" void ClearCombatantPath_02048c90(Combatant_02048c90*);
extern "C" int GetCombatantCell_020493a4(unsigned char*);
extern "C" int GetCombatantDestinationCell_020493c8(unsigned char*);
extern "C" int GetCombatantPathCellCount_02049444(unsigned char*);
extern "C" int IsCombatantOnBattlefield_02049ee8(unsigned char*);
extern "C" void func_ov025_021e2114(unsigned char*, void*, int);
extern "C" void SetCombatantPath_02049410(Struct_02049410*, void*, int);
extern "C" void func_02049a74(Struct_02048f64*);
extern "C" void StopCombatantSidestep_02049ae4(unsigned char*);
extern "C" void ClearCombatantSidestepAfterPath_0204950c(unsigned char*);
extern "C" void SetCombatantSidestepAfterPath_020494f8(unsigned char*);
extern "C" void ClearActionLine_02048994(void);
extern "C" Struct_ov025_021e0638_10* GetActionLine_020489b0(void);
extern "C" int func_02049ec0(unsigned char*);
extern "C" int IsCombatantFacingFixed_02048c10(unsigned char*);
extern "C" void func_020494c0(Struct_02048f64_2*);
extern "C" unsigned char* GetActionActor_ov000_02160094(BattleAction_ov000_0215440c_2*, int);
extern "C" unsigned char* GetActionTarget_ov000_021600f8(BattleAction_ov000_0215440c*, int);

static inline Struct_ov025_021e0638_12* inline_01ff8b48_2(Struct_ov025_021e0638_12* arg0, int arg1) {
    if (arg1 == 0) {
        return arg0;
    }
    Struct_ov025_021e0638_12* var0 = arg0->pNext_c_;
    for (int var1 = 0; var1 < arg1 - 1; var1++) {
        if (var0 == 0) {
            return 0;
        }
        var0 = var0->pNext_c_;
    }
    return var0;
}

// USA: PlanCombatantPaths_ov025_021e0638
extern "C" ARM void PlanCombatantPaths_ov025_021e0638(unsigned char* battleScene) {
    int combatantCount;
    Struct_ov025_021e0638_12* latestStep;
    GameState* gameState = GameState::GetInstance();
    Struct_ov025_021e0638_8* battle = *(Struct_ov025_021e0638_8**)(battleScene + Enum_ov025_021e0638_668);
    Struct_ov025_021e0638_6* action = &battle->actionBuffer_21c_.actions_8000_[*(int*)(battleScene + Enum_ov025_021e0638_21976)];
    Struct_ov025_021e0638_11 combatants[12];
    int actorIndices[60];
    unsigned char nearbyCells[0x51];
    Struct_ov025_021e0638_12 firstStep;
    Struct_ov025_021e0638_2 pathfinder;
    unsigned char blockedCells[12];
    unsigned char foundPath[16];
    unsigned char path[32];
    unsigned char sharedCells[6];
    Struct_ov025_021e0638_5 actorCellPosition;
    Struct_ov025_021e0638_5 actorCellPositionResult;
    int cell;
    int lastCell;
    Struct_ov025_021e0638_3 latestAdjacentCellsResult;
    int earlierCell;
    Struct_ov025_021e0638_3 earlierAdjacentCellsResult;
    Struct_ov025_021e0638_3 latestAdjacentCells;
    Struct_ov025_021e0638_3 earlierAdjacentCells;
    SafeAllocator* allocator = (SafeAllocator*)(battleScene + 0x30);

    allocator->Reset();
    combatantCount = CollectCombatantEntries_ov025_021e1048(battle, combatants);
    firstStep.pNext_c_ = 0;
    Struct_ov025_021e0638* walkPaths = (Struct_ov025_021e0638*)allocator->Allocate(combatantCount * 33);
    if (walkPaths == 0) {
        return;
    }
    for (int i = 0; i < combatantCount; i++) {
        ClearCombatantPath_02048c90((Combatant_02048c90*)combatants[i].pCombatant_8_);
        firstStep.combatantCells_0_[i] = GetCombatantCell_020493a4(combatants[i].pCombatant_8_);
        walkPaths[i].cellCount_20_ = 0;
        memset(walkPaths[i].isCellSkipped_10_, 0, 0x10);
    }
    InitPathfinder_ov025_021e20d8(&pathfinder);
    func_ov025_021e20ec(&pathfinder, allocator);
    int i;
    int hasMoved;
    int stepCount;
    int actorIndexCount;
    stepCount = 0;
    actorIndexCount = 0;
    hasMoved = 1;
    latestStep = &firstStep;
    for (i = *(int*)(battleScene + Enum_ov025_021e0638_21976); i < battle->actionCount_8e24_; i++) {
        unsigned char* actor = inline_ov025_021e0638_2(inline_ov025_021e0638(battle))[i].pFirstActor_10_;
        if (actor != 0) {
            actorIndices[actorIndexCount++] = *(unsigned short*)(actor + 0x20);
        }
    }
    Struct_ov025_021e0638_7* actionBuffer = &battle->actionBuffer_21c_;
    for (int i = 0; i < *(int*)(battleScene + Enum_ov025_021e0638_21976); i++) {
        Struct_ov025_021e0638_6* earlierAction = &actionBuffer->actions_8000_[i];
        if (earlierAction->pFirstActor_10_ != 0) {
            actorIndices[actorIndexCount++] = *(unsigned short*)(earlierAction->pFirstActor_10_ + 0x20);
        }
    }
    while (hasMoved) {
        hasMoved = 0;
        for (int i = 0; i < actorIndexCount; i++) {
            int actorIndex = actorIndices[i];
            int entryIndex;
            for (entryIndex = 0; entryIndex < combatantCount; entryIndex++) {
                if (actorIndex == combatants[entryIndex].combatantIndex_0_) {
                    goto found;
                }
            }
            entryIndex = -1;
found:
            if (entryIndex < 0 || combatantCount <= entryIndex) {
                continue;
            }
            unsigned char* combatant = combatants[entryIndex].pCombatant_8_;
            int destinationCell;
            int walkPathOffset = entryIndex * 33;
            unsigned char* walkCells = (unsigned char*)walkPaths + walkPathOffset;
            unsigned char walkCellCount = (&walkPaths->cellCount_20_)[walkPathOffset];
            if (walkCellCount >= 0x10) {
                continue;
            }
            int currentCell;
            if (walkCellCount != 0) {
                currentCell = walkCells[walkCellCount - 1];
            } else {
                currentCell = GetCombatantCell_020493a4(combatant);
            }
            destinationCell = GetCombatantDestinationCell_020493c8(combatant);
            if (currentCell == destinationCell) {
                continue;
            }
            unsigned char blockedCellCount = 0;
            for (int j = 0; j < combatantCount; j++) {
                unsigned char occupiedCell = latestStep->combatantCells_0_[j];
                if (destinationCell != occupiedCell) {
                    blockedCells[blockedCellCount++] = occupiedCell;
                }
            }
            func_ov025_021e2114((unsigned char*)&pathfinder, blockedCells, blockedCellCount);
            __clear(foundPath, 0x10);
            unsigned char foundPathCellCount = func_ov025_021e2148(&pathfinder, currentCell, destinationCell, foundPath, 0x10);
            if (foundPathCellCount < 2) {
                continue;
            }
            if (walkCellCount == 0) {
                walkCells[walkCellCount++] = latestStep->combatantCells_0_[entryIndex];
            }
            if (walkCellCount >= 0x10) {
                func_020c9be0();
            }
            unsigned char nextCell = foundPath[foundPathCellCount - 2];
            unsigned char newWalkCellCount = walkCellCount + 1;
            walkCells[walkCellCount] = nextCell;
            (&walkPaths->cellCount_20_)[walkPathOffset] = newWalkCellCount;
            latestStep->combatantCells_0_[entryIndex] = nextCell;
            if (newWalkCellCount > 2 && stepCount > 0) {
                unsigned char sharedCell;
                unsigned char lastWalkCell = walkCells[newWalkCellCount - 1];
                unsigned char earlierWalkCell = walkCells[newWalkCellCount - 3];
                int k;
                int j;
                int sharedCellCount;
                unsigned char earlierAdjacentCell;
                unsigned char sharedCellTotal;
                int isMiddleCellSkippable;
                int linkIndex;
                int sharedIndex;
                int comparedEntryIndex;
                Struct_ov025_021e0638_12* previousStep;
                earlierCell = earlierWalkCell;
                GetAdjacentCells_ov000_0216f82c(&earlierAdjacentCellsResult, &earlierCell);
                earlierAdjacentCells = earlierAdjacentCellsResult;
                lastCell = lastWalkCell;
                GetAdjacentCells_ov000_0216f82c(&latestAdjacentCellsResult, &lastCell);
                latestAdjacentCells = latestAdjacentCellsResult;
                sharedCellCount = 0;
                for (j = 0; j < 6; j++) {
                    earlierAdjacentCell = earlierAdjacentCells.adjacentCells_0_[j];
                    if (earlierAdjacentCell == 0xff) {
                        continue;
                    }
                    for (k = 0; k < 6; k++) {
                        unsigned char latestAdjacentCell = latestAdjacentCells.adjacentCells_0_[k];
                        if (latestAdjacentCell == 0xff) {
                            continue;
                        }
                        if (earlierAdjacentCell == latestAdjacentCell) {
                            sharedCells[sharedCellCount] = earlierAdjacentCell;
                            sharedCellCount++;
                        }
                    }
                }
                sharedCellTotal = sharedCellCount;
                if (stepCount - 1 == 0) {
                    previousStep = &firstStep;
                } else {
                    previousStep = firstStep.pNext_c_;
                    for (linkIndex = 0; linkIndex < stepCount - 2; linkIndex++) {
                        if (previousStep == 0) {
                            previousStep = 0;
                            break;
                        }
                        previousStep = previousStep->pNext_c_;
                    }
                }
                isMiddleCellSkippable = 0;
                for (sharedIndex = 0; sharedIndex < sharedCellTotal; sharedIndex++) {
                    isMiddleCellSkippable = 1;
                    comparedEntryIndex = 0;
                    sharedCell = sharedCells[sharedIndex];
                    for (; comparedEntryIndex < combatantCount; comparedEntryIndex++) {
                        if (comparedEntryIndex == i) {
                            continue;
                        }
                        if (sharedCell == previousStep->combatantCells_0_[comparedEntryIndex]) {
                            isMiddleCellSkippable = 0;
                            break;
                        }
                    }
                    if (isMiddleCellSkippable == 0) {
                        break;
                    }
                }
                if (isMiddleCellSkippable != 0) {
                    unsigned char* skippedCell = (unsigned char*)((unsigned int)walkPaths + walkPathOffset);
                    skippedCell += newWalkCellCount - 2;
                    skippedCell[0x10] = 1;
                }
            }
            hasMoved = 1;
        }
        Struct_ov025_021e0638_12* stepCopy = (Struct_ov025_021e0638_12*)allocator->Allocate(0x10);
        if (stepCopy == 0) {
            break;
        }
        memcpy(stepCopy, latestStep, 0x10);
        stepCopy->pNext_c_ = 0;
        Struct_ov025_021e0638_12* tailStep = latestStep->pNext_c_;
        if (tailStep == 0) {
            latestStep->pNext_c_ = stepCopy;
        } else {
            while (tailStep->pNext_c_ != 0) {
                tailStep = tailStep->pNext_c_;
            }
            tailStep->pNext_c_ = stepCopy;
        }
        stepCount++;
        latestStep = stepCopy;
    }
    for (int i = 0; i < combatantCount; i++) {
        unsigned char pathCellCount = 0;
        for (int j = 0; j < walkPaths[i].cellCount_20_; j++) {
            if (walkPaths[i].isCellSkipped_10_[j] == 0) {
                path[pathCellCount++] = walkPaths[i].cells_0_[j];
            }
        }
        SetCombatantPath_02049410((Struct_02049410*)combatants[i].pCombatant_8_, path, pathCellCount);
    }
    for (int i = 0; i < combatantCount; i++) {
        int isSidestepBarred = 0;
        unsigned char* partyMember = (unsigned char*)(Struct_0203d028_3*)GetPartyMemberBaseByIndex_0200ff1c(gameState, *(short*)(combatants[i].pCombatant_8_ + 4));
        if (partyMember != 0 && (*(unsigned int*)(partyMember + Enum_ov025_021e0638_396) & 1)) {
            isSidestepBarred = 1;
        }
        if (IsCombatantOnBattlefield_02049ee8(combatants[i].pCombatant_8_) != 0 && isSidestepBarred == 0 && battleScene[Enum_ov025_021e0638_3704] != 0) {
            func_02049a74((Struct_02048f64*)combatants[i].pCombatant_8_);
        } else {
            StopCombatantSidestep_02049ae4(combatants[i].pCombatant_8_);
        }
        ClearCombatantSidestepAfterPath_0204950c(combatants[i].pCombatant_8_);
    }
    for (int i = 0; i < actorIndexCount; i++) {
        unsigned char* combatant = (unsigned char*)gameState->GetCombatantByIndex(actorIndices[i]);
        if (combatant != 0 && GetCombatantPathCellCount_02049444(combatant) != 0) {
            StopCombatantSidestep_02049ae4(combatant);
            SetCombatantSidestepAfterPath_020494f8(combatant);
        }
    }
    for (int i = 0; i < action->actorCount_8_; i++) {
        if (action->pFirstActor_10_ != 0) {
            unsigned char* combatant = (unsigned char*)gameState->GetCombatantByIndex(*(unsigned short*)(action->pFirstActor_10_ + i * 0x34 + 0x20));
            if (combatant != 0) {
                StopCombatantSidestep_02049ae4(combatant);
                ClearCombatantSidestepAfterPath_0204950c(combatant);
            }
        }
    }
    for (int i = 0; i < action->targetCount_9_; i++) {
        if (action->pFirstTarget_14_ != 0) {
            unsigned char* combatant = (unsigned char*)gameState->GetCombatantByIndex(*(short*)(action->pFirstTarget_14_ + i * 0x24 + 0xe));
            if (combatant != 0) {
                StopCombatantSidestep_02049ae4(combatant);
                ClearCombatantSidestepAfterPath_0204950c(combatant);
            }
        }
    }
    for (int i = 0; i < action->targetCount_9_; i++) {
        if (action->pFirstTarget_14_ != 0) {
            unsigned char* combatant = (unsigned char*)gameState->GetCombatantByIndex(*(short*)(action->pFirstTarget_14_ + i * 0x24 + 0xe));
            if (combatant != 0) {
                memset(nearbyCells, 0, 0x51);
                Struct_ov025_021e0638_9* enemyRecord = 0;
                int ringCount = 1;
                if (*(unsigned short*)combatant & 0x400) {
                    enemyRecord = *(Struct_ov025_021e0638_9**)(combatant + 0x148);
                }
                if (enemyRecord != 0) {
                    unsigned int extraRingCount = (enemyRecord->unknown_10_ << 1) >> 0x1e;
                    if (extraRingCount != 0) {
                        ringCount += extraRingCount;
                    }
                }
                func_ov025_021e120c(nearbyCells, GetCombatantCell_020493a4(combatant), 1, ringCount & 0xff, 0);
                for (int j = 0; j < combatantCount; j++) {
                    int destinationCell = GetCombatantDestinationCell_020493c8(combatants[j].pCombatant_8_);
                    if (destinationCell < 0x51 && nearbyCells[destinationCell] == 1) {
                        StopCombatantSidestep_02049ae4(combatant);
                        ClearCombatantSidestepAfterPath_0204950c(combatant);
                    }
                }
            }
        }
    }
    ClearActionLine_02048994();
    unsigned char* actor = GetActionActor_ov000_02160094((BattleAction_ov000_0215440c_2*)action, 0);
    unsigned char* target = GetActionTarget_ov000_021600f8((BattleAction_ov000_0215440c*)action, 0);
    if (actor != 0 && target != 0) {
        unsigned char* actorCombatant = (unsigned char*)gameState->GetCombatantByIndex(*(unsigned short*)(actor + 0x20));
        unsigned char* targetCombatant = (unsigned char*)gameState->GetCombatantByIndex(*(short*)(target + 0xe));
        if (actorCombatant != 0 && targetCombatant != 0) {
            unsigned int actorCell = GetCombatantDestinationCell_020493c8(actorCombatant);
            if (actorCell >= 0x51) {
                actorCell = GetCombatantCell_020493a4(actorCombatant);
            }
            if (actorCell < 0x51) {
                cell = actorCell;
                GetCellPosition_ov000_0216f74c(&actorCellPositionResult, &cell);
                actorCellPosition = actorCellPositionResult;
                Struct_ov025_021e0638_4 lineStart;
                __clear(&lineStart, 0xc);
                lineStart.x_0_ = actorCellPosition.coordinates_0_[0];
                lineStart.z_8_ = actorCellPosition.coordinates_0_[1];
                Struct_ov025_021e0638_4 lineEnd = *(Struct_ov025_021e0638_4*)(targetCombatant + 0x44);
                lineEnd.y_4_ = 0;
                Struct_ov025_021e0638_10* actionLine = GetActionLine_020489b0();
                *(Vector3i*)&actionLine->start_0_ = *(Vector3i const*)&lineStart;
                *(Vector3i*)&actionLine->end_c_ = *(Vector3i const*)&lineEnd;
                actionLine->radius_18_ = ((Object3D*)actorCombatant)->GetRadius() >> 1;
                actionLine->isSet_1c_ = 1;
            }
        }
    }
    for (int i = 0; i < combatantCount; i++) {
        unsigned char* combatant = combatants[i].pCombatant_8_;
        if (IsCombatantOnBattlefield_02049ee8(combatant) != 0 && GetCombatantPathCellCount_02049444(combatant) == 0 && func_02049ec0(combatant) != 0
            && (*(unsigned int*)(*(unsigned char**)(combatant + 0x138) + 0x14) & 1) == 0 && battleScene[Enum_ov025_021e0638_3704] != 0
            && IsCombatantFacingFixed_02048c10(combatant) == 0) {
            func_020494c0((Struct_02048f64_2*)combatant);
        }
    }
}
