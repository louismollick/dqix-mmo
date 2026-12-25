#include <globaldefs.h>
#include "NitroSDK/Memory.h"

extern char gLocalWirelessLink_021015a0;
extern char gWirelessHostSettings_02101640;
extern char gWirelessScanBuffer_02101b80;
extern char gSelectedWirelessHost_021016e0;
extern char data_02101614;
extern char data_02103400;

extern "C" void func_0202dae0(unsigned short* arg0);
extern "C" void func_0202db08(unsigned short* arg0);
extern "C" int StartWirelessDriver_020d4f7c(int wirelessDriver, int callback, int dmaChannel);
extern "C" void SetLocalWirelessLinkError_0202c848(int errorCode);

// USA: func_0202d9e0
extern "C" ARM int func_0202d9e0(void) {
    int var0;
    int var1;

    if (*(unsigned short*)(&gLocalWirelessLink_021015a0 + 0xe) != 0) {
        return 0;
    }

    if (*(int*)(&gLocalWirelessLink_021015a0 + 0x40) == 0) {
        *(int*)(&gLocalWirelessLink_021015a0 + 0x40) = (int)&func_0202dae0;
    }

    *(int*)(&gLocalWirelessLink_021015a0 + 0x2c) = 0;
    *(int*)(&gLocalWirelessLink_021015a0 + 0x38) = 0;
    *(int*)(&gLocalWirelessLink_021015a0 + 0x28) = 0;
    *(unsigned short*)(&gLocalWirelessLink_021015a0 + 0x0) = 0;
    *(unsigned short*)(&gLocalWirelessLink_021015a0 + 0xa) = 1;
    *(int*)(&gLocalWirelessLink_021015a0 + 0x48) = 0;
    *(int*)(&gWirelessHostSettings_02101640 + 0x0) = 0;
    *(unsigned short*)(&gWirelessHostSettings_02101640 + 0x4) = 0;

    VectorizedMemset(&gWirelessScanBuffer_02101b80, 0, 0x400);
    VectorizedMemset(&gSelectedWirelessHost_021016e0, 0, 0xc0);
    VectorizedMemset(&data_02101614, 0, 0x18);

    *(int*)(&gLocalWirelessLink_021015a0 + 0x24) = 0;
    *(int*)(&gLocalWirelessLink_021015a0 + 0x10) = 3;

    var0 = StartWirelessDriver_020d4f7c((int)&data_02103400, (int)&func_0202db08, 2);
    if (var0 == 2) {
        var1 = 1;
    } else {
        SetLocalWirelessLinkError_0202c848(var0);
        *(int*)(&gLocalWirelessLink_021015a0 + 0x10) = 0xa;
        var1 = 0;
    }

    if (var1 == 0) {
        var1 = 0;
    } else {
        var1 = 1;
        *(unsigned short*)(&gLocalWirelessLink_021015a0 + 0xe) = var1;
    }

    return var1;
}
