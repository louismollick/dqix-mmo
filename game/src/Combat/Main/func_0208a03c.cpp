#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Grotto/Main/ActiveGrottoClass.h"

struct Struct_0208a03c;
struct Struct_0208a03c_3 {
    struct Struct_0208a03c* pBattle_0_;
};

struct Struct_0208a03c_4 {
    char unknown_0_[0x10];
    unsigned int unknown_10_0_ : 20;
    unsigned int limitedActionMask_12_4_ : 6;
    unsigned int unknown_13_2_ : 6;
    char unknown_14_[4];
    unsigned short actionIds_18_[6];
};

struct Struct_0208a03c_5 {
    char unknown_0_[2];
    unsigned short currMP_2_;
    char unknown_4_[0x10];
    unsigned int statusFlags_14_;
    char unknown_18_[0x24];
    unsigned char unknown_3c_0_ : 3;
    unsigned char hasSpellFailed_3c_3_ : 1;
    unsigned char unknown_3c_4_ : 1;
    unsigned char hasActionFailed_3c_5_ : 1;
};

struct Struct_0208a03c_6 {
    char unknown_0_[2];
    short monsterId_2_;
    char unknown_4_[0x134];
    struct Struct_0208a03c_5* pCurrentStats_138_;
    char unknown_13c_[0xc];
    struct Struct_0208a03c_4* pMonsterBattleData_148_;
    char unknown_14c_[0x30];
    unsigned char groupIndex_17c_;
};

struct Struct_0208a03c_7 {
    char unknown_0_[8];
    unsigned int mpCost_8_0_ : 8;
    unsigned int unknown_9_0_ : 24;
    char unknown_c_[4];
    unsigned int flags_10_;
    char unknown_14_[4];
    unsigned int unknown_18_0_ : 5;
    unsigned int effectType_18_5_ : 7;
    unsigned int unknown_19_4_ : 20;
};

struct Struct_0208a03c_2 {
    char unknown_0_[0x25];
    unsigned char isLegacyMapBoss_25_;
};

struct Struct_0208a03c {
    char unknown_0_[0x8e18];
    struct Struct_0208a03c_2* pBattleSetup_8e18_;
    char unknown_8e1c_[4];
    int turnCount_8e20_;
    char unknown_8e24_[0x25];
    unsigned char surpriseSide_8e49_;
};

extern "C" struct Struct_0208a03c_6* GetEnemyByIndex_0200fea4(GameState*, int);
extern "C" void* GetActionTables_020797dc(void);
extern "C" int IsInGrotto_020117f0(GameState*);
extern "C" char* GetZone3D_02012fe4(void);
extern "C" struct Struct_0208a03c_7* FindActionData_02079e2c(char* actionTables, int actionId);
extern "C" int GetEnemyActionChoiceTiming_ov000_02159d94(void* battle, int enemyIndex);
extern "C" void func_ov024_021f66c0(int* arg0);
extern "C" int func_ov024_021f66cc(int* arg0, struct Struct_0208a03c* arg1, int arg2, int arg3, int* arg4, int arg5);

#if defined(jpn)
enum { Enum_0208a03c_9196 = 0x240c };
#else
enum { Enum_0208a03c_9196 = 0x23ec };
#endif

