#include <globaldefs.h>



extern "C" unsigned char* func_0205ec34(void);

// USA: SetStorySubStep_020107dc
extern "C" ARM void SetStorySubStep_020107dc(char* gameState, int subStep) {
    unsigned char* storyRecord;
    *(int*)(gameState + 0x5cb8) = subStep;
    storyRecord = func_0205ec34();
    storyRecord += storyRecord[0x332] * 0x1c;
    storyRecord[2] = (unsigned char)subStep;
}
