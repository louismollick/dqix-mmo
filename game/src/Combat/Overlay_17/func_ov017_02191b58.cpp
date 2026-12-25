#include <globaldefs.h>

extern "C" unsigned char* FindCombatantAppearanceFlags_ov017_0219219c(void);

// USA: GetCombatantAppearanceFlags_ov017_02191b58
extern "C" ARM int GetCombatantAppearanceFlags_ov017_02191b58(void*, int) {
	unsigned char* appearanceFlags = FindCombatantAppearanceFlags_ov017_0219219c();
	return appearanceFlags ? *appearanceFlags : 0;
}
