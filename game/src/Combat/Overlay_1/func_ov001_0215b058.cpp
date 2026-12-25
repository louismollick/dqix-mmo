#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: func_ov001_0215b058
extern "C" ARM int func_ov001_0215b058(void) {
    enum { Enum_ov001_0215b058_3244 = 0xcac };
    ((char*)GameState::GetInstance() + 0x5000)[Enum_ov001_0215b058_3244] = 0;
    return 1;
}
