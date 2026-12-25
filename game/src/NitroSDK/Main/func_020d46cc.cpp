#include <globaldefs.h>

unsigned int DisableIRQInterrupts();
unsigned int SetIRQInterruptState(int mask);

extern char gWirelessIPC_021142e0;

struct Struct_020d46cc { unsigned char unknown_0_[0x150]; unsigned short localConsoleIndex_150_; };

// USA: GetLocalConsoleIndex_020d46cc
extern "C" ARM int GetLocalConsoleIndex_020d46cc(void) {
    unsigned int priorState = DisableIRQInterrupts();
    struct Struct_020d46cc* wirelessDriver = *(struct Struct_020d46cc**)(&gWirelessIPC_021142e0 + 4);
    int localConsoleIndex = wirelessDriver ? wirelessDriver->localConsoleIndex_150_ : 0;
    SetIRQInterruptState(priorState);
    return localConsoleIndex;
}
