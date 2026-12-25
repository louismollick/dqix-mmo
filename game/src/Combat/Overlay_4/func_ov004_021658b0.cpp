#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_02011930;
extern "C" unsigned char GetTreasureMapRequest_02011930(void* gameState, struct Struct_02011930* mapRequest, void* discoveredBy, void* clearedBy);
extern "C" void QueueMenuScriptEntry_ov011_021848a0(void* menu, int entryId);
extern "C" unsigned char func_020119cc(void* arg0);

// USA: func_ov004_021658b0
extern "C" ARM int func_ov004_021658b0(void* arg0) {
#if defined(jpn)
    enum { Enum_ov004_021658b0_1134 = 0x1ee };
#else
    enum { Enum_ov004_021658b0_1134 = 0x46e };
#endif
    void* var0 = GameState::GetInstance();
    unsigned char var1 = GetTreasureMapRequest_02011930(var0, NULL, NULL, NULL);
    if (var1 != 0) {
        QueueMenuScriptEntry_ov011_021848a0(arg0, 0x64);
        char* var2 = (char*)GameState::GetInstance();
        var2[0x6000 + Enum_ov004_021658b0_1134] = 1;
        func_020119cc(var0);
    } else {
        QueueMenuScriptEntry_ov011_021848a0(arg0, 0x65);
    }
    return 0;
}
