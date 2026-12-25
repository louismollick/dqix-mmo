#include <globaldefs.h>

// USA: SetBattleMessageQueueStrings_ov025_021ed31c
extern "C" ARM void SetBattleMessageQueueStrings_ov025_021ed31c(char* messageQueue, int messageStrings) {
    *(int*)(messageQueue + 0x168) = messageStrings;
}
