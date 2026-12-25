#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"

extern "C" int TryEnrageEnemy_ov024_021eb08c(void* actionRunner, int actorIndex, int enemyIndex, int rageTrigger);
extern "C" void QueueRageAction_ov000_0215a908(void* battle, int enemyIndex);
extern "C" void* GetNextActionResult_ov000_0215e958(void* battle);
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void* battle, void* result, void* combatant, int amount, int flags, int isCriticalHit, int arg6);

struct Struct_ov024_021e0b48 { unsigned char unknown_0_0_ : 7; unsigned char unknown_0_7_ : 1; };
struct Struct_ov024_021e0b48_2 { char unknown_0_[0xc]; void* unknown_c_; void* unknown_10_; };

// USA: func_ov024_021e0b48
extern "C" ARM void* func_ov024_021e0b48(struct Struct_ov024_021e0b48_2* arg0, int arg1, int arg2) {
	GameObject* var0 = GetCombatantByID((int)arg0->unknown_10_, arg2);
	if (!var0) return 0;
	if (TryEnrageEnemy_ov024_021eb08c(arg0, arg1, arg2, 0x11) != 0) {
		QueueRageAction_ov000_0215a908(arg0->unknown_10_, arg2);
	}
	void* var1 = GetNextActionResult_ov000_0215e958(arg0->unknown_10_);
	if (!var1) return 0;
	struct Struct_ov024_021e0b48* var2 = (struct Struct_ov024_021e0b48*)((char*)arg0->unknown_c_ + 0x1c);
	SetActionResultFromCombatant_ov000_0215cd44(arg0->unknown_10_, var1, var0, 0, 0, 0, var2->unknown_0_7_ != 0);
	return var1;
}
