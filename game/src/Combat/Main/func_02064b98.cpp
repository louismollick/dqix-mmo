#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" void SetStoryChapter_02010774(char* gameState, int chapter);
extern "C" void SetStoryStep_020107a8(char* gameState, int step);
extern "C" void SetStorySubStep_020107dc(char* gameState, int subStep);

// USA: RestoreStoryProgressForZone_02064b98
extern "C" ARM void RestoreStoryProgressForZone_02064b98(unsigned char* flagManager, int zoneId) {
    unsigned char* storyRecord;
    if ((zoneId >= 0x1068 && zoneId <= 0x106a) || (zoneId >= 0x2328 && zoneId <= 0x2330)) {
        flagManager[0x332] = 1;
        flagManager += 0x1c;
        storyRecord = flagManager;
    } else if ((zoneId >= 0x6a4 && zoneId <= 0x6aa) || (zoneId >= 0x708 && zoneId <= 0x710) ||
               (zoneId >= 0x1770 && zoneId <= 0x1771) || (zoneId >= 0x1e14 && zoneId <= 0x1e1d)) {
        flagManager[0x332] = 2;
        flagManager += 0x38;
        storyRecord = flagManager;
    } else if ((zoneId >= 0xc8 && zoneId <= 0xdb) || (zoneId >= 0x1e7a && zoneId <= 0x1e81)) {
        flagManager[0x332] = 3;
        flagManager += 0x54;
        storyRecord = flagManager;
    } else if ((zoneId >= 0x834 && zoneId <= 0x83d) || (zoneId >= 0x206d && zoneId <= 0x206f)) {
        flagManager[0x332] = 4;
        flagManager += 0x70;
        storyRecord = flagManager;
    } else {
        flagManager[0x332] = 0;
        storyRecord = flagManager;
    }
    GameState* gameState = GameState::GetInstance();
    SetStoryChapter_02010774((char*)gameState, storyRecord[0]);
    SetStoryStep_020107a8((char*)gameState, storyRecord[1]);
    SetStorySubStep_020107dc((char*)gameState, storyRecord[2]);
}
