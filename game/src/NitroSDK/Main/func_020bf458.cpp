#include <globaldefs.h>
#include "NitroSDK/Memory/SignedAllocator.h"

unsigned int DisableIRQInterrupts(void);
unsigned int SetIRQInterruptState(int mask);

extern SignedAllocatorList gFreeStreamBufferRequests_021103bc;

// USA: func_020bf458
extern "C" ARM void func_020bf458(SignedAllocatorHeader* arg0) {
    unsigned int var0 = DisableIRQInterrupts();
    gFreeStreamBufferRequests_021103bc.InsertAtEnd(arg0);
    SetIRQInterruptState(var0);
}
