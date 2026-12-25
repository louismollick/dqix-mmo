#include <globaldefs.h>

enum { Enum_ov004_02165868_1134 = 0x46e };

#include "GameState/GameState.h"

extern "C" void QueueMenuScriptEntry_ov011_021848a0(void* menu, int entryId);

// USA: func_ov004_02165868
extern "C" ARM int func_ov004_02165868(void* arg0) {
    QueueMenuScriptEntry_ov011_021848a0(arg0, 0x6c);
    GameState* var0 = GameState::GetInstance();
    *((unsigned char*)var0 + 0x6000 + Enum_ov004_02165868_1134) = 0;
    return 0;
}
