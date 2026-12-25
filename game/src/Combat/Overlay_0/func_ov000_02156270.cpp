#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

extern "C" int GetUnwinnableBattleKind_ov000_0215fc60(char* battle);
extern "C" int func_02053c6c(unsigned char* arg0);
extern "C" float GetEquipmentEvasionChance_02084f58(void* memberData);
extern "C" int GetSkillWeaponEvasionBonus_02085c08(unsigned char* memberData);
extern "C" int HasLearnedSkillEntry_02083b00(unsigned char* memberData, int skillEntryId);
extern "C" float func_ov000_02155a04(GameObject* arg0);
extern "C" GameObject* GetGameObjectByIndex_0200ff94(GameState* gameState, int index);
extern "C" int HasEvasionBuff_ov000_021563ec(GameObject* combatant);
extern "C" int HasRoughNTumble_ov000_02156404(GameObject* combatant);

struct Struct_02070b6c_4 {
    char unknown_0_[0x10];
    unsigned int unknown_10_0_ : 13;
    unsigned int unknown_11_5_ : 3;
};
struct Struct_02070b6c_3;
extern "C" struct Struct_02070b6c_4* FindMonsterBattleData_02070fd0(struct Struct_02070b6c_3* table, int monsterId);
extern "C" float GetMonsterChanceRate_02074988(int rateClass);

struct Struct_ov000_02156270 {
    char unknown_0_[0x8e18];
    char* pBattleSetup_8e18_;
};

// USA: GetCombatantEvasionChance_ov000_02156270
extern "C" ARM float GetCombatantEvasionChance_ov000_02156270(struct Struct_ov000_02156270* battle, int combatantIndex) {
    float evasionChance;
    if (GetUnwinnableBattleKind_ov000_0215fc60((char*)battle) != 0) {
        return 0.0f;
    }
    GameState* gameState = GameState::GetInstance();
    GameObject* combatant = GameState::GetInstance()->GetCombatantByIndex(combatantIndex);
    if (combatant == NULL) {
        return 0.0f;
    }
    int isPartyMember = (combatantIndex >= 0 && combatantIndex <= 3) ? 1 : 0;
    if (isPartyMember) {
        GameObject* member = GetPartyMemberBaseByIndex_0200ff1c(gameState, combatantIndex);
        if (member == NULL) {
            return 0.0f;
        }
        unsigned char* memberData = (unsigned char*)func_02053c6c((unsigned char*)member);
        if (memberData == NULL) {
            return 0.0f;
        }
        float baseChance = 2.0f;
        float equipmentEvasionChance = GetEquipmentEvasionChance_02084f58(memberData);
        float skillBonus = GetSkillWeaponEvasionBonus_02085c08(memberData);
        evasionChance = skillBonus + (baseChance + equipmentEvasionChance);
        if (HasLearnedSkillEntry_02083b00(memberData, 0xa6) && func_ov000_02155a04(combatant) < 0.08f) {
            evasionChance = evasionChance * baseChance;
        }
    } else {
        GameObject* monster = GetGameObjectByIndex_0200ff94(gameState, combatantIndex);
        if (monster == NULL) {
            return 0.0f;
        }
        struct Struct_02070b6c_4* battleData = FindMonsterBattleData_02070fd0(
            (struct Struct_02070b6c_3*)(battle->pBattleSetup_8e18_ + 0x684), monster->obj3D_.unknown_2_);
        evasionChance = GetMonsterChanceRate_02074988((signed char)battleData->unknown_11_5_);
    }
    if (HasEvasionBuff_ov000_021563ec(combatant)) {
        evasionChance = 2.0f * evasionChance;
    }
    if (HasRoughNTumble_ov000_02156404(combatant)) {
        return 50.0f;
    }
    return evasionChance;
}
