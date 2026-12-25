#include <globaldefs.h>
#include <GameState/GameState.h>

struct Struct_ov000_021599f4 { char unknown_0_[0x5c]; unsigned char effectTurns_5c_[35]; unsigned char wearOffCounts_7f_[35]; };
struct Struct_ov000_02182efc { int effectIndex_0_; int wearOffCount_4_; };
struct ModifiableCombatStats_02088660;
extern "C" int func_ov000_02156038(GameObject*);
extern "C" int IsAsleep_020882f8(unsigned char*);
extern "C" int IsConfused_ov000_021543f4(GameObject*);
extern "C" int HasRoughNTumble_ov000_02156404(GameObject*);
extern "C" int HasZeroMPCost_ov000_02153a8c(GameObject*);
extern "C" int IsDazzled_ov000_02156b20(GameObject*);
extern "C" int func_ov000_0215985c(GameObject*);
extern "C" int IsReflecting_ov000_02159874(GameObject*);
extern "C" int HasVanish_ov000_0215516c(GameObject*);
extern "C" int HasFeelTheBurn_ov000_0215988c(GameObject*);
extern "C" int HasRotstopper_ov000_021598a4(GameObject*);
extern "C" int HasReverseCycle_ov000_021598bc(GameObject*);
extern "C" int HasAlmaMater_ov000_021598d4(GameObject*);
extern "C" int func_ov000_02156c94(GameObject*);
extern "C" int HasFource_02088660(ModifiableCombatStats_02088660*);
extern "C" int func_ov000_02156cac(GameObject*);
extern "C" int func_ov000_021598ec(GameObject*);
extern "C" int func_ov000_02159904(GameObject*);
extern "C" int HasAttackBuff_ov000_0215991c(GameObject*);
extern "C" int HasDefenseBuff_ov000_02159934(GameObject*);
extern "C" int HasAgilityBuff_ov000_0215994c(GameObject*);
extern "C" int HasCharmBuff_ov000_02159964(GameObject*);
extern "C" int HasMagicalMightBuff_ov000_0215997c(GameObject*);
extern "C" int HasMagicalMendingBuff_ov000_02159994(GameObject*);
extern "C" int HasSpellResistanceBuff_ov000_021599ac(GameObject*);
extern "C" int HasBreathResistanceBuff_ov000_021599c4(GameObject*);
extern "C" int HasBlockChanceBuff_ov000_02156258(GameObject*);
extern "C" int HasEvasionBuff_ov000_021563ec(GameObject*);
extern "C" int HasTwocusPocus_ov000_021599dc(GameObject*);
extern int gIncapacitatingEffectIndices_ov000_02182a94[3];
extern Struct_ov000_02182efc gEffectWearOffCountTable_ov000_02182efc[26];

// USA: CountDownCombatantEffectTurns_ov000_021599f4
extern "C" ARM void CountDownCombatantEffectTurns_ov000_021599f4(void*, int combatantIndex) {
    GameObject* combatant = GameState::GetInstance()->GetCombatantByIndex(combatantIndex);
    if (!combatant) return;
    unsigned char* effectTurns = ((Struct_ov000_021599f4*)combatant->currentStats_)->effectTurns_5c_;
    unsigned char* wearOffCounts = ((Struct_ov000_021599f4*)combatant->currentStats_)->wearOffCounts_7f_;
    unsigned char areAilmentsActive[3];
    areAilmentsActive[0] = func_ov000_02156038(combatant);
    areAilmentsActive[1] = IsAsleep_020882f8((unsigned char*)combatant->currentStats_);
    areAilmentsActive[2] = IsConfused_ov000_021543f4(combatant);
    unsigned char* isAilmentActive = areAilmentsActive;
    int* ailmentIndex = gIncapacitatingEffectIndices_ov000_02182a94;
    for (int i = 0; i < 3; i++, isAilmentActive++, ailmentIndex++) {
        if (*isAilmentActive) {
            if (effectTurns[*ailmentIndex]) {
                effectTurns[*ailmentIndex]--;
                if (!effectTurns[*ailmentIndex]) {
                    effectTurns[*ailmentIndex] = 0;
                    wearOffCounts[*ailmentIndex] = 4;
                }
            }
            break;
        }
    }
    unsigned char areEffectsActive[26];
    areEffectsActive[0] = HasRoughNTumble_ov000_02156404(combatant);
    areEffectsActive[1] = HasZeroMPCost_ov000_02153a8c(combatant);
    areEffectsActive[2] = IsDazzled_ov000_02156b20(combatant);
    areEffectsActive[3] = func_ov000_0215985c(combatant);
    areEffectsActive[4] = IsReflecting_ov000_02159874(combatant);
    areEffectsActive[5] = HasVanish_ov000_0215516c(combatant);
    areEffectsActive[6] = HasFeelTheBurn_ov000_0215988c(combatant);
    areEffectsActive[7] = HasRotstopper_ov000_021598a4(combatant);
    areEffectsActive[8] = HasReverseCycle_ov000_021598bc(combatant);
    areEffectsActive[9] = HasAlmaMater_ov000_021598d4(combatant);
    areEffectsActive[10] = func_ov000_02156c94(combatant);
    areEffectsActive[11] = HasFource_02088660((ModifiableCombatStats_02088660*)combatant->currentStats_);
    areEffectsActive[12] = func_ov000_02156cac(combatant);
    areEffectsActive[13] = func_ov000_021598ec(combatant);
    areEffectsActive[14] = func_ov000_02159904(combatant);
    areEffectsActive[15] = HasAttackBuff_ov000_0215991c(combatant);
    areEffectsActive[16] = HasDefenseBuff_ov000_02159934(combatant);
    areEffectsActive[17] = HasAgilityBuff_ov000_0215994c(combatant);
    areEffectsActive[18] = HasCharmBuff_ov000_02159964(combatant);
    areEffectsActive[19] = HasMagicalMightBuff_ov000_0215997c(combatant);
    areEffectsActive[20] = HasMagicalMendingBuff_ov000_02159994(combatant);
    areEffectsActive[21] = HasSpellResistanceBuff_ov000_021599ac(combatant);
    areEffectsActive[22] = HasBreathResistanceBuff_ov000_021599c4(combatant);
    areEffectsActive[23] = HasBlockChanceBuff_ov000_02156258(combatant);
    areEffectsActive[24] = HasEvasionBuff_ov000_021563ec(combatant);
    areEffectsActive[25] = HasTwocusPocus_ov000_021599dc(combatant);
    unsigned char* isEffectActive = areEffectsActive;
    Struct_ov000_02182efc* timedEffect = gEffectWearOffCountTable_ov000_02182efc;
    for (int i = 0; i < 26; i++, isEffectActive++, timedEffect++) {
        if (*isEffectActive && effectTurns[timedEffect->effectIndex_0_]) {
            effectTurns[timedEffect->effectIndex_0_]--;
            if (!effectTurns[timedEffect->effectIndex_0_]) {
                effectTurns[timedEffect->effectIndex_0_] = 0;
                wearOffCounts[timedEffect->effectIndex_0_] = timedEffect->wearOffCount_4_;
            }
        }
    }
}
