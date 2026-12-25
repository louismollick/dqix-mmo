#include <globaldefs.h>

extern "C" int StopWirelessRecordShare_020d5f88(void* recordShare);
extern "C" void SetLocalWirelessLinkError_0202c848(int errorCode);
extern "C" int ResetWirelessDriver_020d5004(int callback);
extern "C" void func_0202d614(unsigned short* arg0);

extern char gLocalWirelessLink_021015a0;
extern char gWirelessRecordShare_02102be0;

// USA: ResetLocalWirelessLink_0202dd28
extern "C" ARM void ResetLocalWirelessLink_0202dd28(void) {
    if (*(int*)(&gLocalWirelessLink_021015a0 + 0x10) == 5) {
        int errorCode = StopWirelessRecordShare_020d5f88(&gWirelessRecordShare_02102be0);
        if (errorCode) {
            SetLocalWirelessLinkError_0202c848(errorCode);
        }
    }

    *(int*)(&gLocalWirelessLink_021015a0 + 0x10) = 3;
    int result = ResetWirelessDriver_020d5004((int)func_0202d614);
    if (result == 2) {
        result = 1;
    } else {
        SetLocalWirelessLinkError_0202c848(result);
        result = 0;
    }

    if (result == 0) {
        *(int*)(&gLocalWirelessLink_021015a0 + 0x10) = 10;
    }
}
