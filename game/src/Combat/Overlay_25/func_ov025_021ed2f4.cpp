#include <globaldefs.h>

// USA: IsBattleMessageQueueIdle_ov025_021ed2f4
extern "C" ARM int IsBattleMessageQueueIdle_ov025_021ed2f4(void* messageQueue) {
    return (*(unsigned char*)((char*)messageQueue + 0x150) == 0) &&
           (*(unsigned short*)((char*)messageQueue + 0x100 + 0x5e) == 0);
}
