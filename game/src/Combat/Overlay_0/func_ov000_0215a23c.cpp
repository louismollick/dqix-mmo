#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct Random;
struct Struct_02088514;

struct Struct_ov000_02182b44 {
    short combatantIndices_0_[8];
};

struct Struct_ov000_0215a23c {
    char unknown_0_[4];
    unsigned short maxHP_4_;
};

struct Struct_ov000_0215a23c_2 {
    char unknown_0_[0x29c];
    unsigned int unknown_29c_0_ : 4;
    unsigned int weaponType_29c_4_ : 5;
    unsigned int unknown_29d_1_ : 23;
    char unknown_2a0_[0x2ac - 0x2a0];
    short weaponItemId_2ac_;
};

struct Struct_ov000_0215a23c_3 {
    char unknown_0_[0x138];
    Struct_ov000_0215a23c* pCurrentStats_138_;
#if defined(jpn)
    char unknown_13c_[0x144 - 0x13c];
#else
    char unknown1_13c_[0x150 - 0x13c];
#endif
    unsigned char* pMemberData_150_;
};

extern "C" {
extern const Struct_ov000_02182b44 gInitialAffectedCombatantIndices_ov000_02182b44;
extern const Struct_ov000_02182b44 gInitialSideCombatantIndices_ov000_02182b54;
void __clear(void* arg0, int arg1);
int CollectPartyCombatantIndices_ov000_0215e9fc(void* battle, short* indices, int maxCount, int filterFlags);
int CollectEnemyCombatantIndices_ov000_0215eb1c(void* battle, short* indices, int maxCount, int filterFlags);
void AddRoundEndHPOrMPAction_ov000_0215c758(void* battle, short* combatantIndices, int combatantCount, int changeKind, short* newValues, short* amounts,
                         unsigned long long* resultFlags);
short ApplyDamage_ov000_0215a004(void* battle, int attackerIndex, int targetIndex, int damage, unsigned long long* resultFlags, int action, int isCriticalHit, int defeatFlags);
int GetEnemyLevel_ov000_02159dbc(void* battle, int combatantIndex);
Struct_ov000_0215a23c_3* GetEnemyByIndex_0200fea4(GameState* gameState, int index);
Struct_ov000_0215a23c_2* func_02053c6c(Struct_ov000_0215a23c_3* arg0);
}

extern "C" int GetUnwinnableBattleKind_ov000_0215fc60(char* battle);
extern "C" int func_02085230(unsigned char* arg0);
extern "C" int func_ov000_02158324(GameObject* arg0);
extern "C" int func_ov000_0215830c(GameObject* arg0);
extern "C" int GetLevel_0202053c(void* gameObject);
extern "C" short HealCombatant_ov000_0215a16c(void* battle, int combatantIndex, int amount, short* healedAmount);
extern "C" short RestoreCombatantMP_ov000_0215a1d4(void* battle, int combatantIndex, int amount, short* restoredAmount);
extern "C" int HasLearnedSkillEntry_02083b00(unsigned char* memberData, int skillEntryId);
extern "C" int IsEnvenomated_02088514(Struct_02088514* stats);
float NextRandomFloatBetween(Random* random, float minimum, float maximum);

static inline Struct_ov000_0215a23c_3* inline_ov000_021537b8_2(int arg0) {
    GameState* var0 = GameState::GetInstance();
    return (Struct_ov000_0215a23c_3*)var0->GetCombatantByIndex(arg0);
}

static inline Struct_ov000_0215a23c_3* inline_ov000_0215a23c(int arg0) {
    GameState* var0 = GameState::GetInstance();
    return GetEnemyByIndex_0200fea4(var0, arg0);
}

