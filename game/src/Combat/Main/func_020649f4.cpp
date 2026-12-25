#include <globaldefs.h>

extern "C" int RunTrigger_020649b0(void*, int, void*);

// USA: RunZoneEnterTrigger_020649f4
extern "C" ARM int RunZoneEnterTrigger_020649f4(void* flagManager, void* triggerResult) {
    return RunTrigger_020649b0(flagManager, 3, triggerResult);
}
