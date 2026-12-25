#include <globaldefs.h>
enum { Enum_02026b7c_150 = 0x96 };
enum { Enum_02026b7c_2560 = 0xa00 };

#include "GameState/GameState.h"


// USA: InvalidatePartyMapIcons_02026b7c
extern "C" ARM void InvalidatePartyMapIcons_02026b7c(unsigned char* subScreenDisplay) {
    GameState* gameState = GameState::GetInstance();
    int i;
    subScreenDisplay += Enum_02026b7c_150;
    for (i = 0; i < 4; i++) {
        if (gameState->GetGameObjectByIndex(i)) {
            subScreenDisplay[Enum_02026b7c_2560] |= (1 << i);
        }
    }
}
