#include <globaldefs.h>

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void* func_0202ae18(void);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);

struct LocalWireless_0202c508 { int state_0_; };
extern "C" int IsNotLocalWirelessGuest_0202c508(LocalWireless_0202c508* wireless);

struct WirelessLock_0208ab34_2 { unsigned char ownerObjectIndex_0_; unsigned char lockId_1_; unsigned char state_2_; unsigned char unknown_3_; };
struct Struct_020e30a4 { unsigned char unknown_0_; unsigned char unknown_1_; unsigned char unknown_2_; unsigned char unknown_3_; };
extern "C" WirelessLock_0208ab34_2* FindWirelessLock_020e3054(WirelessLock_0208ab34_2* locks, int lockId);
extern "C" Struct_020e30a4* func_020e30a4(Struct_020e30a4* arg0);

struct Struct_020e3004_2 { unsigned char ownerObjectIndex_0_; unsigned char unknown_1_; unsigned char unknown_2_; unsigned char unknown_3_; };
extern "C" void func_020e303c(Struct_020e3004_2* arg0);

extern "C" void func_ov017_021ceae4(unsigned char arg0, unsigned char arg1, unsigned char arg2);

// USA: RequestWirelessLock_020e321c
extern "C" ARM void RequestWirelessLock_020e321c(WirelessLock_0208ab34_2* locks, int lockId, unsigned char ownerObjectIndex) {
    int* wireless = (int*)func_0202ae18();
    if (!IsLocalWirelessOn_0202b7d8(wireless)) return;

    if (IsNotLocalWirelessGuest_0202c508((LocalWireless_0202c508*)wireless)) {
        unsigned char isGranted = 0;
        WirelessLock_0208ab34_2* lock = FindWirelessLock_020e3054(locks, lockId);
        if (lock && lock->state_2_ == 1 && lock->ownerObjectIndex_0_ == ownerObjectIndex) return;

        if (!lock || lock->state_2_ == 0) {
            if (!lock) {
                lock = (WirelessLock_0208ab34_2*)func_020e30a4((Struct_020e30a4*)locks);
            }
            if (lock) {
                func_020e303c((Struct_020e3004_2*)lock);
                lock->lockId_1_ = (unsigned char)lockId;
                isGranted = 1;
                lock->state_2_ = isGranted;
                lock->ownerObjectIndex_0_ = ownerObjectIndex;
            }
        }

        if (ownerObjectIndex == 0) return;
        func_ov017_021ceae4(isGranted, lockId, ownerObjectIndex);
    } else {
        func_ov017_021ceae4(1, lockId, ownerObjectIndex);
        WirelessLock_0208ab34_2* requestedLock = FindWirelessLock_020e3054(locks, lockId);
        if (!requestedLock) {
            requestedLock = (WirelessLock_0208ab34_2*)func_020e30a4((Struct_020e30a4*)locks);
        }
        func_020e303c((Struct_020e3004_2*)requestedLock);
        requestedLock->lockId_1_ = (unsigned char)lockId;
        requestedLock->state_2_ = 2;
        requestedLock->ownerObjectIndex_0_ = ownerObjectIndex;
    }
}
