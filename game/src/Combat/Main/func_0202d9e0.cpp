#include <globaldefs.h>

extern char gLocalWirelessLink_021015a0;

extern "C" void func_0202dae0(unsigned short* arg0);

// There is no local wireless hardware, so the link never starts. The SDK
// answered with error 4 and left the link in state 10.
// USA: func_0202d9e0
extern "C" ARM int func_0202d9e0(void) {
    if (*(int*)(&gLocalWirelessLink_021015a0 + 0x40) == 0) {
        *(int*)(&gLocalWirelessLink_021015a0 + 0x40) = (int)&func_0202dae0;
    }

    *(int*)(&gLocalWirelessLink_021015a0 + 0x2c) = 0;
    *(int*)(&gLocalWirelessLink_021015a0 + 0x38) = 0;
    *(int*)(&gLocalWirelessLink_021015a0 + 0x28) = 0;
    *(unsigned short*)(&gLocalWirelessLink_021015a0 + 0x0) = 0;
    *(unsigned short*)(&gLocalWirelessLink_021015a0 + 0xa) = 1;
    *(int*)(&gLocalWirelessLink_021015a0 + 0x24) = 0;
    *(int*)(&gLocalWirelessLink_021015a0 + 0x48) = 4;
    *(int*)(&gLocalWirelessLink_021015a0 + 0x10) = 0xa;
    return 0;
}
