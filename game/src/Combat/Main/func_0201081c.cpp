#include <globaldefs.h>

// USA: GetStoryProgress_0201081c
extern "C" ARM int GetStoryProgress_0201081c(char* gameState) {
    return *(int*)(gameState + 0x5cbc);
}
