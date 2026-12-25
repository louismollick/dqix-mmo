#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" int TestRealmOfTheMightyFlags_02011b50(void* gameState, int flagMask);
extern "C" void QueueRealmOfTheMightyMenuTask_ov017_0219c520(void);

// USA: func_ov001_021624a8
extern "C" ARM int func_ov001_021624a8(void) {
    if (TestRealmOfTheMightyFlags_02011b50(GameState::GetInstance(), 1)) {
        QueueRealmOfTheMightyMenuTask_ov017_0219c520();
    }
    return 1;
}
