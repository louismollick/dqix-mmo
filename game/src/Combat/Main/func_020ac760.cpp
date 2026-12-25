#include <globaldefs.h>
#include "NitroSDK/Memory.h"
#include "GameState/GameState.h"

// USA: GetTreasureMaps_020ac760
extern "C" ARM int GetTreasureMaps_020ac760(void* treasureMaps) {
    VectorizedInvertedMemcpy((char*)GameState::GetInstance() + 0x64f4, treasureMaps, 0xad6);
    return 1;
}
