#include <globaldefs.h>
#include "NitroSDK/GamecardBusOwnership.h"
#include "NitroSDK/Interrupts.h"

extern "C" void WaitByLoop(int);
unsigned short GetLockOwner(GamecardBusLock* lock);

struct Struct_020d14e4 {
    int ownerBit_0_;
    unsigned int priorState_4_;
};

// USA: AcquireGBABusWithIRQDisabled_020d14e4
extern "C" ARM void AcquireGBABusWithIRQDisabled_020d14e4(unsigned short owner, Struct_020d14e4* lockState) {
    for (;;) {
        lockState->priorState_4_ = DisableIRQInterrupts();
        int ownerBit = GetLockOwner((GamecardBusLock*)0x027fffe8) & 0x40;
        lockState->ownerBit_0_ = ownerBit;
        if (ownerBit) return;
        if (!TryAcquireGBABus(owner)) return;
        SetIRQInterruptState(lockState->priorState_4_);
        WaitByLoop(1);
    }
}
