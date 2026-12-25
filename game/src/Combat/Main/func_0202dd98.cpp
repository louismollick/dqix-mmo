#include <globaldefs.h>
#if defined(jpn)
#define data_021023c0 data_02102100
#endif

struct Struct_021015a0_7 { char unknown_0_[0x10]; int linkState_10_; char unknown_14_[0x34 - 0x14]; int linkRole_34_; };
struct Struct_021023c0 { char unknown_0_[0x820]; };
extern Struct_021015a0_7 gLocalWirelessLink_021015a0;
extern Struct_021023c0 data_021023c0, gWirelessRecordShare_02102be0;
extern "C" int EndLocalWirelessHostSearch_0202d0b4();
extern "C" void ResetLocalWirelessLink_0202dd28();
extern "C" int func_020d68d0(void*);
extern "C" void SetLocalWirelessLinkError_0202c848(int);
extern "C" int func_0202d54c();
extern "C" int StopWirelessRecordShare_020d5f88(void*);
extern "C" int func_0202cca4();

static inline int inline_0202dd98() { return gLocalWirelessLink_021015a0.linkState_10_; }

// USA: StopLocalWirelessLink_0202dd98
extern "C" ARM void StopLocalWirelessLink_0202dd98() {
    if (gLocalWirelessLink_021015a0.linkState_10_ == 1) return;
    if (gLocalWirelessLink_021015a0.linkState_10_ == 2) {
        if (!EndLocalWirelessHostSearch_0202d0b4()) ResetLocalWirelessLink_0202dd28();
        return;
    }
    if (gLocalWirelessLink_021015a0.linkState_10_ != 6 && gLocalWirelessLink_021015a0.linkState_10_ != 5 && gLocalWirelessLink_021015a0.linkState_10_ != 4) {
        gLocalWirelessLink_021015a0.linkState_10_ = 3;
        ResetLocalWirelessLink_0202dd28();
        return;
    }
    gLocalWirelessLink_021015a0.linkState_10_ = 3;
    switch (gLocalWirelessLink_021015a0.linkRole_34_) {
    case 3: {
        int isGuestStopRequested;
        int linkState = inline_0202dd98();
        if (linkState != 6) isGuestStopRequested = 0;
        else {
            gLocalWirelessLink_021015a0.linkState_10_ = linkState;
            int guestErrorCode = func_020d68d0(&data_021023c0);
            if (guestErrorCode) { SetLocalWirelessLinkError_0202c848(guestErrorCode); isGuestStopRequested = 0; }
            else if (!func_0202d54c()) isGuestStopRequested = 0;
            else isGuestStopRequested = 1;
        }
        if (!isGuestStopRequested) ResetLocalWirelessLink_0202dd28();
        break;
    }
    case 5:
        if (StopWirelessRecordShare_020d5f88(&gWirelessRecordShare_02102be0)) { ResetLocalWirelessLink_0202dd28(); break; }
    case 1:
        if (!func_0202d54c()) ResetLocalWirelessLink_0202dd28();
        break;
    case 2: {
        int isHostStopRequested;
        int hostErrorCode = func_020d68d0(&data_021023c0);
        if (hostErrorCode) { SetLocalWirelessLinkError_0202c848(hostErrorCode); isHostStopRequested = 0; }
        else if (func_0202cca4()) isHostStopRequested = 1;
        else { ResetLocalWirelessLink_0202dd28(); isHostStopRequested = 0; }
        if (!isHostStopRequested) ResetLocalWirelessLink_0202dd28();
        break;
    }
    case 4:
        if (StopWirelessRecordShare_020d5f88(&gWirelessRecordShare_02102be0)) { ResetLocalWirelessLink_0202dd28(); break; }
    case 0:
        if (!func_0202cca4()) ResetLocalWirelessLink_0202dd28();
        break;
    }
}
