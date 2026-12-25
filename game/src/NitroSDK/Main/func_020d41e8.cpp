#include <globaldefs.h>

extern unsigned short gWirelessIPC_021142e0;

// USA: CheckWirelessDriverStarted_020d41e8
extern "C" ARM int CheckWirelessDriverStarted_020d41e8(void) {
    return gWirelessIPC_021142e0 ? 0 : 3;
}