// USA: ApplyRoundEndRecoveryAndPoison_ov000_0215a23c
extern "C" ARM void ApplyRoundEndRecoveryAndPoison_ov000_0215a23c(void* battle) {
    if (GetUnwinnableBattleKind_ov000_0215fc60((char*)battle) != 0) {
        return;
    }
    GameState* gameState = GameState::GetInstance();
    Struct_ov000_02182b44 affectedIndices = gInitialAffectedCombatantIndices_ov000_02182b44;
    short newValues[8];
    short amounts[8];
    unsigned long long resultFlags[8];
    __clear(newValues, sizeof(newValues));
    __clear(amounts, sizeof(amounts));
    __clear(resultFlags, sizeof(resultFlags));
    short* shownNewValues = newValues;
    short* changedIndices = affectedIndices.combatantIndices_0_;
    short* shownAmounts = amounts;
    unsigned long long* shownResultFlags = resultFlags;
    short changeCount = 0;
    Struct_ov000_02182b44 collectedIndices = gInitialSideCombatantIndices_ov000_02182b54;
    short* combatantIndices = collectedIndices.combatantIndices_0_;
    int combatantCount = CollectPartyCombatantIndices_ov000_0215e9fc(battle, combatantIndices, 8, 1);

    for (int i = 0; i < combatantCount; i++) {
        Struct_ov000_0215a23c_3* member = (Struct_ov000_0215a23c_3*)GetPartyMemberBaseByIndex_0200ff1c(gameState, combatantIndices[i]);
        if (member != 0) {
            int healAmount = 0;
            if (func_02085230(member->pMemberData_150_)) {
                healAmount += 0x19;
            }
            if (func_ov000_02158324((GameObject*)member)) {
                int statusHealAmount = 10;
                int halfLevel = GetLevel_0202053c(member) >> 1;
                if (halfLevel > 10) {
                    statusHealAmount = halfLevel;
                }
                healAmount += statusHealAmount;
            }
            if (healAmount > 0) {
                shownNewValues[changeCount] = HealCombatant_ov000_0215a16c(battle, combatantIndices[i], healAmount, &amounts[changeCount]);
                changedIndices[changeCount] = combatantIndices[i];
                resultFlags[changeCount] = 0;
                resultFlags[changeCount] |= 0x4000000000ULL;
                if (amounts[changeCount] > 0) {
                    changeCount++;
                }
            }
        }
    }
    if (changeCount > 0) {
        AddRoundEndHPOrMPAction_ov000_0215c758(battle, changedIndices, changeCount, 0, shownNewValues, shownAmounts, shownResultFlags);
    }

    changeCount = 0;
    for (int i = 0; i < combatantCount; i++) {
        Struct_ov000_0215a23c_3* member = (Struct_ov000_0215a23c_3*)GetPartyMemberBaseByIndex_0200ff1c(gameState, combatantIndices[i]);
        if (member == 0) {
            continue;
        }
        Struct_ov000_0215a23c_2* memberData = func_02053c6c(member);
        if (memberData == 0) {
            continue;
        }
        int restoreAmount = 0;
        if (func_ov000_0215830c((GameObject*)member)) {
            restoreAmount = GetLevel_0202053c(member) / 10;
            if (restoreAmount < 3) {
                restoreAmount = 3;
            }
        }
        if (HasLearnedSkillEntry_02083b00(member->pMemberData_150_, 0x3f) && memberData->weaponItemId_2ac_ > 0 && memberData->weaponType_29c_4_ == 3) {
            float maxSkillBonus = (float)(unsigned int)GetLevel_0202053c(member) / 10.0f;
            restoreAmount += (int)(1.0f + NextRandomFloatBetween((Random*)battle, 0.0f, maxSkillBonus));
        }
        if (restoreAmount > 0) {
            shownNewValues[changeCount] = RestoreCombatantMP_ov000_0215a1d4(battle, combatantIndices[i], restoreAmount, &amounts[changeCount]);
            changedIndices[changeCount] = combatantIndices[i];
            resultFlags[changeCount] |= 0x800000000ULL;
            if (amounts[changeCount] > 0) {
                changeCount++;
            }
        }
    }
    if (changeCount > 0) {
        AddRoundEndHPOrMPAction_ov000_0215c758(battle, changedIndices, changeCount, 1, shownNewValues, shownAmounts, shownResultFlags);
    }

    changeCount = 0;
    for (int i = 0; i < combatantCount; i++) {
        Struct_ov000_0215a23c_3* member = inline_ov000_021537b8_2(combatantIndices[i]);
        if (member != 0 && IsEnvenomated_02088514((Struct_02088514*)member->pCurrentStats_138_)) {
            int poisonDamage = member->pCurrentStats_138_->maxHP_4_ >> 4;
            if (poisonDamage > 999) {
                poisonDamage = 999;
            }
            if (poisonDamage <= 0) {
                poisonDamage = 1;
            }
            if (poisonDamage > 0) {
                resultFlags[changeCount] |= 2;
                shownNewValues[changeCount] = ApplyDamage_ov000_0215a004(battle, combatantIndices[i], combatantIndices[i], poisonDamage, &resultFlags[changeCount], 0, 0, 1);
                amounts[changeCount] = poisonDamage;
                changedIndices[changeCount] = combatantIndices[i];
                changeCount++;
            }
        }
    }
    if (changeCount > 0) {
        AddRoundEndHPOrMPAction_ov000_0215c758(battle, changedIndices, changeCount, 2, shownNewValues, shownAmounts, shownResultFlags);
    }

    combatantCount = CollectEnemyCombatantIndices_ov000_0215eb1c(battle, collectedIndices.combatantIndices_0_, 0x10, 1);
    for (int i = 0; i < combatantCount; i++) {
        Struct_ov000_0215a23c_3* enemy = inline_ov000_0215a23c(combatantIndices[i]);
        if (enemy != 0) {
            int restoreAmount = 0;
            short restoredAmount = 0;
            if (func_ov000_0215830c((GameObject*)enemy)) {
                restoreAmount = GetEnemyLevel_ov000_02159dbc(battle, combatantIndices[i]);
                if (restoreAmount < 3) {
                    restoreAmount = 3;
                }
            }
            RestoreCombatantMP_ov000_0215a1d4(battle, combatantIndices[i], restoreAmount, &restoredAmount);
        }
    }

    changeCount = 0;
    for (int i = 0; i < combatantCount; i++) {
        Struct_ov000_0215a23c_3* enemy = inline_ov000_021537b8_2(combatantIndices[i]);
        if (enemy != 0 && IsEnvenomated_02088514((Struct_02088514*)enemy->pCurrentStats_138_)) {
            int poisonDamage = enemy->pCurrentStats_138_->maxHP_4_ >> 4;
            if (poisonDamage > 999) {
                poisonDamage = 999;
            }
            if (poisonDamage <= 0) {
                poisonDamage = 1;
            }
            if (poisonDamage > 0) {
                resultFlags[changeCount] |= 2;
                shownNewValues[changeCount] = ApplyDamage_ov000_0215a004(battle, combatantIndices[i], combatantIndices[i], poisonDamage, &resultFlags[changeCount], 0, 0, 1);
                amounts[changeCount] = poisonDamage;
                changedIndices[changeCount] = combatantIndices[i];
                changeCount++;
            }
        }
    }
    if (changeCount > 0) {
        AddRoundEndHPOrMPAction_ov000_0215c758(battle, changedIndices, changeCount, 2, shownNewValues, shownAmounts, shownResultFlags);
    }
}
