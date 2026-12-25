#include <globaldefs.h>
#include "GameState/GameState.h"
#include "std_library_functions.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct Struct_ov017_02191508 {
    unsigned int unknown_0_0_ : 10;
    unsigned int unknown_1_2_ : 10;
    unsigned int unknown_2_4_ : 10;
    unsigned int unknown_3_6_ : 2;
};

struct Struct_ov017_02191508_2 {
#if defined(jpn)
    char name_0_[0xd];
#else
    char name_0_[0x12];
#endif

    unsigned char level_12_;
    unsigned char spellId_13_;
    Struct_ov017_02191508 levelStats_14_[3];
};

struct Struct_ov017_02191508_3 {
    unsigned int requiredExperience_0_0_ : 32;
    unsigned short level_4_0_ : 7;
    unsigned short skillPoints_4_7_ : 9;
    Struct_ov017_02191508 levelStats_8_[3];
};

struct Struct_ov017_02191508_4 {
    unsigned int unknown_0_;
    unsigned short currHP_4_;
    unsigned short currMP_6_;
};

struct Struct_ov017_02191508_5 {
    unsigned char unknown_0_[0x130];
    Struct_ov017_02191508_4* pStatus_130_;
    BaseCombatStats* pBaseStats_134_;
};

struct Struct_ov017_02191508_6 {
    unsigned char unknown_0_[0x3c];
    char name_3c_[0x16c - 0x3c];
    unsigned short levels_16c_;
    unsigned char unknown_16e_[0x56a - 0x16e];
    unsigned char color_56a_;
};

extern "C" Struct_ov017_02191508_6* func_02053c6c(unsigned char* arg0);
extern "C" void SetLevelStats_02083cbc(void* memberData, void* levelEntry, void* arg2);
extern "C" void CalculatePartyMemberStats_02083e28(void* memberData, int outStats);
extern "C" void SetVocation_02083ca0(unsigned char* memberData, int vocation);
extern "C" void func_02083c18(char* arg0);
extern "C" void LearnSpell_02083b60(unsigned char* memberData, int spellId);

extern char gStringFormat_020ef078[];

// USA: ApplyNPCCompanionRecord_ov017_02191508
extern "C" ARM void ApplyNPCCompanionRecord_ov017_02191508(int memberIndex, Struct_ov017_02191508_2* companionRecord) {
    Struct_ov017_02191508_5* partyMemberBase =
        (Struct_ov017_02191508_5*)GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), memberIndex);
    if (partyMemberBase == NULL) return;
    Struct_ov017_02191508_6* memberData = func_02053c6c((unsigned char*)partyMemberBase);
    if (memberData == NULL) return;

    int savedHP = -1;
    if (strcmp(memberData->name_3c_, companionRecord->name_0_) == 0) {
        savedHP = partyMemberBase->pStatus_130_->currHP_4_;
    }
#if defined(jpn)
    sprintf(memberData->name_3c_, gStringFormat_020ef078, companionRecord->name_0_);

#else
    if (companionRecord != NULL) {
        sprintf(memberData->name_3c_, gStringFormat_020ef078, companionRecord->name_0_);
    } else {
        sprintf(memberData->name_3c_, gStringFormat_020ef078, memberData->name_3c_);
    }

#endif
    Struct_ov017_02191508_3 levelEntry;
    levelEntry.requiredExperience_0_0_ = 0;
    levelEntry.skillPoints_4_7_ = 0;
    levelEntry.level_4_0_ = companionRecord->level_12_;
    levelEntry.levelStats_8_[0].unknown_0_0_ = companionRecord->levelStats_14_[0].unknown_0_0_;
    levelEntry.levelStats_8_[0].unknown_1_2_ = companionRecord->levelStats_14_[0].unknown_1_2_;
    levelEntry.levelStats_8_[0].unknown_2_4_ = companionRecord->levelStats_14_[0].unknown_2_4_;
    levelEntry.levelStats_8_[1].unknown_0_0_ = companionRecord->levelStats_14_[1].unknown_0_0_;
    levelEntry.levelStats_8_[1].unknown_1_2_ = companionRecord->levelStats_14_[1].unknown_1_2_;
    levelEntry.levelStats_8_[1].unknown_2_4_ = companionRecord->levelStats_14_[1].unknown_2_4_;
    levelEntry.levelStats_8_[2].unknown_0_0_ = companionRecord->levelStats_14_[2].unknown_0_0_;
    levelEntry.levelStats_8_[2].unknown_1_2_ = companionRecord->levelStats_14_[2].unknown_1_2_;
    levelEntry.levelStats_8_[2].unknown_2_4_ = companionRecord->levelStats_14_[2].unknown_2_4_;
    memberData->color_56a_ = 0xb;
    SetLevelStats_02083cbc(memberData, &levelEntry, NULL);
    CalculatePartyMemberStats_02083e28(memberData, 0);

    if (savedHP > -1) {
        partyMemberBase->pStatus_130_->currHP_4_ = savedHP;
    } else {
        partyMemberBase->pStatus_130_->currHP_4_ = partyMemberBase->pBaseStats_134_->primaryStats.maxHP;
    }
    partyMemberBase->pStatus_130_->currMP_6_ = partyMemberBase->pBaseStats_134_->primaryStats.maxMP;
    SetVocation_02083ca0((unsigned char*)memberData, 0);
    func_02083c18((char*)memberData);
    memberData->levels_16c_ = companionRecord->level_12_;
    LearnSpell_02083b60((unsigned char*)memberData, companionRecord->spellId_13_);
}
