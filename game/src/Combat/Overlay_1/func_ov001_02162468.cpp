#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

extern "C" void SendPartyToTemple_ov017_0219ff58(void* gameResources, int isFieldTravel, int isLoadQueued, int isPartyRestored);

// USA: func_ov001_02162468
extern "C" ARM int func_ov001_02162468(void) {
    GameResources* var0 = GetGameResources();
    SendPartyToTemple_ov017_0219ff58(var0, 0, 1, 0);
    return 1;
}
