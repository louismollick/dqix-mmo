#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"

struct Party_02048150;
extern "C" int IsInParty_02086ef0(Party_02048150* party, int objectIndex);
extern "C" void* GetParty_02010828(GameState* gameState);
extern "C" unsigned short SelectPartyOrEnemyMessage_ov024_021da644(int combatantIndex, int partyMessageId, int enemyMessageId);
extern "C" void IncrementQuestBattleCounter_ov000_0215a8d4(unsigned char* battle, int counterIndex);
extern "C" void* GetNextActionResult_ov000_0215e958(void* battle);
extern "C" void AddActionResultMessage_ov000_0215a88c(void* battle, void* result, int messageId);
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void* battle, void* result, void* combatant, int amount, unsigned long long flags, int isCriticalHit);

struct Struct_ov024_021dc0b8_3 {
	unsigned int unknown_0_0_ : 10;
	unsigned int unknown_1_2_ : 10;
	unsigned int unknown_2_4_ : 10;
	unsigned int unknown_3_6_ : 2;
};

struct Struct_ov024_021dc0b8_4 {
	char unknown_0_[4];
	unsigned int unknown_4_0_ : 12;
	unsigned int unknown_5_4_ : 20;
	char unknown_8_[0x20 - 0x8];
	struct Struct_ov024_021dc0b8_3 unknown_20_;
	struct Struct_ov024_021dc0b8_3 unknown_24_;
	char unknown_28_[0x32 - 0x28];
	short unknown_32_;
};

struct Struct_ov024_021dc0b8 { unsigned char unknown_0_0_ : 7; unsigned char unknown_0_7_ : 1; };
struct Struct_ov024_021dc0b8_2 { char unknown_0_[0xc]; char* pTarget_c_; void* pBattle_10_; int successCount_14_; };

extern "C" unsigned long long ApplyActionAddedEffect_ov024_021e4b14(struct Struct_ov024_021dc0b8_2* actionRunner, int attackerIndex, int targetIndex, struct Struct_ov024_021dc0b8_4* action, int amount);
extern "C" unsigned short func_ov024_021e9018(struct Struct_ov024_021dc0b8_2* arg0, int arg1, int arg2, int arg3);
extern "C" void ClearMessageOfAvoidedEffect_ov024_021e8bf0(void* actionRunner, void* target, unsigned short* messageId);

// USA: func_ov024_021dc0b8
extern "C" ARM void* func_ov024_021dc0b8(struct Struct_ov024_021dc0b8_2* arg0, int arg1, int arg2, struct Struct_ov024_021dc0b8_4* arg3, int arg4, int arg5, unsigned char arg6) {
	GameObject* var0 = GetCombatantByID((int)arg0->pBattle_10_, arg2);
	if (!var0) return 0;
	unsigned short var1 = 0;
	unsigned long long var2 = 0;
	int var3 = ((struct Struct_ov024_021dc0b8*)(arg0->pTarget_c_ + 0x1c))->unknown_0_7_ != 0;
	int var4 = 0;
	if (arg6 != 0) {
		var2 = ApplyActionAddedEffect_ov024_021e4b14(arg0, arg1, arg2, arg3, 1);
		if (var2 != 0) {
			var1 = SelectPartyOrEnemyMessage_ov024_021da644(arg2, arg3->unknown_20_.unknown_2_4_, arg3->unknown_24_.unknown_0_0_);
			void* var5 = GetParty_02010828(GameState::GetInstance());
			if (var3 && IsInParty_02086ef0((Party_02048150*)var5, arg1) && arg3->unknown_4_0_ == 0xa9) {
				IncrementQuestBattleCounter_ov000_0215a8d4((unsigned char*)arg0->pBattle_10_, 5);
			}
			arg0->successCount_14_++;
			var4 = 1;
		}
	}
	if (!var4) {
		var1 = func_ov024_021e9018(arg0, arg2, arg3->unknown_32_, 0);
		if (var1 == 0) {
			var1 = SelectPartyOrEnemyMessage_ov024_021da644(arg2, arg3->unknown_24_.unknown_1_2_, arg3->unknown_24_.unknown_2_4_);
		}
	}
	if (arg3->unknown_4_0_ == 0x20f) var1 = 0;
	void* var6 = GetNextActionResult_ov000_0215e958(arg0->pBattle_10_);
	if (!var6) return 0;
	ClearMessageOfAvoidedEffect_ov024_021e8bf0(arg0, arg0->pTarget_c_, &var1);
	AddActionResultMessage_ov000_0215a88c(arg0->pBattle_10_, var6, var1);
	struct Struct_ov024_021dc0b8* var7 = (struct Struct_ov024_021dc0b8*)(arg0->pTarget_c_ + 0x1c);
	SetActionResultFromCombatant_ov000_0215cd44(arg0->pBattle_10_, var6, var0, 0, var2, var7->unknown_0_7_ != 0);
	return var6;
}
