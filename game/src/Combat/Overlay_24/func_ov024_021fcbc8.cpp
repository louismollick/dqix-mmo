#include <globaldefs.h>
#include "GameState/GameState.h"
#include "std_library_functions.h"

extern "C" int TrySelectTacticOption_ov024_021fe698(void* tacticAI, int option);
extern "C" void RankCandidateAction_ov024_021f9874(void* tacticAI, void* effects, int targetGroup, int targetIndex);
extern "C" int HasZeroMPCost_ov024_021eadfc(GameObject* combatant);

struct Struct_ov024_021fcbc8 {
	char unknown_0_[4];
	short unknown_4_;
	unsigned char unknown_6_;
	char unknown_7_;
	GameObject* unknown_8_;
	int unknown_c_;
};

// USA: func_ov024_021fcbc8
extern "C" ARM void func_ov024_021fcbc8(struct Struct_ov024_021fcbc8* arg0) {
	int var0 = 0;
	if (arg0->unknown_6_ == 2) var0 = 1;
	if (arg0->unknown_6_ == 0) return;
	if (arg0->unknown_c_ >= 3) var0 = 1;
	if (!var0) return;
	if (!TrySelectTacticOption_ov024_021fe698(arg0, 0x12)) return;
	if (arg0->unknown_c_ <= 1) return;
	if (HasZeroMPCost_ov024_021eadfc(arg0->unknown_8_)) return;
	char var1[0xc8];
	memset(var1, 0, 0xc8);
	*(float*)(var1 + 0xc4) = 1000.0f;
	RankCandidateAction_ov024_021f9874(arg0, var1, 0, (unsigned char)arg0->unknown_4_);
}
