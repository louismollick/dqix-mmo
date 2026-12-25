#include <globaldefs.h>
#include "NitroSDK/Memory.h"

struct Struct_02108dfc {
    unsigned char unknown_0_;
    unsigned char unknown_1_;
    unsigned short lockOwnerID_2_;
    char* pSaveBuffer_4_;
};

extern struct Struct_02108dfc gSaveMemoryState_02108dfc;
extern unsigned char data_020f0dc8;

extern "C" void LockSaveMemoryAccess_020d0040(int lockOwnerID);
extern "C" int GetSaveMemoryKind_020d06d4();
extern "C" void UnlockSaveMemoryAccess_020d0050(int lockOwnerID);
int GetCardReadManagerSharedStatus();
extern "C" int AwaitCardReadManagerIdle_020d0834();
extern "C" void func_020758a0(void* arg0);
extern "C" void func_020d05ec(int arg0, int arg1, int arg2, void* arg3, int arg4, int arg5, int arg6, int arg7, int arg8);

// USA: ReadSaveMemory_02075910
extern "C" ARM int ReadSaveMemory_02075910(int offset, int destination, int length, int isAsync) {
    if (gSaveMemoryState_02108dfc.pSaveBuffer_4_) {
        if (offset >= 0x8000) {
            offset -= 0x8000;
        }
        VectorizedInvertedMemcpy(gSaveMemoryState_02108dfc.pSaveBuffer_4_ + offset, (void*)destination, (unsigned int)length);
        return 1;
    }

    if (data_020f0dc8 == 0) {
        return 0;
    }

    gSaveMemoryState_02108dfc.unknown_0_ = 0;
    int isSuccess = 1;
    LockSaveMemoryAccess_020d0040((int)gSaveMemoryState_02108dfc.lockOwnerID_2_);

    int isKnownSaveMemoryKind = ((GetSaveMemoryKind_020d06d4() & 0xff) == 1);
    if (isKnownSaveMemoryKind) {
        func_020d05ec(offset, destination, length, (void*)func_020758a0, 0, 1, 6, 1, 0);
    } else {
        isKnownSaveMemoryKind = ((GetSaveMemoryKind_020d06d4() & 0xff) == 2);
        if (isKnownSaveMemoryKind) {
            func_020d05ec(offset, destination, length, (void*)func_020758a0, 0, 1, 6, 1, 0);
        } else {
            isKnownSaveMemoryKind = ((GetSaveMemoryKind_020d06d4() & 0xff) == 3);
            if (isKnownSaveMemoryKind) {
                func_020d05ec(offset, destination, length, (void*)func_020758a0, 0, 1, 6, 1, 0);
            }
        }
    }

    if (isAsync) {
        if (GetCardReadManagerSharedStatus()) {
            isSuccess = 0;
        }
    } else {
        AwaitCardReadManagerIdle_020d0834();
        if (GetCardReadManagerSharedStatus()) {
            isSuccess = 0;
        }
        UnlockSaveMemoryAccess_020d0050((int)gSaveMemoryState_02108dfc.lockOwnerID_2_);
        gSaveMemoryState_02108dfc.unknown_0_ = 1;
    }

    return isSuccess;
}
