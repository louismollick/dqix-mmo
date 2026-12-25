#include <globaldefs.h>
extern "C" int ShutDownWirelessDriver_020d503c(int);

extern char gLocalWirelessLink_021015a0;
extern "C" void func_0202d664(unsigned short*);

// USA: ShutDownLocalWirelessLink_0202df10
extern "C" ARM int ShutDownLocalWirelessLink_0202df10() {
    *(int*)(&gLocalWirelessLink_021015a0 + 0x10) = 3;
    if (ShutDownWirelessDriver_020d503c((int)((void*)func_0202d664)) != 2) {
        *(int*)(&gLocalWirelessLink_021015a0 + 0x10) = 9;
        return 0;
    }
    *(short*)(&gLocalWirelessLink_021015a0 + 0xe) = 0;
    return 1;
}
