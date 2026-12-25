#include <globaldefs.h>

#include "std_library_functions.h"

#if defined(jpn)
enum { Enum_02082d6c_2128 = 0x7b8 };
#else
enum { Enum_02082d6c_2128 = 0x850 };
#endif

struct Struct_02082fa8 { unsigned int unknown_0_, unknown_4_, unknown_8_; };

struct Struct_02082cdc_2 {
    unsigned int unknown_0_0_ : 10;
    unsigned int unknown_1_2_ : 10;
    unsigned int unknown_2_4_ : 10;
    unsigned int unknown_3_6_ : 2;
};

struct PattyMember_02082d6c_2 {
    unsigned char unknown_0_;
    unsigned char color_1_0_ : 4;
    unsigned char unknown_1_4_ : 1;
    unsigned char npcCompanionKind_1_5_ : 3;
    unsigned char levels_2_[13];
    unsigned char revocationCounts_f_[13];
    unsigned int experience_1c_[13];
    unsigned int vocation_50_;
    unsigned short takenVocations_54_;
    unsigned char unknown_56_[2];
    struct Struct_02082fa8 seedBonuses_58_[13];
    unsigned short remainingSkillPoints_f4_;
    unsigned char skillPoints_f6_[27];
    unsigned char learnedSpells_111_[9];
    unsigned char learnedSkillEntries_11a_[0x24];
    unsigned char flags_13e_;
    unsigned char presetIndex_13f_0_ : 3;
    unsigned char tactic_13f_3_ : 5;
    unsigned char name_140_[0x14];
    struct Struct_02082cdc_2 currHPAndMP_154_;
    unsigned char unknown_158_[8];
    unsigned char appearance_160_[0x1c];
    unsigned char vocationEquipment_17c_[0xc0];
};

struct PartyMemberData_02082d6c {
    unsigned char unknown_0_[0x18];
    unsigned int flags_18_;
    unsigned short currHP_1c_;
    unsigned short currMP_1e_;
    unsigned char unknown_20_[0x1c];
    char name_3c_[0x3c];
    unsigned int unknown_78_0_ : 30;
    unsigned int unknown_7b_6_ : 1;
    unsigned int unknown_7b_7_ : 1;
    unsigned char unknown_7c_[0x0c];
    unsigned char unknown_88_[0xb0];
    unsigned int experience_138_[13];
    unsigned short levels_16c_[13];
    unsigned char revocationCounts_186_[13];
    unsigned char unknown_193_[0x2d1];
    unsigned char skillPoints_464_[27];
    unsigned char unknown_47f_[9];
    unsigned char appearance_488_[0x1c];
    unsigned char vocationEquipment_4a4_[0xc0];
    unsigned short remainingSkillPoints_564_;
    unsigned char unknown_566_[4];
    unsigned char color_56a_;
    unsigned char npcCompanionKind_56b_0_ : 4;
    unsigned char presetIndex_56b_4_ : 4;
    unsigned char unknown_56c_[Enum_02082d6c_2128 - 0x56c];
    struct Struct_02082fa8 seedBonuses_850_[13];
    unsigned char learnedSkillEntries_8ec_[0x24];
    unsigned char learnedSpells_910_[9];
    unsigned char unknown_919_[0x94c - 0x919];
    unsigned int tactic_94c_;
    unsigned int vocation_950_;
    unsigned short takenVocations_954_;
};

extern "C" void InitPartyMemberData_02082828(struct PartyMemberData_02082d6c*);
extern "C" void func_02082fc4(void*, void*);
extern "C" void CopySeedBonus_02082fa8(struct Struct_02082fa8*, struct Struct_02082fa8*);
extern "C" void __clear(void*, unsigned int);
extern "C" void func_02042764(void*, void*, int);
extern char gStringFormat_020ef078[];

// USA: BuildPartyMemberData_02082d6c
extern "C" ARM void BuildPartyMemberData_02082d6c(struct PartyMemberData_02082d6c* memberData, struct PattyMember_02082d6c_2* pattyMember) {
    if (pattyMember == NULL) {
        return;
    }
    InitPartyMemberData_02082828(memberData);
    memberData->color_56a_ = pattyMember->color_1_0_;
    memberData->vocation_950_ = pattyMember->vocation_50_;
    memberData->takenVocations_954_ = pattyMember->takenVocations_54_;
    for (int i = 0; i < 13; i++) {
        memberData->levels_16c_[i] = pattyMember->levels_2_[i];
        memberData->revocationCounts_186_[i] = pattyMember->revocationCounts_f_[i];
        memberData->experience_138_[i] = pattyMember->experience_1c_[i];
    }
    func_02082fc4(memberData, NULL);
    for (int i = 0; i < 13; i++) {
        CopySeedBonus_02082fa8(&memberData->seedBonuses_850_[i], &pattyMember->seedBonuses_58_[i]);
    }
    memberData->remainingSkillPoints_564_ = pattyMember->remainingSkillPoints_f4_;
    for (int i = 0; i < 27; i++) {
        memberData->skillPoints_464_[i] = pattyMember->skillPoints_f6_[i];
    }
    memcpy(memberData->learnedSpells_910_, pattyMember->learnedSpells_111_, 9);
    memcpy(memberData->learnedSkillEntries_8ec_, pattyMember->learnedSkillEntries_11a_, 0x24);
    unsigned char pattyMemberFlags = pattyMember->flags_13e_;
    if (pattyMemberFlags & 1) {
        memberData->flags_18_ |= 1;
    }
    if (pattyMemberFlags & 2) {
        memberData->flags_18_ |= 2;
    }
    if (pattyMemberFlags & 4) {
        memberData->flags_18_ |= 4;
    }
#if defined(jpn)
    sprintf(memberData->name_3c_, gStringFormat_020ef078, pattyMember->name_140_);
#else
    char nameText[0x30];
    __clear(nameText, 0x30);
    func_02042764(pattyMember->name_140_, nameText, 1);
    sprintf(memberData->name_3c_, gStringFormat_020ef078, nameText);
#endif
    memberData->unknown_7b_6_ = pattyMember->unknown_1_4_;
    memberData->currHP_1c_ = pattyMember->currHPAndMP_154_.unknown_1_2_;
    memberData->currMP_1e_ = pattyMember->currHPAndMP_154_.unknown_2_4_;
    memcpy(memberData->appearance_488_, pattyMember->appearance_160_, 0x1c);
    memberData->npcCompanionKind_56b_0_ = pattyMember->npcCompanionKind_1_5_;
    memberData->presetIndex_56b_4_ = pattyMember->presetIndex_13f_0_;
    memcpy(memberData->vocationEquipment_4a4_, pattyMember->vocationEquipment_17c_, 0xc0);
    memberData->tactic_94c_ = pattyMember->tactic_13f_3_;
}
