#include <globaldefs.h>



extern "C" unsigned char* func_0205ec34(void);

// USA: SetStoryChapter_02010774
extern "C" ARM void SetStoryChapter_02010774(char* gameState, int chapter) {
    *(int*)(gameState + 0x5cb0) = chapter;
    unsigned char* flagManager = func_0205ec34();
    flagManager[flagManager[0x332] * 0x1c] = chapter;
}
