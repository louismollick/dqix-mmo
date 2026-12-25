#include <globaldefs.h>
#include "std_library_functions.h"

// USA: GetOwnPartyOrder_02011494
extern "C" ARM unsigned char GetOwnPartyOrder_02011494(char* gameState, void* outOwnPartyOrder) {
    unsigned char count = *(unsigned char*)(gameState + 0x571c);
    memcpy(outOwnPartyOrder, gameState + 0x5718, count);
    return *(unsigned char*)(gameState + 0x571c);
}
