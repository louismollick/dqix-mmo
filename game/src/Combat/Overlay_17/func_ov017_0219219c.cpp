#include <globaldefs.h>

// USA: FindCombatantAppearanceFlags_ov017_0219219c
extern "C" ARM void* FindCombatantAppearanceFlags_ov017_0219219c(char* gameResources, int combatantIndex) {
#if defined(jpn)
 enum {Enum_ov017_0219219c_732=0xcc, Enum_ov017_0219219c_225=0xd1, Enum_ov017_0219219c_13824=0x3400};
#else
 enum {Enum_ov017_0219219c_732=0x2dc, Enum_ov017_0219219c_225=0xe1, Enum_ov017_0219219c_13824=0x3600};
#endif
	int isPartyIndex = (combatantIndex >= 0 && combatantIndex <= 3);
	if (isPartyIndex) {
		return gameResources + Enum_ov017_0219219c_732 + 0x3400 + combatantIndex;
	}
	int isExtraIndex = (combatantIndex >= 0xc0 && combatantIndex <= 0xc7);
	if (isExtraIndex) {
		return gameResources + Enum_ov017_0219219c_225 + Enum_ov017_0219219c_13824 + (combatantIndex - 0xc0);
	}
	return NULL;
}
