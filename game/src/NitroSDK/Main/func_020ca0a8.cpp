#include <globaldefs.h>
#include "NitroSDK/DMA.h"
#include "host.h"

/** Sends a list of commands to the 3D chip. The original did so in pieces while the game went on. */
// USA: func_020ca0a8
extern "C" ARM void func_020ca0a8(int, const void* list, unsigned int length, DMACompletionCallback onCompletion, int userdata) {
    if (length != 0) DrawFromMemory(list, length);
    if (onCompletion != NULL) onCompletion(userdata);
}
