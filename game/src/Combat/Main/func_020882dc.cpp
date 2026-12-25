#include <globaldefs.h>

// USA: ClearParalysis_020882dc
extern "C" ARM void ClearParalysis_020882dc(void* stats) {
    unsigned char* statsBytes = (unsigned char*)stats;
    *(int*)(statsBytes + 0x14) &= ~0x8;
    statsBytes[0x5c] = 0;
    statsBytes[0x7f] = 0;
}
