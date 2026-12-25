#include <globaldefs.h>
#include "Resource/GameResources.h"

extern "C" void func_ov017_021a6be4(unsigned char* arg0);
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
extern "C" void AppendToQueue_020469b4(struct Queue_0201bdac_2* queue, struct QueueNode_0201bdac* node);

#if defined(jpn)
static const int kList=0x4ec, kNode=0x970, kFirst=0x41fe, kSecond=0x4200;
#else
static const int kList=0x6fc, kNode=0xb90, kFirst=0x44ae, kSecond=0x44b0;
#endif

// USA: QueueStarflightBoardingTask_ov017_021a6b9c
extern "C" ARM void QueueStarflightBoardingTask_ov017_021a6b9c(void* gameResources, int isSkyDestination) {
    unsigned char* resourcesBytes = (unsigned char*)GetGameResources();
    unsigned char* taskQueue = *(unsigned char**)(resourcesBytes + 0x3000 + kList);
    unsigned char* boardingTask = *(unsigned char**)(resourcesBytes + 0x3000 + kNode);
    func_ov017_021a6be4(boardingTask);
    boardingTask[0x10] = isSkyDestination;
    AppendToQueue_020469b4((struct Queue_0201bdac_2*)taskQueue, (struct QueueNode_0201bdac*)boardingTask);
    *(unsigned short*)(resourcesBytes + kFirst) = 0;
    *(unsigned short*)(resourcesBytes + kSecond) = 0;
}
