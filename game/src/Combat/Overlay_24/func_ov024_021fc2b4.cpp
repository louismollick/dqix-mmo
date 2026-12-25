#include <globaldefs.h>

extern "C" int TrySelectTacticOption_ov024_021fe698(void* tacticAI, int option);
extern "C" void EvaluateEnemyStatusAction_ov024_021fdf04(void* tacticAI, int statusEffect);
extern "C" void EvaluatePartyStatusAction_ov024_021fd954(void* tacticAI, int statusEffect);

// USA: func_ov024_021fc2b4
extern "C" ARM void func_ov024_021fc2b4(void* arg0) {
	void* var0 = *(void**)((char*)arg0 + 0x64c);
	unsigned int var1 = *(unsigned int*)((char*)var0 + 0x8);
	unsigned int var2 = (var1 << 0x16) >> 0x1e;
	if (var2 == 1) {
		if (!TrySelectTacticOption_ov024_021fe698(arg0, 0x10)) {
			return;
		}
		EvaluateEnemyStatusAction_ov024_021fdf04(arg0, 0x16);
		return;
	}
	if (*(unsigned char*)((char*)arg0 + 0x6b) == 0) {
		return;
	}
	if (!TrySelectTacticOption_ov024_021fe698(arg0, 0xa)) {
		return;
	}
	EvaluatePartyStatusAction_ov024_021fd954(arg0, 0x16);
}
