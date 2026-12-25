#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" int TestRealmOfTheMightyFlags_02011b50(void* gameState, int flagMask);

// USA: func_ov004_021688bc
extern "C" ARM int func_ov004_021688bc(void) {
    TestRealmOfTheMightyFlags_02011b50(GameState::GetInstance(), 2);
    return 0;
}
