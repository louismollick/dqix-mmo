#include <globaldefs.h>
#include "Combat/Main/MessageSlotTable.h"

// USA: InitEquipStatComparison_020dd7ac
extern "C" ARM void InitEquipStatComparison_020dd7ac(EquipStatComparison_020dd7ac* comparison) {
    comparison->memberIndex_0_ = -1;
    comparison->pCandidateItem_4_ = 0;
    comparison->candidateStatPointers_8_[1] = comparison->candidateStatPointers_8_[0] = 0;
    comparison->candidateStatPointers_8_[2] = 0;
    comparison->candidateStatPointers_8_[3] = 0;
    comparison->candidateStatPointers_8_[4] = 0;
    comparison->candidateStatPointers_8_[5] = 0;
    comparison->candidateStatPointers_8_[6] = 0;
    comparison->candidateStatPointers_8_[7] = 0;
    comparison->candidateStatPointers_8_[8] = 0;
    comparison->candidateStatPointers_8_[9] = 0;
    comparison->candidateStatPointers_8_[10] = 0;
    comparison->candidateStatPointers_8_[11] = 0;
    comparison->unknown_38_ = 0;
    comparison->candidateStatPointers_8_[0] = &comparison->candidateAttack_3e_;
    comparison->candidateStatPointers_8_[1] = &comparison->candidateDefense_42_;
    comparison->candidateStatPointers_8_[2] = &comparison->candidateMPAbsorptionRate_48_;
    comparison->candidateStatPointers_8_[3] = &comparison->candidateBlockChance_50_;
    comparison->candidateStatPointers_8_[4] = &comparison->candidateEvasionChance_58_;
    comparison->candidateStatPointers_8_[5] = &comparison->candidateCritRate_60_;
    comparison->candidateStatPointers_8_[6] = &comparison->candidateDeftness_66_;
    comparison->candidateStatPointers_8_[7] = &comparison->candidateAgility_6a_;
    comparison->candidateStatPointers_8_[8] = &comparison->candidateMagicalMight_6e_;
    comparison->candidateStatPointers_8_[9] = &comparison->candidateMagicalMending_72_;
    comparison->candidateStatPointers_8_[10] = &comparison->candidateMaxHP_76_;
    comparison->candidateStatPointers_8_[11] = &comparison->candidateMaxMP_7a_;
    comparison->candidateAttack_3e_ = 0;
    comparison->attack_3c_ = 0;
    comparison->candidateDefense_42_ = 0;
    comparison->defense_40_ = 0;
    comparison->candidateMPAbsorptionRate_48_ = 0;
    comparison->mpAbsorptionRate_44_ = 0;
    comparison->candidateBlockChance_50_ = 0;
    comparison->blockChance_4c_ = 0;
    comparison->candidateEvasionChance_58_ = 0;
    comparison->evasionChance_54_ = 0;
    comparison->candidateCritRate_60_ = 0;
    comparison->critRate_5c_ = 0;
    comparison->candidateDeftness_66_ = 0;
    comparison->deftness_64_ = 0;
    comparison->candidateAgility_6a_ = 0;
    comparison->agility_68_ = 0;
    comparison->candidateMagicalMight_6e_ = 0;
    comparison->magicalMight_6c_ = 0;
    comparison->candidateMagicalMending_72_ = 0;
    comparison->magicalMending_70_ = 0;
    comparison->candidateMaxHP_76_ = 0;
    comparison->maxHP_74_ = 0;
    comparison->candidateMaxMP_7a_ = 0;
    comparison->maxMP_78_ = comparison->candidateMaxMP_7a_;
}
