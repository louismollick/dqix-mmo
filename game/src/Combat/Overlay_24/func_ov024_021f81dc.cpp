#include <globaldefs.h>

struct Struct_02053dc0 { char unknown_0_[0x19c]; void* pBattleCommand_19c_; };
extern "C" void* GetBattleCommand_02053dc0(struct Struct_02053dc0* partyMember);

struct Struct_02053dc0_2 { char unknown_0_[0x30]; };

struct Struct_ov024_021f81dc {
	char unknown_0_[4];
	short unknown_4_;
	char unknown_6_[6];
	int unknown_c_;
	char unknown_10_[0x114];
	float unknown_124_;
	char unknown_128_[0x280];
	struct Struct_02053dc0_2 unknown_3a8_[9];
};

extern "C" void EvaluateCandidateActions_ov024_021f9660(void* tacticAI);
extern "C" int CommandAttackOnWeakestEnemy_ov024_021f8628(void* tacticAI, void* memberIndex, void* partyMember, void* chosenActionId);
extern "C" int SetCommandFromRankedAction_ov024_021f691c(void* rankedAction, unsigned short* chosenActionId, void* command, int memberIndex);

// USA: func_ov024_021f81dc
extern "C" ARM int func_ov024_021f81dc(struct Struct_ov024_021f81dc* arg0, void* arg1, struct Struct_02053dc0* arg2, unsigned short* arg3) {
	void* var0 = GetBattleCommand_02053dc0(arg2);
	if (!var0) return (int)var0;
	arg0->unknown_124_ = 0.4f;
	EvaluateCandidateActions_ov024_021f9660(arg0);
	int var1 = SetCommandFromRankedAction_ov024_021f691c(&arg0->unknown_3a8_[6], arg3, var0, arg0->unknown_4_);
	if (var1) return var1;
	var1 = SetCommandFromRankedAction_ov024_021f691c(&arg0->unknown_3a8_[5], arg3, var0, arg0->unknown_4_);
	if (var1) return var1;
	if (arg0->unknown_c_ >= 4) {
		var1 = SetCommandFromRankedAction_ov024_021f691c(&arg0->unknown_3a8_[8], arg3, var0, arg0->unknown_4_);
		if (var1) return var1;
	}
	if (arg0->unknown_c_ >= 4) {
		var1 = SetCommandFromRankedAction_ov024_021f691c(&arg0->unknown_3a8_[0], arg3, var0, arg0->unknown_4_);
		if (var1) return var1;
		var1 = SetCommandFromRankedAction_ov024_021f691c(&arg0->unknown_3a8_[2], arg3, var0, arg0->unknown_4_);
		if (var1) return var1;
	} else {
		var1 = SetCommandFromRankedAction_ov024_021f691c(&arg0->unknown_3a8_[3], arg3, var0, arg0->unknown_4_);
		if (var1) return var1;
	}
	return CommandAttackOnWeakestEnemy_ov024_021f8628(arg0, arg1, arg2, arg3);
}
