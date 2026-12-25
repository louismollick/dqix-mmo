#include <globaldefs.h>

void FreeVRAMStagingMemory(void const*);

// USA: FreeCanvasStaging_020e2478
extern "C" ARM void FreeCanvasStaging_020e2478(int* canvasWindow) {
    int staging = canvasWindow[0];
    if (staging == 0) return;
    FreeVRAMStagingMemory((void const*)staging);
}
