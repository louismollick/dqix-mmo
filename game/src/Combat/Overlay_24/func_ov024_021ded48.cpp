#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"

struct Struct_02088018;
struct Struct_0208806c;
extern "C" int func_02088018(struct Struct_02088018* arg0, int arg1);
extern "C" int ChangeBlockChanceBuff_0208806c(struct Struct_0208806c* stats, int stages);
extern "C" unsigned short SelectPartyOrEnemyMessage_ov024_021da644(int combatantIndex, int partyMessageId, int enemyMessageId);
extern "C" void* GetNextActionResult_ov000_0215e958(void* battle);
extern "C" void AddActionResultMessage_ov000_0215a88c(void* battle, void* result, int messageId);
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void* battle, void* result, void* combatant, int amount, int flags, int isCriticalHit, int arg6);

struct Struct_ov024_021ded48 {
	unsigned int firstMessageId_0_0_ : 10;
	unsigned int secondMessageId_1_2_ : 10;
	unsigned int thirdMessageId_2_4_ : 10;
	unsigned int unknown_3_6_ : 2;
};

struct Struct_ov024_021ded48_2 { unsigned char unknown_0_0_ : 7; unsigned char unknown_0_7_ : 1; };
struct Struct_ov024_021ded48_3 { char unknown_0_[0xc]; void* pTarget_c_; void* pBattle_10_; };
struct Struct_ov024_021ded48_4 {
	char unknown_0_[0x20];
	struct Struct_ov024_021ded48 messageIds_20_;
	struct Struct_ov024_021ded48 resultMessageIds_24_;
	char unknown_28_[0x8];
	short stages_30_;
};

// USA: ApplyBlockChanceBuffEffect_ov024_021ded48
extern "C" ARM void* ApplyBlockChanceBuffEffect_ov024_021ded48(struct Struct_ov024_021ded48_3* arg0, int arg1, int arg2, struct Struct_ov024_021ded48_4* arg3, int arg4, int arg5, unsigned char arg6) {
	GameObject* var0 = GetCombatantByID((int)arg0->pBattle_10_, arg2);
	if (!var0) return 0;
	int var1 = 0;
	if (arg6 != 0) {
		int var2 = arg3->stages_30_;
		if (var2 < -2) var2 = -2;
		if (var2 > 2) var2 = 2;
		int var3 = 0;
		if (var2 < 0) var3 = 1;
		if (func_02088018((struct Struct_02088018*)var0->currentStats_, (unsigned char)var3)) {
			ChangeBlockChanceBuff_0208806c((struct Struct_0208806c*)var0->currentStats_, (signed char)var2);
			var1 = 1;
		}
	}
	unsigned short var4;
	if (var1) {
		var4 = SelectPartyOrEnemyMessage_ov024_021da644(arg2, arg3->messageIds_20_.thirdMessageId_2_4_, arg3->resultMessageIds_24_.firstMessageId_0_0_);
	} else {
		var4 = SelectPartyOrEnemyMessage_ov024_021da644(arg2, arg3->resultMessageIds_24_.secondMessageId_1_2_, arg3->resultMessageIds_24_.thirdMessageId_2_4_);
	}
	void* var5 = GetNextActionResult_ov000_0215e958(arg0->pBattle_10_);
	if (!var5) return 0;
	AddActionResultMessage_ov000_0215a88c(arg0->pBattle_10_, var5, var4);
	struct Struct_ov024_021ded48_2* var6 = (struct Struct_ov024_021ded48_2*)((char*)arg0->pTarget_c_ + 0x1c);
	SetActionResultFromCombatant_ov000_0215cd44(arg0->pBattle_10_, var5, var0, 0, 0, 0, var6->unknown_0_7_ != 0);
	return var5;
}
