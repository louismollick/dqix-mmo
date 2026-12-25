#include <globaldefs.h>

extern char gLocalWirelessLink_021015a0;
extern "C" int func_020d5204(int arg0);
extern "C" void SetLocalWirelessLinkError_0202c848(int errorCode);
extern "C" void func_0202c9ac(void*);

// USA: RequestLocalWirelessHosting_0202c958
extern "C" ARM int RequestLocalWirelessHosting_0202c958(void) {
    int linkState = *(int*)(&gLocalWirelessLink_021015a0 + 0x10);
    if ((unsigned int)(linkState - 4) <= 2) {
        return 1;
    }
    int requestResult = func_020d5204((int)func_0202c9ac);
    if (requestResult != 2) {
        SetLocalWirelessLinkError_0202c848(requestResult);
        return 0;
    }
    *(short*)(&gLocalWirelessLink_021015a0 + 0x0) = 0;
    *(short*)(&gLocalWirelessLink_021015a0 + 0xa) = 1;
    return 1;
}
