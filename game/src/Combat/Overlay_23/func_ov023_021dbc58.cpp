#include <globaldefs.h>

extern "C" void InitEquipStatComparison_020dd7ac(void*);
extern "C" void FillEquipStatComparison_020dd8b4(int, int, int, int);

struct Struct_ov023_021dbc58 {
    char unknown_0_[0x3e];
    unsigned short candidateAttack_3e_;
    char unknown_40_[0x42 - 0x40];
    unsigned short candidateDefense_42_;
    char unknown_44_[0x48 - 0x44];
    int candidateMPAbsorptionRate_48_;
    char unknown_4c_[0x50 - 0x4c];
    int candidateBlockChance_50_;
    char unknown_54_[0x58 - 0x54];
    int candidateEvasionChance_58_;
    char unknown_5c_[0x66 - 0x5c];
    unsigned short candidateDeftness_66_;
    char unknown_68_[0x6a - 0x68];
    unsigned short candidateAgility_6a_;
    char unknown_6c_[0x6e - 0x6c];
    unsigned short candidateMagicalMight_6e_;
    char unknown_70_[0x72 - 0x70];
    unsigned short candidateMagicalMending_72_;
    char unknown_74_[0x76 - 0x74];
    unsigned short candidateMaxHP_76_;
    char unknown_78_[0x7a - 0x78];
    unsigned short candidateMaxMP_7a_;
};

struct Struct_ov023_021dbc58_2 {
    float attack_0_;
    float defense_4_;
    int mpAbsorptionRate_8_;
    int blockChance_c_;
    int evasionChance_10_;
    int critRate_14_;
    float deftness_18_;
    float agility_1c_;
    float magicalMight_20_;
    float magicalMending_24_;
    float maxHP_28_;
    float maxMP_2c_;
};

// USA: GetEquipStatValues_ov023_021dbc58
extern "C" ARM void GetEquipStatValues_ov023_021dbc58(void* memberIndex, Struct_ov023_021dbc58_2* stats, int itemData) {
    Struct_ov023_021dbc58 comparison;
    InitEquipStatComparison_020dd7ac(&comparison);
    FillEquipStatComparison_020dd8b4((int)&comparison, (int)memberIndex, itemData, 1);

    stats->attack_0_ = comparison.candidateAttack_3e_;
    stats->defense_4_ = comparison.candidateDefense_42_;
    stats->mpAbsorptionRate_8_ = comparison.candidateMPAbsorptionRate_48_;
    stats->blockChance_c_ = comparison.candidateBlockChance_50_;
    stats->evasionChance_10_ = comparison.candidateEvasionChance_58_;
    stats->critRate_14_ = 0;
    stats->deftness_18_ = comparison.candidateDeftness_66_;
    stats->agility_1c_ = comparison.candidateAgility_6a_;
    stats->magicalMight_20_ = comparison.candidateMagicalMight_6e_;
    stats->magicalMending_24_ = comparison.candidateMagicalMending_72_;
    stats->maxHP_28_ = comparison.candidateMaxHP_76_;
    stats->maxMP_2c_ = comparison.candidateMaxMP_7a_;
}
