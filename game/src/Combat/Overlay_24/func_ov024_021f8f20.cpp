#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Combat/Main/BattleList.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

extern "C" void* func_02053c6c(unsigned char* arg0);

struct Struct_ov024_021f8f20;
typedef void (Struct_ov024_021f8f20::*Type_ov024_021f8f20)(unsigned short id, GameObject* combatant, unsigned short* state);
struct Struct_ov024_021ff054 { Type_ov024_021f8f20 tacticMethods_0_[6]; };

struct Struct_ov024_021f8f20 {
    int pBattle_0_;
    short memberIndex_4_;
    unsigned char tactic_6_;
    char unknown_7_[0x124 - 0x7];
    float hpRatioThreshold_124_;
};

extern "C" void CommandAttackOnWeakestEnemy_ov024_021f8628(Struct_ov024_021f8f20* tacticAI, unsigned short memberIndex, GameObject* partyMember, unsigned short* chosenActionId);
extern "C" void PrepareTacticAI_ov024_021f7478(Struct_ov024_021f8f20* tacticAI);

extern Struct_ov024_021ff054 data_ov024_021ff054;
extern Type_ov024_021f8f20 gNullMemberFunctionPointer_020e6d5c;

// USA: RunPartyMemberTactic_ov024_021f8f20
extern "C" ARM void RunPartyMemberTactic_ov024_021f8f20(Struct_ov024_021f8f20* tacticAI, int battle, int memberIndex, unsigned short* plannedAction) {
    GameObject* partyMember = GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), memberIndex);
    void* memberData = func_02053c6c((unsigned char*)partyMember);
    if (*plannedAction != 1) {
        return;
    }
    tacticAI->pBattle_0_ = battle;
    tacticAI->memberIndex_4_ = memberIndex;
#if defined(jpn)
    unsigned char tactic = (signed char)*(int*)((char*)memberData + 0x8b4);
#else
    unsigned char tactic = (signed char)*(int*)((char*)memberData + 0x94c);
#endif
    if (tactic == 5) {
        return;
    }
    if (tactic > 5) {
        CommandAttackOnWeakestEnemy_ov024_021f8628(tacticAI, memberIndex, partyMember, plannedAction);
        return;
    }
    tacticAI->hpRatioThreshold_124_ = 0.5f;
    tacticAI->tactic_6_ = tactic;
    PrepareTacticAI_ov024_021f7478(tacticAI);
    Struct_ov024_021ff054 tacticMethods = data_ov024_021ff054;
    tacticMethods.tacticMethods_0_[5] = gNullMemberFunctionPointer_020e6d5c;
    Type_ov024_021f8f20 tacticMethod = tacticMethods.tacticMethods_0_[tactic];
    if (tacticMethod != 0) {
        (tacticAI->*tacticMethod)(memberIndex, partyMember, plannedAction);
    }
}
