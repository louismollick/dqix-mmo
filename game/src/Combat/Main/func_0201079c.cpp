#include <globaldefs.h>

// USA: GetStoryChapter_0201079c
extern "C" ARM int GetStoryChapter_0201079c(char* gameState) {
    return *(int*)(gameState + 0x5cb0);
}
