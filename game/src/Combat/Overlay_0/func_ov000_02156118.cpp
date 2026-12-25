#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct Struct_02070b6c_3;

struct Struct_ov000_02156118 {
    char unknown_0_[0x10];
    unsigned int unknown_10_0_ : 16;
    unsigned int blockClass_12_0_ : 3;
};

struct Struct_ov017_021d82e0 {
    char unknown_0_[0x8e18];
    char* pBattleSetup_8e18_;
};

extern "C" int GetUnwinnableBattleKind_ov000_0215fc60(char* battle);
extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState* gameState, int index);
extern "C" GameObject* GetGameObjectByIndex_0200ff94(GameState* gameState, int index);
extern "C" unsigned char* func_02053c6c(unsigned char* arg0);
extern "C" float GetEquipmentBlockChance_02084ee8(void* memberData);
extern "C" int GetSkillShieldBlockBonus_02085b88(unsigned char* memberData);
extern "C" Struct_ov000_02156118* FindMonsterBattleData_02070fd0(Struct_02070b6c_3* table, int monsterId);
extern "C" float GetMonsterChanceRate_02074988(int rateClass);
extern "C" int HasBlockChanceBuff_ov000_02156258(GameObject* combatant);

// USA: GetCombatantBlockChance_ov000_02156118
extern "C" ARM float GetCombatantBlockChance_ov000_02156118(Struct_ov017_021d82e0* battle, int combatantIndex) {
    if (GetUnwinnableBattleKind_ov000_0215fc60((char*)battle) != 0) {
        return 0;
    }
    GameState* gameState = GameState::GetInstance();
    GameObject* combatant = GameState::GetInstance()->GetCombatantByIndex(combatantIndex);
    if (combatant == 0) {
        return 0;
    }
    float blockChance;
    int isPartyMember = (combatantIndex >= 0 && combatantIndex <= 3) ? 1 : 0;
    if (isPartyMember) {
        GameObject* member = GetPartyMemberBaseByIndex_0200ff1c(gameState, combatantIndex);
        if (member == 0) {
            return 0;
        }
        unsigned char* memberData = func_02053c6c((unsigned char*)member);
        if (memberData == 0) {
            return 0;
        }
        if (*(short*)(memberData + 0x2cc) <= 0) {
            return 0;
        }
        float baseChance = 0.0f;
        float equipmentBlockChance = GetEquipmentBlockChance_02084ee8(memberData);
        int skillBonus = GetSkillShieldBlockBonus_02085b88(memberData);
        blockChance = skillBonus + (baseChance + equipmentBlockChance);
    } else {
        GameObject* monster = GetGameObjectByIndex_0200ff94(gameState, combatantIndex);
        if (monster == 0) {
            return 0;
        }
        Struct_ov000_02156118* battleData = FindMonsterBattleData_02070fd0((Struct_02070b6c_3*)(battle->pBattleSetup_8e18_ + 0x684), monster->obj3D_.unknown_2_);
        signed char blockClass = battleData->blockClass_12_0_;
        blockChance = GetMonsterChanceRate_02074988(blockClass);
    }
    if (HasBlockChanceBuff_ov000_02156258(combatant) != 0) {
        blockChance = 2.0f * blockChance;
    }
    return blockChance;
}
