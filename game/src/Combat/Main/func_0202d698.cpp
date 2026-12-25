#include <globaldefs.h>

extern char gLocalWirelessLink_021015a0;

// USA: GetLocalWirelessLinkConsoleMask_0202d698
extern "C" ARM unsigned short GetLocalWirelessLinkConsoleMask_0202d698(void) {
    return *(unsigned short*)(&gLocalWirelessLink_021015a0 + 0xa);
}
