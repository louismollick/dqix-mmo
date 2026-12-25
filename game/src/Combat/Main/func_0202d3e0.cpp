#include <globaldefs.h>
#include "NitroSDK/RequestSubmission.h"

#if defined(jpn)
#define data_021023c0 data_02102100
#define data_020ef7a8 data_020ef698
#endif

struct Struct_0202d3e0 { unsigned short unknown_0_, unknown_2_, unknown_4_; };
struct Struct_021015a0_4 {
    char unknown_0_[0x10];
    int unknown_10_;
    int unknown_14_;
    void (*unknown_18_)(Struct_0202d3e0*);
    char unknown_1c_[0x34 - 0x1c];
    int unknown_34_;
};
extern Struct_021015a0_4 gLocalWirelessLink_021015a0 __attribute__((aligned(4)));
struct Struct_021023c0;
extern Struct_021023c0 data_021023c0, gWirelessRecordShare_02102be0;
extern int data_020ef7a8;
extern "C" void SetLocalWirelessLinkError_0202c848(int);
extern "C" void StopLocalWirelessLink_0202dd98();

// USA: func_0202d3e0
extern "C" ARM void func_0202d3e0(Struct_0202d3e0* arg0) {
    if (arg0->unknown_2_ != 0) {
        if (arg0->unknown_2_ != 15 && arg0->unknown_2_ != 9 && arg0->unknown_2_ != 13) {
            SetLocalWirelessLinkError_0202c848(arg0->unknown_2_);
            gLocalWirelessLink_021015a0.unknown_10_ = 9;
        }
    } else {
        switch (arg0->unknown_4_) {
        case 10:
            if (gLocalWirelessLink_021015a0.unknown_34_ == 3) {
                if (gLocalWirelessLink_021015a0.unknown_10_ == 6) break;
                if (gLocalWirelessLink_021015a0.unknown_10_ == 4) {
                    int var0;
                    if (gLocalWirelessLink_021015a0.unknown_10_ == 6) var0 = 1;
                    else if (gLocalWirelessLink_021015a0.unknown_10_ != 4) var0 = 0;
                    else {
                        gLocalWirelessLink_021015a0.unknown_10_ = 6;
                        int var1 = func_020d68b4(&data_021023c0, 13);
                        if (var1 == 0) var0 = 1;
                        else { SetLocalWirelessLinkError_0202c848(var1); var0 = 0; }
                    }
                    if (!var0) StopLocalWirelessLink_0202dd98();
                    break;
                }
            } else if (gLocalWirelessLink_021015a0.unknown_34_ == 5) {
                int var2 = 15;
                int var3 = StartWirelessRecordShare_020d5d34(&gWirelessRecordShare_02102be0, 13, var2, 0x74, data_020ef7a8);
                if (var3) {
                    SetLocalWirelessLinkError_0202c848(var3);
                    StopLocalWirelessLink_0202dd98();
                } else {
                    gLocalWirelessLink_021015a0.unknown_10_ = 5;
                    if (gLocalWirelessLink_021015a0.unknown_18_) gLocalWirelessLink_021015a0.unknown_18_(arg0);
                }
                break;
            }
            gLocalWirelessLink_021015a0.unknown_10_ = 4;
            if (gLocalWirelessLink_021015a0.unknown_18_) gLocalWirelessLink_021015a0.unknown_18_(arg0);
            break;
        case 11:
        case 12:
        case 13:
            break;
        }
    }
}
