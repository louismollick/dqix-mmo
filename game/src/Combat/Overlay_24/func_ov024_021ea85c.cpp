#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"

struct Struct_ov024_021da670_6;
extern "C" int HasTension_ov024_021da998(struct Struct_ov024_021da670_6* combatant);
struct Struct_ov024_021dd028_5;
extern "C" int HasSuperHighTension_ov024_021dd260(struct Struct_ov024_021dd028_5* combatant);

extern "C" void ClearTension_02088234(void* stats);
extern "C" void ClearSuperHighTension_020881ac(void* stats);
extern "C" void ClearReflect_02088914(unsigned char* stats);
extern "C" void ClearVanish_020889b4(void* stats);
extern "C" void ClearFeelTheBurn_02088a04(void* stats);
extern "C" void ClearRotstopper_02088a54(unsigned char* stats);
extern "C" void ClearSchizofanic_02088aa8(unsigned char* stats);
extern "C" void ClearAlmaMater_02088b34(unsigned char* stats);
extern "C" void ClearReverseCycle_02088964(unsigned char* stats);
extern "C" void ClearFocusPocus_02088b84(unsigned char* stats);
extern "C" void ClearSpellcastingBlock_020888c4(unsigned char* stats);
extern "C" void ClearMistMe_02088af0(unsigned char* stats);
extern "C" void ClearRestorativeRainstorm_02088bd4(unsigned char* stats);
struct Struct_02088674;
extern "C" void ClearFource_02088674(struct Struct_02088674* stats);
extern "C" void ClearHolyImpregnable_02088cf4(unsigned char* stats);
extern "C" void ClearEerieLight_02088d4c(unsigned char* stats);
extern "C" void ClearFireBarrier_02088c38(unsigned char* stats);
extern "C" void ClearIceBarrier_02088c9c(unsigned char* stats);
extern "C" void func_020890f4(unsigned char* arg0);
extern "C" void func_02089144(unsigned char* arg0);
extern "C" void func_02089194(unsigned char* arg0);
extern "C" void ClearTwocusPocus_02088d9c(unsigned char* stats);
extern "C" void ClearAttackBuff_02087838(void* stats);
extern "C" void ClearDefenseBuff_0208792c(void* stats);
extern "C" void ClearAgilityBuff_02087a20(void* stats);
extern "C" void ClearCharmBuff_02087b14(void* stats);
extern "C" void ClearMagicalMightBuff_02087c08(void* stats);
extern "C" void ClearMagicalMendingBuff_02087cfc(void* stats);
extern "C" void ClearSpellResistanceBuff_02087df0(void* stats);
extern "C" void ClearBreathResistanceBuff_02087efc(unsigned char* stats);
extern "C" void ClearBlockChanceBuff_020880e4(void* stats);
extern "C" void ClearEvasionBuff_02087ff0(void* stats);

void ApplyCombatantBuffs(int unused, int combatantId);

struct Struct_ov024_021ddc80_5;
extern "C" void* AddTensionLostResult_ov024_021e8cfc(struct Struct_ov024_021ddc80_5* actionRunner, void* combatant, int flagIndex, int addRemovedMessage);

struct ActionRunner_ov024_021e2bd0;
extern "C" void* AddExtraTargetResult_ov024_021e8ca0(struct ActionRunner_ov024_021e2bd0* actionRunner, int messageId);

extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void* battle, void* result, void* combatant, int amount, int flags, int isCriticalHit, int arg6);

struct Struct_ov024_021ea85c { char unknown_0_[0x10]; void* pBattle_10_; };

// USA: RemoveMagicalEffects_ov024_021ea85c
extern "C" ARM void* RemoveMagicalEffects_ov024_021ea85c(struct Struct_ov024_021ea85c* actionRunner, int targetIndex, int addRemovedMessage) {
	GameObject* target = GetCombatantByID((int)actionRunner->pBattle_10_, targetIndex);
	if (!target) return 0;
	int hadTension = HasTension_ov024_021da998((struct Struct_ov024_021da670_6*)target);
	int hadSuperHighTension = HasSuperHighTension_ov024_021dd260((struct Struct_ov024_021dd028_5*)target);
	ClearTension_02088234(target->currentStats_);
	ClearSuperHighTension_020881ac(target->currentStats_);
	ClearReflect_02088914((unsigned char*)target->currentStats_);
	ClearVanish_020889b4(target->currentStats_);
	ClearFeelTheBurn_02088a04(target->currentStats_);
	ClearRotstopper_02088a54((unsigned char*)target->currentStats_);
	ClearSchizofanic_02088aa8((unsigned char*)target->currentStats_);
	ClearAlmaMater_02088b34((unsigned char*)target->currentStats_);
	ClearReverseCycle_02088964((unsigned char*)target->currentStats_);
	ClearFocusPocus_02088b84((unsigned char*)target->currentStats_);
	ClearSpellcastingBlock_020888c4((unsigned char*)target->currentStats_);
	ClearReverseCycle_02088964((unsigned char*)target->currentStats_);
	ClearMistMe_02088af0((unsigned char*)target->currentStats_);
	ClearRestorativeRainstorm_02088bd4((unsigned char*)target->currentStats_);
	ClearFource_02088674((struct Struct_02088674*)target->currentStats_);
	ClearHolyImpregnable_02088cf4((unsigned char*)target->currentStats_);
	ClearEerieLight_02088d4c((unsigned char*)target->currentStats_);
	ClearFireBarrier_02088c38((unsigned char*)target->currentStats_);
	ClearIceBarrier_02088c9c((unsigned char*)target->currentStats_);
	func_020890f4((unsigned char*)target->currentStats_);
	func_02089144((unsigned char*)target->currentStats_);
	func_02089194((unsigned char*)target->currentStats_);
	ClearTwocusPocus_02088d9c((unsigned char*)target->currentStats_);
	ClearAttackBuff_02087838(target->currentStats_);
	ClearDefenseBuff_0208792c(target->currentStats_);
	ClearAgilityBuff_02087a20(target->currentStats_);
	ClearCharmBuff_02087b14(target->currentStats_);
	ClearMagicalMightBuff_02087c08(target->currentStats_);
	ClearMagicalMendingBuff_02087cfc(target->currentStats_);
	ClearSpellResistanceBuff_02087df0(target->currentStats_);
	ClearBreathResistanceBuff_02087efc((unsigned char*)target->currentStats_);
	ClearBlockChanceBuff_020880e4(target->currentStats_);
	ClearEvasionBuff_02087ff0(target->currentStats_);
	ApplyCombatantBuffs((int)actionRunner->pBattle_10_, targetIndex);
	void* result = 0;
	if (hadTension) {
		result = AddTensionLostResult_ov024_021e8cfc((struct Struct_ov024_021ddc80_5*)actionRunner, target, 0, addRemovedMessage);
	} else if (hadSuperHighTension && !HasSuperHighTension_ov024_021dd260((struct Struct_ov024_021dd028_5*)target)) {
		result = AddTensionLostResult_ov024_021e8cfc((struct Struct_ov024_021ddc80_5*)actionRunner, target, 8, addRemovedMessage);
	}
	if (addRemovedMessage != 0 && result == 0) {
		void* extraResult = AddExtraTargetResult_ov024_021e8ca0((struct ActionRunner_ov024_021e2bd0*)actionRunner, 0xf1);
		result = extraResult;
		SetActionResultFromCombatant_ov000_0215cd44(actionRunner->pBattle_10_, extraResult, target, 0, 0, 0, 0);
	}
	return result;
}
