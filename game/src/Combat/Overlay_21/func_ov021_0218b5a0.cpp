#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

extern "C" void _Z25InitializeBrightnessStateP13GameResources(void*);

// USA: InitHeroCreationScene_ov021_0218b5a0
extern "C" ARM void InitHeroCreationScene_ov021_0218b5a0(unsigned char* scene) {
    _Z25InitializeBrightnessStateP13GameResources(scene);
    ((SafeAllocator*)(scene + 0x2c))->ResetAllocatorPointer();
    *(unsigned int*)(scene + 0x40) = 0;
    *(unsigned int*)(scene + 0xb8) = 0;
}
