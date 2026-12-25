#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" int TestRealmOfTheMightyFlags_02011b50(void* gameState, int flagMask);
extern "C" void* func_0202ae18(void);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" int GetLocalWirelessState_0202ba00(int* wireless);
extern "C" int SetScriptRefInt_ov017_021d6134(void* value, int number);

// USA: func_ov011_02187f7c
extern "C" ARM int func_ov011_02187f7c(void* arg0) {
    int var0 = 0;
    GameState* var1 = GameState::GetInstance();
    if (TestRealmOfTheMightyFlags_02011b50(var1, 1)) {
        if (TestRealmOfTheMightyFlags_02011b50(var1, 2)) var0 = 1;
        if (TestRealmOfTheMightyFlags_02011b50(var1, 4)) var0 = 2;
        if (TestRealmOfTheMightyFlags_02011b50(var1, 8)) var0 = 3;
        int* var2 = (int*)func_0202ae18();
        if (IsLocalWirelessOn_0202b7d8(var2)) {
            if (GetLocalWirelessState_0202ba00(var2) == 6) var0 = 4;
        }
    }
    SetScriptRefInt_ov017_021d6134(arg0, var0);
    return 1;
}
