#include "Resource/ActionDataTables.h"
#include <globaldefs.h>
#include "GameState/GameState.h"
#include "std_library_functions.h"

struct Struct_ov025_021e16c8 { char unknown_0_[0x10]; unsigned int unknown_10_; };
struct Struct_ov025_021e16c8_2 : GameObject { char unknown_13c_[0xc]; Struct_ov025_021e16c8* pMonsterBattleData_148_; };
struct Struct_ov025_021e16c8_3 { unsigned char combatantIndex_0_, cellMark_1_; char unknown_2_[6]; Struct_ov025_021e16c8_2* pCombatant_8_; };
struct Struct_ov025_021e16c8_4 { char unknown_0_[0x20]; unsigned short combatantIndex_20_; char unknown_22_[0xe]; Struct_ov025_021e16c8_4* pNext_30_; };
struct Struct_ov025_021e16c8_5 { short actionId_0_; char unknown_2_[0xe]; Struct_ov025_021e16c8_4* pFirstActor_10_; };
struct Struct_ov025_021e16c8_6 { char unknown_0_[0x18]; unsigned int unknown_18_; };
struct Struct_ov025_021e16c8_7 { unsigned char unknown_0_[6]; };
struct Struct_01ff8b48_16 { int unknown_0_[3]; int unknown_c_; };
inline int* inline_ov025_021dcf14() { static Struct_01ff8b48_16 s __attribute__((aligned(4))); return &s.unknown_c_; }
extern "C" void func_ov025_021e169c(unsigned char*, int);
extern "C" unsigned char GetCombatantCell_020493a4(unsigned char*);
extern "C" unsigned int GetCombatantDestinationCell_020493c8(unsigned char*);
extern "C" unsigned int GetCombatantReservedCell_020493ec(unsigned char*);
extern "C" void SetCombatantDestinationCell_020493b8(unsigned char*, unsigned char);
extern "C" void SetCombatantReservedCell_020493dc(unsigned char*, unsigned char);
extern "C" void SetCombatantTarget_02049458(unsigned char*, unsigned char);
extern "C" int FindNearestCell_ov025_021e1540(int);
extern "C" void GetAdjacentCells_ov000_0216f82c(Struct_ov025_021e16c8_7*, const int*);
extern "C" void func_ov025_021e1ff4(Struct_ov025_021e16c8_7*, int, unsigned char*, Struct_ov025_021e16c8_2*, Struct_ov025_021e16c8_2*, void*, void*);
extern "C" void func_ov025_021e120c(unsigned char*, int, unsigned char, unsigned char, int);
extern "C" void MarkSurroundingCells_ov025_021e12f8(unsigned char*, int, int, unsigned char, int, int);
extern "C" void func_ov025_021e13e0(unsigned char*, Struct_ov025_021e16c8_3*);
extern "C" unsigned int func_ov025_021e161c(int, int, unsigned char*, int);
extern "C" void func_ov025_021e1c20(int, unsigned char*, unsigned char*, int, void*, void*, Struct_ov025_021e16c8_3*);
extern "C" unsigned char FindNearestCellInList_ov025_021e1480(int, unsigned char*, int);
extern "C" Struct_ov025_021e16c8_6* FindActionData_02079e2c(char*, int);

static inline int inline_ov025_021e16c8(Struct_ov025_021e16c8_3* arg0) { return arg0->pCombatant_8_->obj3D_.unknown_4_; }
static inline void inline_ov025_021e120c_2(unsigned char* arg0, unsigned int arg1, unsigned char arg2) {
    if (arg1 < 81) arg0[arg1] = arg2;
}

