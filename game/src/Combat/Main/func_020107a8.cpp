#include <globaldefs.h>



extern "C" unsigned char* func_0205ec34(void);

// USA: SetStoryStep_020107a8
extern "C" ARM void SetStoryStep_020107a8(char* gameState, int step) {
    *(int*)(gameState + 0x5cb4) = step;
    unsigned char* flagManager = func_0205ec34();
    unsigned char* storyRecord = flagManager + flagManager[0x332] * 0x1c;
    storyRecord[1] = step;
}
