#include <globaldefs.h>
#if defined(jpn)
#define REGION_FIELD_0 0x4ec
#define REGION_FIELD_1 0x524
#else
#define REGION_FIELD_0 0x6fc
#define REGION_FIELD_1 0x734
#endif

#include "Resource/GameResources.h"

struct Queue_02038598_5;
extern "C" void RemoveFromQueue_02046a8c(struct Queue_02038598_5* queue, int node);

// USA: RemoveIdleEventTask_ov017_02197528
extern "C" ARM void RemoveIdleEventTask_ov017_02197528(void) {
    char *resourcesBase = (char*)GetGameResources() + 0x3000;
    struct Queue_02038598_5* queue = *(struct Queue_02038598_5**)(resourcesBase + REGION_FIELD_0);
    unsigned char* eventTask = *(unsigned char**)(resourcesBase + REGION_FIELD_1);
    if (eventTask[2] == 0) return;
    if (eventTask[3] != 0) return;
    RemoveFromQueue_02046a8c(queue, (int)eventTask);
}