// USA: PlanCombatantDestination_ov025_021e16c8
extern "C" ARM void PlanCombatantDestination_ov025_021e16c8(Struct_ov025_021e16c8_3* combatantEntry, Struct_ov025_021e16c8_3* targetEntry, unsigned char* cellMap,
    Struct_ov025_021e16c8_5* action, Struct_ov025_021e16c8_6* actionData, void* combatants, void* combatantCount) {
    unsigned char cellDistances[81];
    unsigned char targetDistances[81];
    unsigned char nearDistances[81];
    // A large target can produce more than six inner and twelve outer cells.
    // ARM reads the outer list twelve bytes after the inner start. Keep its
    // write order, including overlap, inside one bounded array.
    unsigned char innerCells[12 + 81];
    unsigned char* outerCells = innerCells + 12;
    Struct_ov025_021e16c8_7 blockedCells;
    Struct_ov025_021e16c8_7 adjacentCells;
    func_ov025_021e169c(cellMap, combatantEntry->cellMark_1_);
    memcpy(cellDistances, cellMap, 81);
    memset(targetDistances, 0, 81);
    int isActor = 0;
    for (Struct_ov025_021e16c8_4* actor = action->pFirstActor_10_; actor; actor = actor->pNext_30_) {
        if (actor->combatantIndex_20_ == inline_ov025_021e16c8(combatantEntry)) { isActor = 1; break; }
    }
    unsigned int targetCell = GetCombatantCell_020493a4((unsigned char*)targetEntry->pCombatant_8_);
    if (!isActor) {
        targetCell = GetCombatantReservedCell_020493ec((unsigned char*)targetEntry->pCombatant_8_);
        if (targetCell == 255) targetCell = GetCombatantDestinationCell_020493c8((unsigned char*)targetEntry->pCombatant_8_);
        if (targetCell == 255) targetCell = GetCombatantCell_020493a4((unsigned char*)targetEntry->pCombatant_8_);
    } else {
        int targetNearestCell = FindNearestCell_ov025_021e1540(targetEntry->combatantIndex_0_);
        GetAdjacentCells_ov000_0216f82c(&adjacentCells, &targetNearestCell);
        blockedCells = adjacentCells;
        func_ov025_021e1ff4(&blockedCells, 6, cellMap, combatantEntry->pCombatant_8_, targetEntry->pCombatant_8_, combatants, combatantCount);
    }
    Struct_ov025_021e16c8* targetMonsterBattleData = 0;
    int wantedDistance = 2;
    int firstRing = 1;
    if (targetEntry->pCombatant_8_->obj3D_.unknown_0_ & 0x400) targetMonsterBattleData = targetEntry->pCombatant_8_->pMonsterBattleData_148_;
    if (targetMonsterBattleData) {
        unsigned int extraRingCount = (targetMonsterBattleData->unknown_10_ << 1) >> 30;
        if (extraRingCount) { wantedDistance += extraRingCount; firstRing += extraRingCount; }
    }
    func_ov025_021e120c(cellDistances, targetCell, wantedDistance, firstRing, 0);
    if (isActor) {
        func_ov025_021e120c(targetDistances, targetCell, wantedDistance, firstRing, 0);
        inline_ov025_021e120c_2(targetDistances, targetCell, targetEntry->cellMark_1_);
        unsigned int fillRadius = 0;
        if (targetMonsterBattleData) {
            unsigned int extraRingCount = (targetMonsterBattleData->unknown_10_ << 1) >> 30;
            if (extraRingCount) fillRadius = extraRingCount;
        }
        MarkSurroundingCells_ov025_021e12f8(targetDistances, targetCell, targetEntry->cellMark_1_, fillRadius, (unsigned char)firstRing, 0);
    }
    if (targetMonsterBattleData) {
        unsigned int extraRingCount = (targetMonsterBattleData->unknown_10_ << 1) >> 30;
        if (extraRingCount) MarkSurroundingCells_ov025_021e12f8(cellDistances, targetCell, combatantEntry->cellMark_1_, extraRingCount, 0, 0);
    }
    int isInPlace = 0;
    if (isActor) {
        int currentDistance = cellDistances[GetCombatantCell_020493a4((unsigned char*)combatantEntry->pCombatant_8_)];
        if ((actionData->unknown_18_ << 16) >> 28 == 2) {
            if (wantedDistance == currentDistance) isInPlace = 1;
        } else if (currentDistance > 0 && currentDistance <= wantedDistance) {
            isInPlace = 1;
            if (wantedDistance - 1 == cellDistances[GetCombatantCell_020493a4((unsigned char*)combatantEntry->pCombatant_8_)]) {
                int flagValue = 1;
                int* flag = inline_ov025_021dcf14();
                *flag = flagValue;
            }
        }
    } else if (wantedDistance == cellDistances[GetCombatantCell_020493a4((unsigned char*)combatantEntry->pCombatant_8_)]) isInPlace = 1;
    if (isInPlace) {
        func_ov025_021e13e0(cellMap, combatantEntry);
        if (isActor) {
            unsigned int reservedCell = func_ov025_021e161c(GetCombatantCell_020493a4((unsigned char*)combatantEntry->pCombatant_8_), targetCell, cellDistances, wantedDistance);
            if (reservedCell != 255) {
                SetCombatantReservedCell_020493dc((unsigned char*)combatantEntry->pCombatant_8_, reservedCell);
                inline_ov025_021e120c_2(cellMap, (unsigned char)reservedCell, combatantEntry->cellMark_1_);
            }
            func_ov025_021e1c20(GetCombatantCell_020493a4((unsigned char*)combatantEntry->pCombatant_8_), cellMap, targetDistances, wantedDistance, combatants, combatantCount, combatantEntry);
        }
        return;
    }
    unsigned char innerCellCount = 0;
    unsigned char outerCellCount = 0;
    for (int i = 0; i < 81; ++i) {
        if (cellDistances[i] == wantedDistance - 1) innerCells[innerCellCount++] = i;
        else if (cellDistances[i] == wantedDistance) outerCells[outerCellCount++] = i;
    }
    unsigned char destinationCell = 255;
    if (outerCellCount == 1) destinationCell = outerCells[0];
    else if (outerCellCount > 1) destinationCell = FindNearestCellInList_ov025_021e1480(GetCombatantCell_020493a4((unsigned char*)combatantEntry->pCombatant_8_), outerCells, outerCellCount);
    else if (innerCellCount == 1) destinationCell = innerCells[0];
    else if (innerCellCount > 1) destinationCell = FindNearestCellInList_ov025_021e1480(GetCombatantCell_020493a4((unsigned char*)combatantEntry->pCombatant_8_), innerCells, innerCellCount);
    if (isActor) {
        Struct_ov025_021e16c8_6* currentActionData = FindActionData_02079e2c((char*)GetActionTables_020797dc(), action->actionId_0_);
        if (currentActionData && (currentActionData->unknown_18_ << 16) >> 28 != 2) {
            memset(nearDistances, 0, 81);
            func_ov025_021e120c(nearDistances, targetCell, 1, firstRing, 0);
            int currentCell = GetCombatantCell_020493a4((unsigned char*)combatantEntry->pCombatant_8_);
            if ((currentCell < 81 && nearDistances[currentCell] == 1) || targetCell == currentCell) destinationCell = (unsigned char)currentCell;
        }
    }
    if (destinationCell >= 81) destinationCell = GetCombatantCell_020493a4((unsigned char*)combatantEntry->pCombatant_8_);
    SetCombatantDestinationCell_020493b8((unsigned char*)combatantEntry->pCombatant_8_, destinationCell);
    if (destinationCell < 81) inline_ov025_021e120c_2(cellMap, destinationCell, combatantEntry->cellMark_1_);
    if (isActor) {
        unsigned int reservedCell = func_ov025_021e161c(destinationCell, targetCell, cellDistances, wantedDistance);
        if (reservedCell != 255) {
            SetCombatantReservedCell_020493dc((unsigned char*)combatantEntry->pCombatant_8_, reservedCell);
            inline_ov025_021e120c_2(cellMap, (unsigned char)reservedCell, combatantEntry->cellMark_1_);
        }
    }
    if (isActor) func_ov025_021e1c20(destinationCell, cellMap, targetDistances, wantedDistance, combatants, combatantCount, combatantEntry);
    SetCombatantTarget_02049458((unsigned char*)combatantEntry->pCombatant_8_, targetEntry->combatantIndex_0_);
}
