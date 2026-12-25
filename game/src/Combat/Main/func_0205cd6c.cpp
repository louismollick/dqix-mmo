#include <globaldefs.h>

// USA: IsWindowFrameExpanded_0205cd6c
extern "C" ARM int IsWindowFrameExpanded_0205cd6c(unsigned char* frame) {
    int* frameRect = *(int**)(frame + 0x440);
    if (frameRect != NULL) {
        return frameRect[2] == 2;
    }
    return 0;
}
