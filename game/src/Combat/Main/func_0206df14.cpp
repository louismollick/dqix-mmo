#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" void SetStoryChapter_02010774(char* gameState, int chapter);
extern "C" void SetStoryStep_020107a8(char* gameState, int step);
extern "C" void SetStorySubStep_020107dc(char* gameState, int subStep);

// USA: ApplyStoryRecord_0206df14
extern "C" ARM void ApplyStoryRecord_0206df14(unsigned char* flagManager) {
    GameState* gameState = GameState::GetInstance();
    SetStoryChapter_02010774((char*)gameState, (flagManager + flagManager[0x332] * 0x1c)[0]);
    SetStoryStep_020107a8((char*)gameState, (flagManager + flagManager[0x332] * 0x1c)[1]);
    SetStorySubStep_020107dc((char*)gameState, (flagManager + flagManager[0x332] * 0x1c)[2]);
}
