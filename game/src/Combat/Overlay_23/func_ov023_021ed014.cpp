#include <globaldefs.h>
#include "Input/Input.h"

struct SoundEffectManager_02108760;
extern struct SoundEffectManager_02108760 gSoundEffectManager_02108760;

extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern bool SuspendedBattleRecap();

// USA: IsAccoladeAdvancePressed_ov023_021ed014
extern "C" ARM int IsAccoladeAdvancePressed_ov023_021ed014(struct Struct_ov023_021ec480* arg0) {
	if (SuspendedBattleRecap()) return 1;
	if (g_keyManager.TestKeysPressed(0xf03) == 0 && g_touchInput.pressed_ == 0) {
		return 0;
	}
	PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
	return 1;
}
