#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"

extern "C" int func_02088cb8(unsigned char* arg0);
extern "C" void SetHolyImpregnable_02088ccc(unsigned char* stats);
extern "C" unsigned short SelectPartyOrEnemyMessage_ov024_021da644(int combatantIndex, int partyMessageId, int enemyMessageId);
extern "C" void* GetNextActionResult_ov000_0215e958(void* battle);
extern "C" void AddActionResultMessage_ov000_0215a88c(void* battle, void* result, int messageId);
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void* battle, void* result, void* combatant, int amount, int flags, int isCriticalHit, int arg6);

struct Struct_ov024_021e1120 {
	unsigned int firstMessageId_0_0_ : 10;
	unsigned int secondMessageId_1_2_ : 10;
	unsigned int thirdMessageId_2_4_ : 10;
	unsigned int unknown_3_6_ : 2;
};

struct Struct_ov024_021e1120_2 { unsigned char unknown_0_0_ : 7; unsigned char unknown_0_7_ : 1; };
struct Struct_ov024_021e1120_3 { char unknown_0_[0xc]; void* pTarget_c_; void* pBattle_10_; };
struct Struct_ov024_021e1120_4 { char unknown_0_[0x20]; struct Struct_ov024_021e1120 messageIds_20_; struct Struct_ov024_021e1120 resultMessageIds_24_; };

// USA: ApplyHolyImpregnableEffect_ov024_021e1120
extern "C" ARM void* ApplyHolyImpregnableEffect_ov024_021e1120(struct Struct_ov024_021e1120_3* arg0, int arg1, int arg2, struct Struct_ov024_021e1120_4* arg3, int arg4, int arg5, unsigned char arg6) {
	GameObject* var0 = GetCombatantByID((int)arg0->pBattle_10_, arg2);
	if (!var0) return 0;
	int var1 = func_02088cb8((unsigned char*)var0->currentStats_);
	unsigned short var2;
	if (var1 != 0 && arg6 != 0) {
		SetHolyImpregnable_02088ccc((unsigned char*)var0->currentStats_);
		var2 = SelectPartyOrEnemyMessage_ov024_021da644(arg2, arg3->messageIds_20_.thirdMessageId_2_4_, arg3->resultMessageIds_24_.firstMessageId_0_0_);
	} else {
		var2 = SelectPartyOrEnemyMessage_ov024_021da644(arg2, arg3->resultMessageIds_24_.secondMessageId_1_2_, arg3->resultMessageIds_24_.thirdMessageId_2_4_);
	}
	void* var3 = GetNextActionResult_ov000_0215e958(arg0->pBattle_10_);
	if (!var3) return 0;
	AddActionResultMessage_ov000_0215a88c(arg0->pBattle_10_, var3, var2);
	struct Struct_ov024_021e1120_2* var4 = (struct Struct_ov024_021e1120_2*)((char*)arg0->pTarget_c_ + 0x1c);
	SetActionResultFromCombatant_ov000_0215cd44(arg0->pBattle_10_, var3, var0, 0, 0, 0, var4->unknown_0_7_ != 0);
	return var3;
}
