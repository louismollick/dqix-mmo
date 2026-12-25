#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" void* GetZoneAndSavedCamera_02010768(void* gameState);
extern "C" int SetScriptRefInt_ov017_021d6134(void* value, int number);

// USA: func_ov001_02163c28
extern "C" ARM int func_ov001_02163c28(void* arg0) {
#if defined(jpn)
    enum { Enum_ov001_02163c28_1060 = 0x444 };
#else
    enum { Enum_ov001_02163c28_1060 = 0x424 };
#endif
    void* var0 = *(void**)GetZoneAndSavedCamera_02010768(GameState::GetInstance());
    int var1 = 0;
    if (var0 != NULL) {
        var1 = *(void**)((char*)var0 + Enum_ov001_02163c28_1060) != NULL;
    }
    SetScriptRefInt_ov017_021d6134(arg0, var1);
    return 1;
}
