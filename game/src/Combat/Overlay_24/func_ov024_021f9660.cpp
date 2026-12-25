#include <globaldefs.h>
#include "Resource/ActionDataTables.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct Struct_ov024_021f9660 {
    char unknown_0_[8];
    unsigned int unknown_8_0_ : 28;
    unsigned int isMPFree_b_4_ : 1;
    unsigned int unknown_b_5_ : 3;
    char unknown_c_[0xc];
    unsigned int unknown_18_0_ : 5;
    unsigned int effectType_18_5_ : 7;
    unsigned int unknown_19_4_ : 20;
    char unknown_1c_[0x10];
    unsigned int unknown_2c_0_ : 14;
    unsigned int turnOrderClass_2d_6_ : 6;
    unsigned int unknown_2e_4_ : 12;
};
struct Struct_ov024_021f9660_2 { short actionId_0_; short unknown_2_; };
struct Struct_ov024_021f9660_3 {
    char unknown_0_[6];
    unsigned char tactic_6_;
    char unknown_7_;
    GameObject* pMember_8_;
    char unknown_c_[0x20];
    unsigned char unknown_2c_;
    char unknown_2d_[7];
    unsigned char hasChainBonus_34_;
    char unknown_35_[3];
    int option_38_;
    int statusOption_3c_;
    char unknown_40_[0x134];
    int candidateCount_174_;
    Struct_ov024_021f9660_2 candidates_178_[0x134];
    Struct_ov024_021f9660_2* pCandidate_648_;
    Struct_ov024_021f9660* pAction_64c_;
    int mpCost_650_;
    unsigned char unknown_654_;
    unsigned char isHealNeeded_655_;
};
typedef void (Struct_ov024_021f9660_3::*Type_ov024_021f9660)();
struct Struct_ov024_021ffeac { Type_ov024_021f9660 evaluators_0_[79]; };
extern Struct_ov024_021ffeac data_ov024_021ffeac;
extern unsigned int gIsActionHandlerTableInitialized_ov024_02200150;
extern Type_ov024_021f9660 gNullMemberFunctionPointer_020e6d5c;
extern "C" void* func_02053c6c(unsigned char*);
extern "C" Struct_ov024_021f9660* FindActionData_02079e2c(char*, int);
extern "C" int func_ov024_021f8874(Struct_ov024_021f9660_3*, Struct_ov024_021f9660*, GameObject*, int*);

// USA: EvaluateCandidateActions_ov024_021f9660
extern "C" ARM void EvaluateCandidateActions_ov024_021f9660(Struct_ov024_021f9660_3* tacticAI) {
    GameObject* member = tacticAI->pMember_8_;
    func_02053c6c((unsigned char*)member);
    ActionTables_02108e10* actionTables = GetActionTables_020797dc();
    if (!(gIsActionHandlerTableInitialized_ov024_02200150 & 1)) {
        Type_ov024_021f9660 nullEvaluator = gNullMemberFunctionPointer_020e6d5c;
        data_ov024_021ffeac.evaluators_0_[0] = nullEvaluator;
        data_ov024_021ffeac.evaluators_0_[11] = nullEvaluator;
        data_ov024_021ffeac.evaluators_0_[12] = nullEvaluator;
        data_ov024_021ffeac.evaluators_0_[29] = nullEvaluator;
        data_ov024_021ffeac.evaluators_0_[30] = nullEvaluator;
        data_ov024_021ffeac.evaluators_0_[31] = nullEvaluator;
        data_ov024_021ffeac.evaluators_0_[34] = nullEvaluator;
        data_ov024_021ffeac.evaluators_0_[35] = nullEvaluator;
        data_ov024_021ffeac.evaluators_0_[44] = nullEvaluator;
        data_ov024_021ffeac.evaluators_0_[45] = nullEvaluator;
        data_ov024_021ffeac.evaluators_0_[52] = nullEvaluator;
        data_ov024_021ffeac.evaluators_0_[57] = nullEvaluator;
        data_ov024_021ffeac.evaluators_0_[58] = nullEvaluator;
        data_ov024_021ffeac.evaluators_0_[59] = nullEvaluator;
        data_ov024_021ffeac.evaluators_0_[60] = nullEvaluator;
        data_ov024_021ffeac.evaluators_0_[65] = nullEvaluator;
        data_ov024_021ffeac.evaluators_0_[66] = nullEvaluator;
        gIsActionHandlerTableInitialized_ov024_02200150 |= 1;
    }
    for (int i = 0; i < tacticAI->candidateCount_174_; ++i) {
        Struct_ov024_021f9660* action = FindActionData_02079e2c((char*)actionTables, tacticAI->candidates_178_[i].actionId_0_);
        if (action->isMPFree_b_4_) continue;
        if (action->turnOrderClass_2d_6_) continue;
        int mpCost;
        if (!func_ov024_021f8874(tacticAI, action, member, &mpCost)) continue;
        if (tacticAI->tactic_6_ == 4 && mpCost != 0) continue;
        tacticAI->pCandidate_648_ = &tacticAI->candidates_178_[i];
        tacticAI->pAction_64c_ = action;
        tacticAI->mpCost_650_ = mpCost;
        tacticAI->hasChainBonus_34_ = 0;
        tacticAI->unknown_2c_ = 0;
        tacticAI->isHealNeeded_655_ = 1;
        tacticAI->option_38_ = 0;
        tacticAI->statusOption_3c_ = 0;
        Type_ov024_021f9660 evaluator = gNullMemberFunctionPointer_020e6d5c;
        if (action->effectType_18_5_ <= 78) evaluator = data_ov024_021ffeac.evaluators_0_[action->effectType_18_5_];
        if (evaluator != 0) (tacticAI->*evaluator)();
    }
}
