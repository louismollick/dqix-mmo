#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/Brightness.h"
#include "Resource/GameResources.h"
#include "NitroSDK/OverlayId.h"

extern "C" int IsOverlayLoaded_020a18f4(unsigned int overlayId);
extern char gDTCMData_027e0000;

// USA: HandleVBlankInterrupt_02012bd8
extern "C" ARM void HandleVBlankInterrupt_02012bd8() {
    if (IsOverlayLoaded_020a18f4(OVERLAY_ID(17))) {
        GetGameResources();
        if (GetGameResources() != NULL) {
            ApplyBrightness(GetGameResources());
        }
    }
    (*(int*)((char*)GameState::GetInstance() + 0x3c8))++;
    *(unsigned int*)((char*)&gDTCMData_027e0000 + 0x3ff8) |= 1;
}
