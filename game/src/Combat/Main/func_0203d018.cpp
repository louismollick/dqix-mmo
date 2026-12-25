#include <globaldefs.h>

// USA: ResumeNPCGraphics_0203d018
extern "C" ARM void ResumeNPCGraphics_0203d018(unsigned char* npcManager) {
    *(int*)(npcManager + 0x98) &= ~1;
}
