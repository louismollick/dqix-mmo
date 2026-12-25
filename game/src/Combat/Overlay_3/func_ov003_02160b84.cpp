#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" GameObject* GetGameObjectByIndex_0200ff94(GameState* gameState, int index);

// USA: CountCharactersOutsideParty_ov003_02160b84
extern "C" ARM int CountCharactersOutsideParty_ov003_02160b84(void*) {
	GameState* gameState = GameState::GetInstance();
	int count = 0;
	int i;
	for (i = 0; i < 4; i++) {
		if (GetGameObjectByIndex_0200ff94(gameState, i) != 0) count++;
	}
	return count - *((unsigned char*)GetParty_02010828(GameState::GetInstance()) + 0xf7c);
}
