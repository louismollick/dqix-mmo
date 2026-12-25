#include <globaldefs.h>
#include "GameState/GameState.h"
#include "std_library_functions.h"

extern "C" void SetFieldItemSpotSetIndex_020120d4(unsigned char*, unsigned char);

enum { Enum_020a9af8_23772 = 0x5cdc };

// USA: func_020a9af8
extern "C" ARM int func_020a9af8(unsigned char* arg0) {
    GameState* var0 = GameState::GetInstance();
    SetFieldItemSpotSetIndex_020120d4((unsigned char*)var0, arg0[0]);
    memcpy((char*)var0 + Enum_020a9af8_23772, arg0 + 4, 0x190);
    return 1;
}
