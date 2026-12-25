#include <globaldefs.h>
#include "GameState/GameState.h"
#include "GameState/Field3b0.h"
#include "Input/Input.h"

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

extern "C" void EnableCameraFollow_020a2794(void* camera);
extern "C" void DisableCameraFollow_020a27a0(void* camera);

// USA: UpdateViewerCameraControl_ov015_021925a8
extern "C" ARM int UpdateViewerCameraControl_ov015_021925a8() {
    GameState* gameState = GameState::GetInstance();
    if (!gameState) return 0;
    void* camera = func_020100bc(gameState);
    if (!camera) return 0;
    if (g_keyManager.TestKeysHeld(0xc00)) {
        EnableCameraFollow_020a2794(camera);
        return 1;
    }
    DisableCameraFollow_020a27a0(camera);
    return 0;
}
