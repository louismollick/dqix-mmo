#include <globaldefs.h>
#include "NitroSDK/Memory.h"

extern "C" void LockSaveMemoryAccess_020d0040(int lockOwnerID);
extern "C" int GetSaveMemoryKind_020d06d4();
extern "C" void UnlockSaveMemoryAccess_020d0050(int lockOwnerID);
extern "C" void func_020758a4(void* arg0);
int GetCardReadManagerSharedStatus();
extern "C" int AwaitCardReadManagerIdle_020d0834();
extern "C" void func_020d05ec(const void* arg0, int arg1, unsigned int arg2, void (*arg3)(void*), int arg4, int arg5, int arg6, int arg7, int arg8);

struct Struct_02108dfc {
    unsigned char unknown_0_;
    unsigned char unknown_1_;
    unsigned short lockOwnerID_2_;
    void* pSaveBuffer_4_;
};

extern struct Struct_02108dfc gSaveMemoryState_02108dfc;
extern unsigned char data_020f0dc8;

// USA: WriteSaveMemory_02075acc
extern "C" ARM int WriteSaveMemory_02075acc(int offset, void* source, unsigned int length, int isAsync) {
    int isSuccess;
    int isSaveMemoryKind1;
    int isSaveMemoryKind2;
    int isSaveMemoryKind3;

    if (gSaveMemoryState_02108dfc.pSaveBuffer_4_ != 0) {
        if (offset >= 0x8000) {
            offset -= 0x8000;
        }
        VectorizedInvertedMemcpy(source, (void*)((unsigned char*)gSaveMemoryState_02108dfc.pSaveBuffer_4_ + offset), length);
        return 1;
    }

    if (data_020f0dc8 == 0) {
        return 0;
    }

    gSaveMemoryState_02108dfc.unknown_0_ = 0;
    isSuccess = 1;
    LockSaveMemoryAccess_020d0040((int)gSaveMemoryState_02108dfc.lockOwnerID_2_);

    isSaveMemoryKind1 = (GetSaveMemoryKind_020d06d4() & 0xff) == 1;
    if (isSaveMemoryKind1) {
        func_020d05ec(source, offset, length, func_020758a4, 0, 1, 8, 10, 2);
    } else {
        isSaveMemoryKind2 = (GetSaveMemoryKind_020d06d4() & 0xff) == 2;
        if (isSaveMemoryKind2) {
            func_020d05ec(source, offset, length, func_020758a4, 0, 1, 7, 10, 2);
        } else {
            isSaveMemoryKind3 = (GetSaveMemoryKind_020d06d4() & 0xff) == 3;
            if (isSaveMemoryKind3) {
                func_020d05ec(source, offset, length, func_020758a4, 0, 1, 8, 10, 2);
            }
        }
    }

    if (isAsync != 0) {
        if (GetCardReadManagerSharedStatus() != 0) {
            isSuccess = 0;
        }
    } else {
        AwaitCardReadManagerIdle_020d0834();
        if (GetCardReadManagerSharedStatus() != 0) {
            isSuccess = 0;
        }
        UnlockSaveMemoryAccess_020d0050((int)gSaveMemoryState_02108dfc.lockOwnerID_2_);
        gSaveMemoryState_02108dfc.unknown_0_ = 1;
    }

    return isSuccess;
}
