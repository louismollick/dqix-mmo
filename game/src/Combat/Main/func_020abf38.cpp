#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"

// USA: func_020abf38
extern "C" ARM int func_020abf38(void* arg0) {
    enum { Enum_020abf38_30192 = 0x75f0 };
    memcpy(arg0, (char*)GameState::GetInstance() + Enum_020abf38_30192, 0x4d0);
    return 1;
}
