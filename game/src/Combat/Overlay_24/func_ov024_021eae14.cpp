#include <globaldefs.h>
#include <GameState/GameState.h>
#include <Combat/Overlay_0/GetCombatantByID.h>

struct Struct_ov017_021d82e0 { char unknown_0_[0x10]; int pBattle_10_; };
struct Struct_ov017_021cb974_4 {
    char unknown_0_[0x3b];
    unsigned char isTurnSkipped_3b_0_ : 1;
    unsigned char unknown_3b_1_ : 7;
    char unknown_3c_[0x1c];
    unsigned int unknown_58_0_ : 21;
    signed int breathResistanceBuff_5a_5_ : 3;
    signed int blockChanceBuff_5b_0_ : 3;
    signed int evasionBuff_5b_3_ : 3;
};
struct Struct_ov024_021de124;
struct Struct_ov024_021da670_7;
struct Struct_ov024_021da670_8;
struct Struct_ov024_021df454_2;
struct Struct_ov024_021dced0_2;
struct Struct_ov024_021df454_7;
struct Struct_020885b4;
struct Struct_02088644;
struct Struct_02088514;
extern "C" int IsAsleep_020882f8(unsigned char*);
extern "C" void ClearSleep_02088390(void*);
extern "C" int IsConfused_ov024_021de25c(Struct_ov024_021de124*);
extern "C" void ClearConfusion_020883fc(void*);
extern "C" int IsParalysed_ov024_021da9b0(Struct_ov024_021da670_7*);
extern "C" void ClearParalysis_020882dc(void*);
extern "C" int IsInactive_ov024_021da9c8(Struct_ov024_021da670_8*);
extern "C" void ClearInactive_020884f8(unsigned char*);
extern "C" int IsPoisoned_020885b4(Struct_020885b4*);
extern "C" void ClearPoison_02088644(Struct_02088644*);
extern "C" int IsEnvenomated_02088514(Struct_02088514*);
extern "C" void ClearEnvenomation_02088598(unsigned char*);
extern "C" int IsDazzled_ov024_021df6ec(Struct_ov024_021df454_2*);
extern "C" void ClearDazzle_02088874(unsigned char*);
extern "C" int IsSpellcastingBlocked_ov024_021dd010(Struct_ov024_021dced0_2*);
extern "C" void ClearSpellcastingBlock_020888c4(unsigned char*);
extern "C" int func_ov024_021df704(Struct_ov024_021df454_7*);
extern "C" void ClearEerieLight_02088d4c(unsigned char*);
extern "C" void ClearAttackBuff_02087838(void*);
extern "C" void ClearDefenseBuff_0208792c(void*);
extern "C" void ClearAgilityBuff_02087a20(void*);
extern "C" void ClearCharmBuff_02087b14(void*);
extern "C" void ClearMagicalMightBuff_02087c08(void*);
extern "C" void ClearMagicalMendingBuff_02087cfc(void*);
extern "C" void ClearSpellResistanceBuff_02087df0(void*);
extern "C" void ClearBreathResistanceBuff_02087efc(unsigned char*);
extern "C" void ClearEvasionBuff_02087ff0(void*);
extern "C" void ClearBlockChanceBuff_020880e4(void*);
void ApplyCombatantBuffs(int, int);

// USA: CureAilmentsAndDebuffs_ov024_021eae14
extern "C" ARM int CureAilmentsAndDebuffs_ov024_021eae14(Struct_ov017_021d82e0* actionRunner, int targetIndex) {
    GameObject* target = GetCombatantByID(actionRunner->pBattle_10_, targetIndex);
    if (!target) return 0;
    int curedCount = 0;
    int isIncapacitationCured = 0;
    if (IsAsleep_020882f8((unsigned char*)target->currentStats_)) {
        ClearSleep_02088390(target->currentStats_); curedCount++; isIncapacitationCured = 1;
    }
    if (IsConfused_ov024_021de25c((Struct_ov024_021de124*)target)) {
        ClearConfusion_020883fc(target->currentStats_); curedCount++; isIncapacitationCured = 1;
    }
    if (IsParalysed_ov024_021da9b0((Struct_ov024_021da670_7*)target)) {
        ClearParalysis_020882dc(target->currentStats_); curedCount++; isIncapacitationCured = 1;
    }
    if (IsInactive_ov024_021da9c8((Struct_ov024_021da670_8*)target)) {
        ClearInactive_020884f8((unsigned char*)target->currentStats_); curedCount++; isIncapacitationCured = 1;
    }
    if (IsPoisoned_020885b4((Struct_020885b4*)target->currentStats_)) {
        ClearPoison_02088644((Struct_02088644*)target->currentStats_); curedCount++;
    }
    if (IsEnvenomated_02088514((Struct_02088514*)target->currentStats_)) {
        ClearEnvenomation_02088598((unsigned char*)target->currentStats_); curedCount++;
    }
    if (IsDazzled_ov024_021df6ec((Struct_ov024_021df454_2*)target)) {
        ClearDazzle_02088874((unsigned char*)target->currentStats_); curedCount++;
    }
    if (IsSpellcastingBlocked_ov024_021dd010((Struct_ov024_021dced0_2*)target)) {
        ClearSpellcastingBlock_020888c4((unsigned char*)target->currentStats_); curedCount++;
    }
    if (func_ov024_021df704((Struct_ov024_021df454_7*)target)) {
        ClearEerieLight_02088d4c((unsigned char*)target->currentStats_); curedCount++;
    }
    if (target->currentStats_->attackBuff < 0) { ClearAttackBuff_02087838(target->currentStats_); curedCount++; }
    if (target->currentStats_->defenseBuff < 0) { ClearDefenseBuff_0208792c(target->currentStats_); curedCount++; }
    if (target->currentStats_->agilityBuff < 0) { ClearAgilityBuff_02087a20(target->currentStats_); curedCount++; }
    if (target->currentStats_->charmBuff < 0) { ClearCharmBuff_02087b14(target->currentStats_); curedCount++; }
    if (target->currentStats_->magicalMightBuff < 0) { ClearMagicalMightBuff_02087c08(target->currentStats_); curedCount++; }
    if (target->currentStats_->magicalMendingBuff < 0) { ClearMagicalMendingBuff_02087cfc(target->currentStats_); curedCount++; }
    if (target->currentStats_->spellResistanceBuff_5a_2_ < 0) { ClearSpellResistanceBuff_02087df0(target->currentStats_); curedCount++; }
    if (((Struct_ov017_021cb974_4*)target->currentStats_)->breathResistanceBuff_5a_5_ < 0) { ClearBreathResistanceBuff_02087efc((unsigned char*)target->currentStats_); curedCount++; }
    if (((Struct_ov017_021cb974_4*)target->currentStats_)->evasionBuff_5b_3_ < 0) { ClearEvasionBuff_02087ff0(target->currentStats_); curedCount++; }
    if (((Struct_ov017_021cb974_4*)target->currentStats_)->blockChanceBuff_5b_0_ < 0) { ClearBlockChanceBuff_020880e4(target->currentStats_); curedCount++; }
    if (isIncapacitationCured) ((Struct_ov017_021cb974_4*)target->currentStats_)->isTurnSkipped_3b_0_ = 1;
    ApplyCombatantBuffs(actionRunner->pBattle_10_, targetIndex);
    return curedCount;
}
