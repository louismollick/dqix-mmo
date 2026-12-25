#include <globaldefs.h>

// USA: ReviveWithHP_0208902c
extern "C" ARM void ReviveWithHP_0208902c(unsigned char* stats, int hp) {
    unsigned int statusFlags = *(unsigned int*)(stats + 0x14);
    int isCursed = 0;
    if (statusFlags & 0x4) {
        isCursed = 1;
    }
    *(unsigned int*)(stats + 0x14) = 0;
    *(unsigned int*)(stats + 0x18) = 0;
    if (isCursed) {
        *(unsigned int*)(stats + 0x14) |= 0x4;
    }
    *(unsigned short*)stats = hp;
}
