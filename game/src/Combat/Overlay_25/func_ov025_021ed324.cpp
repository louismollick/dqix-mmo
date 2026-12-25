#include <globaldefs.h>
#include "std_library_functions.h"

// USA: SetBattleMessageQueueItemName_ov025_021ed324
extern "C" ARM void SetBattleMessageQueueItemName_ov025_021ed324(void* messageQueue, const char* itemName) {
    if (itemName == 0) {
        *((char*)messageQueue + 0x16c) = 0;
        return;
    }
    strcpy((char*)messageQueue + 0x16c, itemName);
}
