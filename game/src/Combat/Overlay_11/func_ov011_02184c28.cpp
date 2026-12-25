#include <globaldefs.h>

// USA: SetMenuHostDisconnectedHandler_ov011_02184c28
extern "C" ARM void SetMenuHostDisconnectedHandler_ov011_02184c28(void* menu, int handler) {
    *(int*)((char*)menu + 0x1dc) = handler;
}
