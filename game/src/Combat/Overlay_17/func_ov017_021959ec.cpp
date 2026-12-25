#include <globaldefs.h>
#include "GameState/Field3b0.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

extern "C" int GetCameraClassFlags_0202e09c(int camera);
extern "C" void UpdateAnchoredBattleCamera_ov000_0216d50c(void* camera);
extern "C" void UpdateCamera_0202e0a4(int camera);

// USA: UpdateGameStateCamera_ov017_021959ec
extern "C" ARM void UpdateGameStateCamera_ov017_021959ec(void*) {
	GameState* gameState = GameState::GetInstance();
	void* camera = func_020100bc(gameState);
	if (camera == 0) return;
	if (GetCameraClassFlags_0202e09c((int)camera) & 8) {
		UpdateAnchoredBattleCamera_ov000_0216d50c(camera);
	} else {
		UpdateCamera_0202e0a4((int)camera);
	}
}
