#include <globaldefs.h>
#include "NitroSDK/Memory.h"
#include "GameState/GameState.h"

// USA: ReadTreasureMapCount_020ac78c
extern "C" ARM int ReadTreasureMapCount_020ac78c(void* count) {
    VectorizedInvertedMemcpy((char*)GameState::GetInstance() + 0x64f4, count, 1);
    return 1;
}
