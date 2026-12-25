#include <globaldefs.h>

extern "C" int RequestCombatantStatusLooks_ov017_02191fec(int gameResources, int combatantIndex, int arg2);
extern "C" void ApplyPartyMemberTint_ov017_0218fd34(int gameResources, int memberIndex, int color);

// USA: TintPartyMemberPalettes_ov017_0218fcf8
extern "C" ARM void TintPartyMemberPalettes_ov017_0218fcf8(int gameResources, int memberIndex, int color) {
	int isTintAllowed = RequestCombatantStatusLooks_ov017_02191fec(gameResources, memberIndex, color) != 0;
	if (!isTintAllowed) {
		return;
	}
	ApplyPartyMemberTint_ov017_0218fd34(gameResources, memberIndex, color);
}
