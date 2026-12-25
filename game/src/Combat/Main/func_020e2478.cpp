#include <globaldefs.h>

int FreeVRAMStagingMemory(void const*);

// USA: FreeCanvasStaging_020e2478
extern "C" ARM int FreeCanvasStaging_020e2478(int* canvasWindow) {
    int staging = canvasWindow[0];
    if (staging == 0) return staging;
    return FreeVRAMStagingMemory((void const*)staging);
}
