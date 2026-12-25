#include <globaldefs.h>

extern "C" unsigned char* FindCombatantAppearanceFlags_ov017_0219219c(void*, int);

// USA: GetCombatantAppearanceFlags_ov017_02191b58
extern "C" ARM int GetCombatantAppearanceFlags_ov017_02191b58(void* gameResources, int combatantIndex) {
	unsigned char* appearanceFlags = FindCombatantAppearanceFlags_ov017_0219219c(gameResources, combatantIndex);
	return appearanceFlags ? *appearanceFlags : 0;
}
