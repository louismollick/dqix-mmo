#include <globaldefs.h>
#include "std_library_functions.h"

// USA: GetPartyOrder_020114ec
extern "C" ARM unsigned char GetPartyOrder_020114ec(char* gameState, void* outPartyOrder) {
    unsigned char count = *(unsigned char*)(gameState + 0x5721);
    memcpy(outPartyOrder, gameState + 0x571d, count);
    return *(unsigned char*)(gameState + 0x5721);
}
