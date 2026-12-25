#include <globaldefs.h>

// USA: SuspendNPCGraphics_0203d008
extern "C" ARM void SuspendNPCGraphics_0203d008(unsigned char* npcManager) {
    *(int*)(npcManager + 0x98) |= 1;
}
