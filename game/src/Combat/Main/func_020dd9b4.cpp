#include <globaldefs.h>

#include "Combat/Main/MessageSlotTable.h"

// USA: func_020dd9b4
extern "C" ARM void func_020dd9b4(EquipStatComparison_020dd7ac *arg0, unsigned int arg1, void *arg2, void *arg3) {
    if (arg2 == 0 || arg3 == 0) {
        return;
    }
    if (arg1 >= 12) {
        return;
    }
    switch (arg1) {
        case 0:
            *(unsigned short *) arg2  = arg0->attack_3c_;
            *(unsigned short *) arg3 = arg0->candidateAttack_3e_;
            return;
        case 1:
            *(unsigned short *) arg2  = arg0->defense_40_;
            *(unsigned short *) arg3 = arg0->candidateDefense_42_;
            return;
        case 2:
            *(int *) arg2  = arg0->mpAbsorptionRate_44_;
            *(int *) arg3 = arg0->candidateMPAbsorptionRate_48_;
            return;
        case 3:
            *(int *) arg2  = arg0->blockChance_4c_;
            *(int *) arg3 = arg0->candidateBlockChance_50_;
            return;
        case 4:
            *(int *) arg2  = arg0->evasionChance_54_;
            *(int *) arg3 = arg0->candidateEvasionChance_58_;
            return;
        case 5:
            *(int *) arg2  = arg0->critRate_5c_;
            *(int *) arg3 = arg0->candidateCritRate_60_;
            return;
        case 6:
            *(unsigned short *) arg2  = arg0->deftness_64_;
            *(unsigned short *) arg3 = arg0->candidateDeftness_66_;
            return;
        case 7:
            *(unsigned short *) arg2  = arg0->agility_68_;
            *(unsigned short *) arg3 = arg0->candidateAgility_6a_;
            return;
        case 8:
            *(unsigned short *) arg2  = arg0->magicalMight_6c_;
            *(unsigned short *) arg3 = arg0->candidateMagicalMight_6e_;
            return;
        case 9:
            *(unsigned short *) arg2  = arg0->magicalMending_70_;
            *(unsigned short *) arg3 = arg0->candidateMagicalMending_72_;
            return;
        case 10:
            *(unsigned short *) arg2  = arg0->maxHP_74_;
            *(unsigned short *) arg3 = arg0->candidateMaxHP_76_;
            return;
        case 11:
            *(unsigned short *) arg2  = arg0->maxMP_78_;
            *(unsigned short *) arg3 = arg0->candidateMaxMP_7a_;
            return;
    }
}
