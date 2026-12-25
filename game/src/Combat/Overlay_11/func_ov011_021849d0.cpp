#include <globaldefs.h>

// USA: SetMenuArchiveLoadTaskId_ov011_021849d0
extern "C" ARM void SetMenuArchiveLoadTaskId_ov011_021849d0(void* menu, int taskId) {
    *(int*)((char*)menu + 0x18c) = taskId;
}
