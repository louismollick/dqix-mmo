#include <globaldefs.h>
#include "Input/Input.h"

extern "C" void UpdateLidSleep_02012de8(void);
extern "C" void UpdateInputLock_020e123c(void);

// USA: UpdateInput_02012efc
extern "C" ARM void UpdateInput_02012efc(void) {
    UpdateLidSleep_02012de8();
    UpdateInputLock_020e123c();
    g_keyManager.RefreshKeys();
    g_touchInput.RefreshState();
}
