#include <globaldefs.h>

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void* func_0202ae18(void);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);

struct WirelessLock_0208ab34_2 {
    unsigned char ownerObjectIndex_0_;
    unsigned char lockId_1_;
    unsigned char state_2_;
    unsigned char unknown_3_;
};

// USA: FindWirelessLock_020e3054
extern "C" ARM struct WirelessLock_0208ab34_2* FindWirelessLock_020e3054(struct WirelessLock_0208ab34_2* locks, int lockId) {
    int i;
    if (!IsLocalWirelessOn_0202b7d8((int*)func_0202ae18())) return NULL;
    for (i = 0; i < 8; i++) {
        if (locks->lockId_1_ == lockId) return locks;
        locks++;
    }
    return NULL;
}
