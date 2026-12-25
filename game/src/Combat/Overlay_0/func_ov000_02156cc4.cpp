#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Util/Random.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct Struct_02000c9c_29 {
#if defined(jpn)
    char unknown_0_[0x144];
#else
    char unknown1_0_[0x150];
#endif
    unsigned char* pPartyMemberData_150_;
};

struct Struct_ov000_02156cc4 {
    char unknown_0_[4];
    unsigned int deftness_4_0_ : 10;
    unsigned int unknown_5_2_ : 22;
};

struct Struct_02085ab8 {
    char unknown_0_[8];
    unsigned int unknown_8_0_ : 29;
    unsigned int unknown_b_5_ : 1;
    unsigned int unknown_b_6_ : 2;
    char unknown_c_[0x14 - 0xc];
    unsigned int unknown_14_0_ : 21;
    unsigned int unknown_16_5_ : 7;
    unsigned int unknown_17_4_ : 4;
};

extern "C" unsigned char* func_02053c6c(unsigned char* arg0);
extern "C" int HasLearnedSkillEntry_02083b00(unsigned char* memberData, int skillEntryId);
extern "C" float GetEquipmentCritRate_02084e78(void* memberData);
extern "C" int GetSkillCritRateBonus_02085ab8(unsigned char* memberData, Struct_02085ab8* actionData);
float CalculateCritRate(int deftness, float accessoryBonus, float bookBonus, float skillBonus, unsigned char hitCount);
extern "C" float GetMonsterCritRate_020748f8(float actionCritScale, unsigned int hitCount);
extern "C" float func_ov000_02155a04(GameObject* arg0);

static inline unsigned char* inline_ov000_02156cc4(GameObject* arg0) {
    return ((Struct_02000c9c_29*)arg0)->pPartyMemberData_150_;
}

static inline int inline_ov000_02156cc4_2(int arg0) {
    return arg0 >= 0 && arg0 <= 3;
}

// USA: RollCriticalHit_ov000_02156cc4
extern "C" ARM int RollCriticalHit_ov000_02156cc4(struct Random* battle, int attackerIndex, Struct_02085ab8* actionData, int hitCount) {
    if (actionData->unknown_b_5_) {
        return 1;
    }
    GameState* gameState = GameState::GetInstance();
    float critRate;
    if (inline_ov000_02156cc4_2(attackerIndex)) {
        GameObject* member = GetPartyMemberBaseByIndex_0200ff1c(gameState, attackerIndex);
        unsigned char* memberData = func_02053c6c((unsigned char*)member);
        int deftness = ((Struct_ov000_02156cc4*)memberData)->deftness_4_0_;
        float equipmentCritRate = GetEquipmentCritRate_02084e78(memberData);
        float skillCritBonus = GetSkillCritRateBonus_02085ab8(memberData, actionData);
        critRate = CalculateCritRate(deftness, equipmentCritRate, skillCritBonus, actionData->unknown_16_5_ / 100.0f, (unsigned char)hitCount);
        if (HasLearnedSkillEntry_02083b00(inline_ov000_02156cc4(member), 0x11d)) {
            if (func_ov000_02155a04(member) < 0.25f) {
                critRate *= 2.0f;
            }
        }
    } else {
        critRate = GetMonsterCritRate_020748f8(actionData->unknown_16_5_ / 100.0f, (unsigned char)hitCount);
    }
    critRate = 100.0f * critRate;
    return NextRandomMax(battle, 10000) < (int)critRate;
}
