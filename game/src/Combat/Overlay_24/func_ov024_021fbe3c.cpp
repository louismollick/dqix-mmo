#include <globaldefs.h>

extern "C" int TrySelectTacticOption_ov024_021fe698(char* tacticAI, int option);
extern "C" int EvaluateEnemyStatusAction_ov024_021fdf04(void* tacticAI, int statusEffect);
extern "C" int EvaluatePartyStatusAction_ov024_021fd954(void* tacticAI, int statusEffect);

struct Struct_ov024_021fbe3c { unsigned int unknown_0_0_ : 8; unsigned int unknown_1_0_ : 2; };

// USA: func_ov024_021fbe3c
extern "C" ARM int func_ov024_021fbe3c(void* arg0) {
	void* var0 = *(void**)((char*)arg0 + 0x64c);
	struct Struct_ov024_021fbe3c* var1 = (struct Struct_ov024_021fbe3c*)((char*)var0 + 8);
	int var2;
	if (var1->unknown_1_0_ == 1) {
		var2 = TrySelectTacticOption_ov024_021fe698((char*)arg0, 3);
		if (!var2) {
			return var2;
		}
		var2 = TrySelectTacticOption_ov024_021fe698((char*)arg0, 0xf);
		if (!var2) {
			return var2;
		}
		return EvaluateEnemyStatusAction_ov024_021fdf04(arg0, 0x13);
	} else {
		var2 = TrySelectTacticOption_ov024_021fe698((char*)arg0, 3);
		if (!var2) {
			return var2;
		}
		var2 = TrySelectTacticOption_ov024_021fe698((char*)arg0, 7);
		if (!var2) {
			return var2;
		}
		return EvaluatePartyStatusAction_ov024_021fd954(arg0, 0x13);
	}
}
