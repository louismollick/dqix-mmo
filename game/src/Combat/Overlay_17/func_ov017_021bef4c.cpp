#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" int GetMessageWindow_020421a0();
extern "C" void DrawMessageGlyphs_0204359c(void* window, int glyphCount);
extern "C" void UpdateMessageWindowGraphics_020439b0(void* window, int arg1);

// USA: CopyGrottoPopupTaskToVRAM_ov017_021bef4c
extern "C" ARM void CopyGrottoPopupTaskToVRAM_ov017_021bef4c(void*) {
    GameState* gameState = GameState::GetInstance();
    void* messageWindow = (void*)GetMessageWindow_020421a0();
    int tickCount = gameState->GetTickCount();
    DrawMessageGlyphs_0204359c(messageWindow, tickCount);
    UpdateMessageWindowGraphics_020439b0(messageWindow, 0);
}
