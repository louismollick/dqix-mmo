#include <globaldefs.h>
#include "Resource/ResourceMutex.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_02046708 func_02047528
#endif

struct GlobalFlags_02012de8;
extern "C" int func_02046708(struct GlobalFlags_02012de8* arg0, unsigned int arg1);
extern "C" void* func_020d6c00(void);

extern "C" void UpdateLoadingIndicator_020dbae0(void* indicator);

// USA: RunLoadingIndicatorAlarm_020dbc0c
extern "C" ARM void RunLoadingIndicatorAlarm_020dbc0c(void* indicator) {
    bool isMutexOperational = SetResourceMutexOperational(false);
    if (!func_02046708((struct GlobalFlags_02012de8*)func_020d6c00(), 0x100)) {
        UpdateLoadingIndicator_020dbae0(indicator);
    }
    SetResourceMutexOperational(isMutexOperational);
}
