#include <globaldefs.h>

// USA: IsPartyWipedOut_02010750
extern "C" ARM unsigned char IsPartyWipedOut_02010750(char* gameState) {
    return *(unsigned char*)(gameState + 0x5729);
}
