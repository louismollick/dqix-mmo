#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

extern "C" int RequestCombatantStatusLooks_ov017_02191fec(int gameResources, int combatantIndex);

// USA: SetPartyStatusAppearanceFlags_ov017_021c1264
extern "C" ARM void SetPartyStatusAppearanceFlags_ov017_021c1264(void) {
    GameState* gameState = GameState::GetInstance();
    int gameResources = ((int)GetGameResources());
    for (int i = 0; i < 4; i++) {
        if (gameState->GetPartyMemberByIndex(i) != NULL) {
            RequestCombatantStatusLooks_ov017_02191fec(gameResources, i);
        }
    }
}
