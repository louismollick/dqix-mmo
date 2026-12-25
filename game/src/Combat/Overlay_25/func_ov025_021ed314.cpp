#include <globaldefs.h>

// USA: SetBattleMessageQueueAction_ov025_021ed314
extern "C" ARM void SetBattleMessageQueueAction_ov025_021ed314(char* messageQueue, int action) {
    *(int*)(messageQueue + 0x164) = action;
}
