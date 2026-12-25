#include <globaldefs.h>

// USA: LowerTensionStage_02087704
extern "C" ARM void LowerTensionStage_02087704(void* stats) {
    unsigned char* statsBytes = (unsigned char*)stats;
    statsBytes[0x24] = statsBytes[0x24] - 1;
    if (statsBytes[0x24] == 3) {
        *(int*)(statsBytes + 0x14) &= ~0x1000000;
        statsBytes[0x24] = 0;
        *(int*)(statsBytes + 0x14) |= 0x800000;
        statsBytes[0x24] = 3;
    }
    if (statsBytes[0x24] != 0) {
        return;
    }
    statsBytes[0x24] = 0;
    *(int*)(statsBytes + 0x14) &= ~0x800000;
    statsBytes[0x24] = 0;
}
