#include <globaldefs.h>

// USA: ClearSpellcastingBlock_020888c4
extern "C" ARM void ClearSpellcastingBlock_020888c4(unsigned char* stats) {
    *(int*)(stats + 0x14) &= ~0x100;
    stats[0x60] = 0;
    stats[0x83] = 0;
}
