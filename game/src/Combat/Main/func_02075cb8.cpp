#include <globaldefs.h>
extern "C" void UnlockSaveMemoryAccess_020d0050(int);


struct Struct_02108dfc {
    unsigned char unknown_0_;
    unsigned char unknown_1_;
    unsigned short lockOwnerID_2_;
};

extern struct Struct_02108dfc gSaveMemoryState_02108dfc;

// USA: FinishSaveMemoryAccess_02075cb8
extern "C" ARM void FinishSaveMemoryAccess_02075cb8(void) {
    UnlockSaveMemoryAccess_020d0050((int)(gSaveMemoryState_02108dfc.lockOwnerID_2_));
    gSaveMemoryState_02108dfc.unknown_0_ = 1;
}
