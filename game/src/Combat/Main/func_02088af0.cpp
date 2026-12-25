#include <globaldefs.h>

// USA: ClearMistMe_02088af0
extern "C" ARM void ClearMistMe_02088af0(unsigned char* stats) {
    *(int*)(stats + 0x14) &= ~0x200000;
}
