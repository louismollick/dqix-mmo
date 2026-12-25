#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" int TestRealmOfTheMightyFlags_02011b50(void* gameState, int flagMask);
extern "C" void SetScriptRefInt_ov017_021d6134(void* value, int number);

// USA: func_ov001_021626a4
extern "C" ARM int func_ov001_021626a4(void* arg0) {
    GameState* var0 = GameState::GetInstance();
    if (TestRealmOfTheMightyFlags_02011b50(var0, 1)) {
        int var1 = TestRealmOfTheMightyFlags_02011b50(var0, 1);
        SetScriptRefInt_ov017_021d6134(arg0, var1);
    }
    return 1;
}
