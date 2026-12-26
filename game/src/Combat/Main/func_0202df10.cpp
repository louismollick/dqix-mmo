#include <globaldefs.h>

extern char gLocalWirelessLink_021015a0;

// USA: ShutDownLocalWirelessLink_0202df10
extern "C" ARM int ShutDownLocalWirelessLink_0202df10() {
    *(int*)(&gLocalWirelessLink_021015a0 + 0x10) = 9;
    return 0;
}
