#include <globaldefs.h>
extern "C" int func_020d68dc(int, unsigned int, void*);

extern char gLocalWirelessLink_021015a0;
extern char data_02101600;
extern char gSelectedWirelessHost_021016e0;
extern "C" void SetLocalWirelessLinkError_0202c848(int errorCode);
extern "C" void func_0202d1e4(unsigned short* arg0);

typedef int (*Type_0202d180)(void*, void*);

// USA: SendPreConnectCallbackResult_0202d180
extern "C" ARM int SendPreConnectCallbackResult_0202d180(void) {
    *(int*)(&gLocalWirelessLink_021015a0 + 0x10) = 3;
    Type_0202d180 preConnectCallback = *(Type_0202d180*)(&gLocalWirelessLink_021015a0 + 0x30);
    int callbackResult = preConnectCallback(&data_02101600, &gSelectedWirelessHost_021016e0);
    int requestResult = func_020d68dc((int)((void*)func_0202d1e4), (unsigned int)(callbackResult), (void*)(&data_02101600));
    if (requestResult == 2) {
        return 1;
    }
    SetLocalWirelessLinkError_0202c848(requestResult);
    *(int*)(&gLocalWirelessLink_021015a0 + 0x10) = 9;
    return 0;
}
