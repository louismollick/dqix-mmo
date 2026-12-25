#include <globaldefs.h>

extern "C" void ClearSleep_02088390(void* stats);
extern "C" void ClearConfusion_020883fc(void* stats);

// USA: SetParalysis_0208826c
extern "C" ARM void SetParalysis_0208826c(unsigned char* stats) {
    *(int*)(stats + 0x14) &= ~0x800000;
    stats[0x24] = 0;
    ClearSleep_02088390(stats);
    *(int*)(stats + 0x14) &= ~0x80000;
    *(unsigned short*)(stats + 0x22) &= ~0x3c;
    ClearConfusion_020883fc(stats);
    stats[0x21] = 0;
    *(int*)(stats + 0x18) &= ~0x20;
    stats[0x5c] = 3;
    stats[0x7f] = 0;
    *(int*)(stats + 0x14) |= 0x8;
}
