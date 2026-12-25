#include <globaldefs.h>
#include "NitroSDK/Memory.h"

struct Struct_021015a0_6 {
    char unknown_0_[0x10];
    int unknown_10_;
    char unknown_14_[0x2c - 0x14];
    int unknown_2c_;
    int unknown_30_;
    int unknown_34_;
    int unknown_38_;
};
extern struct Struct_021015a0_6 gLocalWirelessLink_021015a0;
extern char gSelectedWirelessHost_021016e0;

extern "C" int StartSelectedHostConnection_0202d224(void);
extern "C" int SendPreConnectCallbackResult_0202d180(void);

// USA: func_0202dc40
extern "C" ARM int func_0202dc40(int arg0, void* arg1) {
    gLocalWirelessLink_021015a0.unknown_2c_ = 0x440;
    gLocalWirelessLink_021015a0.unknown_38_ = 0x80;
    gLocalWirelessLink_021015a0.unknown_34_ = arg0;
    gLocalWirelessLink_021015a0.unknown_10_ = 3;
    if (arg0 == 1 || arg0 == 3 || arg0 == 5) {
        VectorizedInvertedMemcpy(arg1, &gSelectedWirelessHost_021016e0, 0xc0);
        if (gLocalWirelessLink_021015a0.unknown_30_ != 0) {
            return SendPreConnectCallbackResult_0202d180();
        }
        return StartSelectedHostConnection_0202d224();
    }
    return 0;
}
