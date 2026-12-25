#include <globaldefs.h>

// USA: SetPartyWipedOut_0201075c
extern "C" ARM void SetPartyWipedOut_0201075c(char* gameState, unsigned char isWipedOut) {
    *(unsigned char*)(gameState + 0x5729) = isWipedOut;
}
