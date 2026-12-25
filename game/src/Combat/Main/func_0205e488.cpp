#include <globaldefs.h>

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void SaveAndDisableVCounterInterrupt_020d8654(void);
extern "C" void* func_0202ae18(void);
extern "C" int func_0205e218(void** arg0);
extern "C" void* GetOwnLocalWirelessPlayerRecord_0202c19c(void* wireless);
extern "C" void RestoreVCounterInterrupt_020d8694(void);

struct Struct_0205e488 {
    unsigned char unknown_0_[0x10];
    unsigned char slotKind_10_;
    unsigned char unknown_11_[0x14 - 0x11];
};

// USA: AreAllOutgoingPacketsSent_0205e488
extern "C" ARM int AreAllOutgoingPacketsSent_0205e488(void* packetQueue) {
    SaveAndDisableVCounterInterrupt_020d8654();
    int isAllSent = 0;
    void* wireless = func_0202ae18();
    if (func_0205e218((void**)((char*)packetQueue + 0x150c))) {
        isAllSent = 1;
        struct Struct_0205e488* ownRecord = (struct Struct_0205e488*)GetOwnLocalWirelessPlayerRecord_0202c19c(wireless);
        for (int i = 0; i < 5; i++) {
            if (ownRecord[i].slotKind_10_ != 0xff) {
                isAllSent = 0;
                break;
            }
        }
    }
    RestoreVCounterInterrupt_020d8694();
    return isAllSent;
}
