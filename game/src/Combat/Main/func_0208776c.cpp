#include <globaldefs.h>

// USA: CanChangeAttackBuff_0208776c
extern "C" ARM int CanChangeAttackBuff_0208776c(void* stats, int isLowering) {
    unsigned char* statsBytes = (unsigned char*)stats;
    if (*(int*)(statsBytes + 0x14) & 1) {
        return 0;
    }
    if (isLowering == 0) {
        int attackBuffToRaise = (*(int*)(statsBytes + 0x58) << 29) >> 29;
        if (attackBuffToRaise < 2) {
            return 1;
        }
    } else {
        int attackBuffToLower = (*(int*)(statsBytes + 0x58) << 29) >> 29;
        if (attackBuffToLower > -2) {
            return 1;
        }
    }
    return 0;
}
