#include <globaldefs.h>
#include "std_library_functions.h"

// USA: SetOwnPartyOrder_02011468
// Copies 'size' bytes from 'src' into the buffer at +0x5718 and stores the size byte at +0x571c.
extern "C" ARM void SetOwnPartyOrder_02011468(void* gameState, int count, void* ownPartyOrder) {
    memcpy((char*)gameState + 0x5718, ownPartyOrder, count);
    *((char*)gameState + 0x571c) = (char)count;
}
