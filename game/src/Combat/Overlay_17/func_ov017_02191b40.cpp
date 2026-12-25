#include <globaldefs.h>

extern "C" unsigned char* FindCombatantAppearanceFlags_ov017_0219219c(void*, int);

// USA: func_ov017_02191b40
extern "C" ARM void func_ov017_02191b40(void* gameResources, int combatantIndex) {
	unsigned char* var0 = FindCombatantAppearanceFlags_ov017_0219219c(gameResources, combatantIndex);
	if (var0) {
		*var0 = 0;
	}
}
