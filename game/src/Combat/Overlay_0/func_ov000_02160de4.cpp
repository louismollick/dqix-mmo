#include <globaldefs.h>

#if defined(jpn)
#define REGION_OFFSET_0 0x7900
#define REGION_OFFSET_1 0x20
#define REGION_OFFSET_2 0xe24
#define REGION_OFFSET_3 0xe28
#else
#define REGION_OFFSET_0 0x7700
#define REGION_OFFSET_1 0x30
#define REGION_OFFSET_2 0xea8
#define REGION_OFFSET_3 0xeac
#endif

#include "Filesystem/BackgroundLoader.h"

extern int data_ov000_02184220;

// USA: UpdateTurnProcessingLoad_ov000_02160de4
extern "C" ARM void UpdateTurnProcessingLoad_ov000_02160de4(void* battleScene) {
    int backgroundLoader = (int)BackgroundLoader::GetInstance();
    if (((BackgroundLoader*)(backgroundLoader))->GetTaskStatus((int)(*(short*)((char*)battleScene + REGION_OFFSET_0 + REGION_OFFSET_1))) >= 0) {
        return;
    }
    ((BackgroundLoader*)(backgroundLoader))->RemoveTask((int)(*(short*)((char*)battleScene + REGION_OFFSET_0 + REGION_OFFSET_1)));
    *(short*)((char*)battleScene + REGION_OFFSET_0 + REGION_OFFSET_1) = -1;
    *(int*)((char*)battleScene + REGION_OFFSET_2) = 0x11;
    *(int*)((char*)battleScene + REGION_OFFSET_3) = 0;
    data_ov000_02184220 = 1;
}