// USA: TryChooseEnemyActionSlot_0208a03c
extern "C" ARM int TryChooseEnemyActionSlot_0208a03c(Struct_0208a03c_3* actionChooser, unsigned char slotIndex, unsigned short actorIndex, int* targetCount, int targetIndices) {
    GameState* gameState = GameState::GetInstance();
    struct Struct_0208a03c_6* enemy = GetEnemyByIndex_0200fea4(gameState, actorIndex);
    char* actionTables = (char*)GetActionTables_020797dc();
    struct Struct_0208a03c_4* monsterBattleData = enemy->pMonsterBattleData_148_;
    if (actionChooser->pBattle_0_->surpriseSide_8e49_ == 2 && actionChooser->pBattle_0_->turnCount_8e20_ == 0 && enemy->pMonsterBattleData_148_->actionIds_18_[slotIndex] == 0xe1) {
        return 0;
    }
    unsigned int limitedActionMask = monsterBattleData->limitedActionMask_12_4_;
    unsigned char* usedActionMask = (unsigned char*)actionChooser->pBattle_0_ + 0x81bf + (short)enemy->groupIndex_17c_ * 0x18;
    if (limitedActionMask & (1 << slotIndex)) {
        if (*usedActionMask & (1 << slotIndex)) {
            return 0;
        }
    }
    char* zone = GetZone3D_02012fe4();
    if (IsInGrotto_020117f0(gameState) && actionChooser->pBattle_0_->pBattleSetup_8e18_->isLegacyMapBoss_25_ != 0) {
        char* detailedData = (char*)((ActiveGrottoClass*)(zone + Enum_0208a03c_9196))->GetDetailedData();
        short monsterId = enemy->monsterId_2_;
        unsigned short alternateId = ((DetailedTreasureMapData::LegacyBossMapData*)(detailedData + 0x4c))->MaybeGetCurrentAlternateID();
        if (alternateId == monsterId) {
            if (!((DetailedTreasureMapData::LegacyBossMapData*)(detailedData + 0x4c))->CanUseLevelUpMove(monsterBattleData->actionIds_18_[slotIndex])) {
                return 0;
            }
        }
    }
    struct Struct_0208a03c_7* actionData = FindActionData_02079e2c(actionTables, (short)monsterBattleData->actionIds_18_[slotIndex]);
    int isMPCheckDone = 0;
    int actionChoiceTiming = GetEnemyActionChoiceTiming_ov000_02159d94(actionChooser->pBattle_0_, (short)actorIndex);
    int isSpellMPChecked;
    unsigned int actionFlags = actionData->flags_10_;
    if (actionFlags & 1) {
        isSpellMPChecked = 0;
        if (actionChoiceTiming == 2) {
            isSpellMPChecked = 1;
        } else if (actionChoiceTiming == 1) {
            if (enemy->pCurrentStats_138_->hasSpellFailed_3c_3_) {
                isSpellMPChecked = 1;
            }
        }
        if (isSpellMPChecked) {
            struct Struct_0208a03c_5* statsForSpell = enemy->pCurrentStats_138_;
            if (statsForSpell->statusFlags_14_ & 0x100) {
                return 0;
            }
            unsigned int currMPForSpell = statsForSpell->currMP_2_;
            if (currMPForSpell == 0) {
                if (actionData->mpCost_8_0_ != 0) {
                    return 0;
                }
            }
            if (actionData->mpCost_8_0_ < 0xff && currMPForSpell < actionData->mpCost_8_0_) {
                return 0;
            }
        }
        isMPCheckDone = 1;
    }
    if (actionFlags & 2) {
        int isFlaggedActionMPChecked = 0;
        if (actionChoiceTiming == 2) {
            isFlaggedActionMPChecked = 1;
        } else if (actionChoiceTiming == 1) {
            if (enemy->pCurrentStats_138_->unknown_3c_4_) {
                isFlaggedActionMPChecked = 1;
            }
        }
        if (isFlaggedActionMPChecked) {
            struct Struct_0208a03c_5* statsForFlaggedAction = enemy->pCurrentStats_138_;
            unsigned int currMPForFlaggedAction = statsForFlaggedAction->currMP_2_;
            if (currMPForFlaggedAction == 0) {
                if (actionData->mpCost_8_0_ != 0) {
                    return 0;
                }
            }
            if (actionData->mpCost_8_0_ < 0xff && currMPForFlaggedAction < actionData->mpCost_8_0_) {
                return 0;
            }
        }
        isMPCheckDone = 1;
    }
    if (!isMPCheckDone) {
        int isUnflaggedActionMPChecked = 0;
        if (actionChoiceTiming == 2) {
            isUnflaggedActionMPChecked = 1;
        } else if (actionChoiceTiming == 1) {
            if (enemy->pCurrentStats_138_->hasActionFailed_3c_5_) {
                isUnflaggedActionMPChecked = 1;
            }
        }
        if (isUnflaggedActionMPChecked) {
            struct Struct_0208a03c_5* statsForUnflaggedAction = enemy->pCurrentStats_138_;
            unsigned int currMPForUnflaggedAction = statsForUnflaggedAction->currMP_2_;
            if (currMPForUnflaggedAction == 0) {
                if (actionData->mpCost_8_0_ != 0) {
                    return 0;
                }
            }
            if (actionData->mpCost_8_0_ < 0xff && currMPForUnflaggedAction < actionData->mpCost_8_0_) {
                return 0;
            }
        }
    }
    int targetSelector;
    func_ov024_021f66c0(&targetSelector);
    if (!func_ov024_021f66cc(&targetSelector, actionChooser->pBattle_0_, monsterBattleData->actionIds_18_[slotIndex], actorIndex, targetCount, targetIndices)) {
        return 0;
    }
    if (actionData->effectType_18_5_ != 0x22) {
        *usedActionMask |= 1 << slotIndex;
    } else {
        *usedActionMask = 0;
    }
    return 1;
}
