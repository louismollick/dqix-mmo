#include <globaldefs.h>

struct Struct_02053dc0 { char unknown_0_[0x19c]; void* pBattleCommand_19c_; };
extern "C" void* GetBattleCommand_02053dc0(struct Struct_02053dc0* partyMember);

extern "C" void EvaluateCandidateActions_ov024_021f9660(void* tacticAI);
extern "C" int CommandAttackOnWeakestEnemy_ov024_021f8628(void* tacticAI, void* memberIndex, void* partyMember, void* chosenActionId);
extern "C" int SetCommandFromRankedAction_ov024_021f691c(void* rankedAction, unsigned short* chosenActionId, void* command, int memberIndex);

struct Struct_ov024_021f84f0 { char unknown_0_[4]; short unknown_4_; };

// USA: func_ov024_021f84f0
extern "C" ARM int func_ov024_021f84f0(struct Struct_ov024_021f84f0* arg0, void* arg1, struct Struct_02053dc0* arg2, unsigned short* arg3) {
	void* var0 = GetBattleCommand_02053dc0(arg2);
	if (!var0) return (int)var0;
	*(float*)((char*)arg0 + 0x124) = 0.25f;
	EvaluateCandidateActions_ov024_021f9660(arg0);
	int var1 = SetCommandFromRankedAction_ov024_021f691c((char*)arg0 + 0xc8 + 0x400, arg3, var0, arg0->unknown_4_);
	if (var1) return var1;
	var1 = SetCommandFromRankedAction_ov024_021f691c((char*)arg0 + 0x98 + 0x400, arg3, var0, arg0->unknown_4_);
	if (var1) return var1;
	if (*(int*)((char*)arg0 + 0xc) >= 4) {
		var1 = SetCommandFromRankedAction_ov024_021f691c((char*)arg0 + 0x128 + 0x400, arg3, var0, arg0->unknown_4_);
		if (var1) return var1;
	}
	if (*(int*)((char*)arg0 + 0xc) >= 2) {
		var1 = SetCommandFromRankedAction_ov024_021f691c((char*)arg0 + 0x3a8, arg3, var0, arg0->unknown_4_);
		if (var1) return var1;
		var1 = SetCommandFromRankedAction_ov024_021f691c((char*)arg0 + 0x8 + 0x400, arg3, var0, arg0->unknown_4_);
		if (var1) return var1;
	} else {
		var1 = SetCommandFromRankedAction_ov024_021f691c((char*)arg0 + 0x3d8, arg3, var0, arg0->unknown_4_);
		if (var1) return var1;
		var1 = SetCommandFromRankedAction_ov024_021f691c((char*)arg0 + 0x38 + 0x400, arg3, var0, arg0->unknown_4_);
		if (var1) return var1;
	}
	return CommandAttackOnWeakestEnemy_ov024_021f8628(arg0, arg1, arg2, arg3);
}
