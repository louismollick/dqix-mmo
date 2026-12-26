#include <globaldefs.h>

extern char gLocalWirelessLink_021015a0;

// A host search fails at once with error 3, without a wireless driver.
// USA: func_0202cd50
extern "C" ARM int func_0202cd50(int (*arg0)(void*), int arg1) {
    *(void**)(&gLocalWirelessLink_021015a0 + 0x44) = (void*)arg0;
    *(unsigned short*)(&gLocalWirelessLink_021015a0 + 0x8) = (unsigned short)arg1;
    *(unsigned short*)(&gLocalWirelessLink_021015a0 + 0x4) = 0;
    *(int*)(&gLocalWirelessLink_021015a0 + 0x48) = 3;
    *(int*)(&gLocalWirelessLink_021015a0 + 0x10) = 9;
    return 0;
}
