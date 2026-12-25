#include <globaldefs.h>
#include "NitroSDK/Interrupts.h"

extern "C" void HandleVCounterMatchInterrupt_020c94e4(void);
extern "C" void SetVCounterMatchLine_020c383c(int line);

// USA: ArmVCounterMatchInterrupt_020c945c
extern "C" ARM void ArmVCounterMatchInterrupt_020c945c(void* alarm) {
    SetInterruptHandler(IRQ_MASK_LCD_VCOUNTER_MATCH, (const void*)HandleVCounterMatchInterrupt_020c94e4);
    SetVCounterMatchLine_020c383c(*(short*)((char*)alarm + 0x10));
    *(volatile unsigned short*)0x4000004 |= 0x20;
    EnableSpecificInterrupts(IRQ_MASK_LCD_VCOUNTER_MATCH);
}
