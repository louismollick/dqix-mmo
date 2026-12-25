#include <globaldefs.h>


unsigned int DisableIRQInterrupts(void);
void ResetAllDMAChannels(void);

extern "C" int func_020ce758(void);
extern "C" void BusyWait_020c976c(unsigned int id);
extern "C" void WaitForInterrupt_020c9bf0(void);

// USA: func_020ce7a4
// Fatal-shutdown sequence: drain pending work via func_020ce758/BusyWait_020c976c,
// then disable interrupts, reset DMA, and halt forever (its result never exists).
extern "C" ARM int func_020ce7a4(void) {
    if (func_020ce758()) {
        do {
            BusyWait_020c976c(0xa3a47);
        } while (func_020ce758());
    }
    DisableIRQInterrupts();
    ResetAllDMAChannels();
    for (;;) {
        WaitForInterrupt_020c9bf0();
    }
}
