#include <globaldefs.h>
#include "std_library_functions.h"

// USA: SetPartyOrder_020114c0
extern "C" ARM void SetPartyOrder_020114c0(char* gameState, int count, void* partyOrder) {
    memcpy(gameState + 0x571d, partyOrder, count);
    *(unsigned char*)(gameState + 0x5721) = (unsigned char)count;
}
