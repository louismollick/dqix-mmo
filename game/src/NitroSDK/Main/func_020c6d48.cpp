#include <globaldefs.h>
#include <NitroSDK/DTCM.h>

#define SDK_IRQ_STACKSIZE 0x400

// USA: func_020c6d48
extern "C" ARM void func_020c6d48()
{
    *(unsigned int*)((unsigned long)&gDTCMData_027e0000 + 0x3f80 - sizeof(unsigned int)) = STACK_BOTTOM_MAGIC;
    *(unsigned int*)((unsigned long)&gDTCMData_027e0000 + 0x3f80 - (long)SDK_IRQ_STACKSIZE) = STACK_TOP_MAGIC;
}
