#include <globaldefs.h>
#if defined(jpn)
enum { Enum_020dd8b4_336 = 0x144 };
#else
enum { Enum_020dd8b4_336 = 0x150 };
#endif
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif
struct Struct_020dd8b4 { unsigned int unknown_0_; unsigned int deftness_4_0_ : 10; unsigned int unknown_5_2_ : 22; };
struct Struct_020dd8b4_2 { char unknown_0_[0x134]; BaseCombatStats* pBaseStats_134_; char unknown_138_[Enum_020dd8b4_336 - 0x138]; Struct_020dd8b4* pPartyMemberData_150_; };
struct Struct_020dd8b4_3 { int pCandidateItem_0_; char unknown_4_[0x30]; };
struct Struct_020dd8b4_4 {
    int memberIndex_0_;
    Struct_020dd8b4_3 candidateStats_4_;
    unsigned char unknown_38_;
    char unknown_39_[3];
    unsigned short attack_3c_; short unknown_3e_;
    unsigned short defense_40_; short unknown_42_;
    int mpAbsorptionRate_44_; int unknown_48_;
    int blockChance_4c_; int unknown_50_;
    int evasionChance_54_; int unknown_58_;
    int critRate_5c_; int unknown_60_;
    unsigned short deftness_64_; short unknown_66_;
    unsigned short agility_68_; short unknown_6a_;
    unsigned short magicalMight_6c_; short unknown_6e_;
    unsigned short magicalMending_70_; short unknown_72_;
    unsigned short maxHP_74_; short unknown_76_;
    unsigned short maxMP_78_;
};
extern "C" char* func_02053c6c(unsigned char*);
extern "C" int func_02084fc8(char*);
extern "C" int GetEquipmentBlockChance_02084ee8(void*);
extern "C" int GetEquipmentEvasionChance_02084f58(void*);
extern "C" int GetEquipmentCritRate_02084e78(void*);
extern "C" void CalculatePartyMemberStats_02083e28(char*, Struct_020dd8b4_3*);
static inline int inline_020dd8b4(int arg0) { return arg0 >= 0 && arg0 <= 3; }
// USA: FillEquipStatComparison_020dd8b4
extern "C" ARM void FillEquipStatComparison_020dd8b4(Struct_020dd8b4_4* comparison, int memberIndex, int candidateItem, unsigned char arg3) {
    if (!inline_020dd8b4(memberIndex)) return;
    comparison->memberIndex_0_ = memberIndex;
    comparison->candidateStats_4_.pCandidateItem_0_ = candidateItem;
    comparison->unknown_38_ = arg3;
    Struct_020dd8b4_2* partyMember = (Struct_020dd8b4_2*)GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), comparison->memberIndex_0_);
    if (!partyMember) return;
    char* memberData = func_02053c6c((unsigned char*)partyMember);
    comparison->attack_3c_ = partyMember->pBaseStats_134_->primaryStats.attack;
    comparison->defense_40_ = partyMember->pBaseStats_134_->primaryStats.defense;
    comparison->mpAbsorptionRate_44_ = func_02084fc8(memberData);
    comparison->blockChance_4c_ = GetEquipmentBlockChance_02084ee8(memberData);
    comparison->evasionChance_54_ = GetEquipmentEvasionChance_02084f58(memberData);
    comparison->critRate_5c_ = GetEquipmentCritRate_02084e78(memberData);
    comparison->deftness_64_ = partyMember->pPartyMemberData_150_->deftness_4_0_;
    comparison->agility_68_ = partyMember->pBaseStats_134_->primaryStats.agility;
    comparison->magicalMight_6c_ = partyMember->pBaseStats_134_->primaryStats.magicalMight;
    comparison->magicalMending_70_ = partyMember->pBaseStats_134_->primaryStats.magicalMending;
    comparison->maxHP_74_ = partyMember->pBaseStats_134_->primaryStats.maxHP;
    comparison->maxMP_78_ = partyMember->pBaseStats_134_->primaryStats.maxMP;
    CalculatePartyMemberStats_02083e28(memberData, &comparison->candidateStats_4_);
}
