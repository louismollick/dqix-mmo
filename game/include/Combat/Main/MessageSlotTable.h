#pragma once

#include <globaldefs.h>

struct EquipStatComparison_020dd7ac {
    int memberIndex_0_;
    int pCandidateItem_4_;
    void *candidateStatPointers_8_[12];
    unsigned char unknown_38_;
    unsigned char unknown_39_[3];
    unsigned short attack_3c_;
    unsigned short candidateAttack_3e_;
    unsigned short defense_40_;
    unsigned short candidateDefense_42_;
    int mpAbsorptionRate_44_;
    int candidateMPAbsorptionRate_48_;
    int blockChance_4c_;
    int candidateBlockChance_50_;
    int evasionChance_54_;
    int candidateEvasionChance_58_;
    int critRate_5c_;
    int candidateCritRate_60_;
    unsigned short deftness_64_;
    unsigned short candidateDeftness_66_;
    unsigned short agility_68_;
    unsigned short candidateAgility_6a_;
    unsigned short magicalMight_6c_;
    unsigned short candidateMagicalMight_6e_;
    unsigned short magicalMending_70_;
    unsigned short candidateMagicalMending_72_;
    unsigned short maxHP_74_;
    unsigned short candidateMaxHP_76_;
    unsigned short maxMP_78_;
    unsigned short candidateMaxMP_7a_;
};

extern "C" void func_020dd9b4(EquipStatComparison_020dd7ac *arg0, unsigned int arg1, void *arg2, void *arg3);
