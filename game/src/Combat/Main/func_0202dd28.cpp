#include <globaldefs.h>

extern char gLocalWirelessLink_021015a0;

// Ends a Visit or a failed start alike. The driver was never running, so the
// reset always reported error 3 and left the link in state 10.
// USA: ResetLocalWirelessLink_0202dd28
extern "C" ARM void ResetLocalWirelessLink_0202dd28(void) {
    *(int*)(&gLocalWirelessLink_021015a0 + 0x48) = 3;
    *(int*)(&gLocalWirelessLink_021015a0 + 0x10) = 10;
}
