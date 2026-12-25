#include <globaldefs.h>

extern char gLocalWirelessLink_021015a0;
extern char gSelectedWirelessHost_021016e0;
extern char data_02101614;

extern "C" void func_0202d2a4(void*);
extern "C" int func_020d54d0(void* arg0, void* arg1, void* arg2, int arg3, unsigned short arg4);
extern "C" void SetLocalWirelessLinkError_0202c848(int errorCode);

// USA: StartSelectedHostConnection_0202d224
extern "C" ARM int StartSelectedHostConnection_0202d224(void) {
    int linkState = *(int*)(&gLocalWirelessLink_021015a0 + 0x10);
    if (!(linkState != 4 && linkState != 6 && linkState != 5))
        return 1;
    *(int*)(&gLocalWirelessLink_021015a0 + 0x10) = 3;
    int hasPreConnectCallback = (*(int*)(&gLocalWirelessLink_021015a0 + 0x30) != 0);
    int requestResult = func_020d54d0((void*)func_0202d2a4, &gSelectedWirelessHost_021016e0, &data_02101614, 1, hasPreConnectCallback);
    if (requestResult == 2)
        return 1;
    SetLocalWirelessLinkError_0202c848(requestResult);
    return 0;
}
