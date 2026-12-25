#include <globaldefs.h>
#include "Resource/GameResources.h"

extern "C" void func_ov017_021c17cc(void* arg0);
struct QueueNode_02046a3c;
struct Queue_02046a3c_2;
extern "C" void InsertAfterQueueHead_02046a3c(struct Queue_02046a3c_2* queue, struct QueueNode_02046a3c* node);

// USA: QueueProfileSettingsTask_ov017_021c1798
extern "C" ARM void QueueProfileSettingsTask_ov017_021c1798(GameResources* gameResources, unsigned char isOpenedFromField) {
#if defined(jpn)
    enum { Enum_ov017_021c1798_2900 = 0x934, Enum_ov017_021c1798_1788 = 0x4ec };
#else
    enum { Enum_ov017_021c1798_2900 = 0xb54, Enum_ov017_021c1798_1788 = 0x6fc };
#endif
    func_ov017_021c17cc(*(void**)((char*)gameResources + 0x3000 + Enum_ov017_021c1798_2900));
    (*(unsigned char**)((char*)gameResources + 0x3000 + Enum_ov017_021c1798_2900))[0x1d] = isOpenedFromField;
    InsertAfterQueueHead_02046a3c(*(struct Queue_02046a3c_2**)((char*)gameResources + 0x3000 + Enum_ov017_021c1798_1788),
                         *(struct QueueNode_02046a3c**)((char*)gameResources + 0x3000 + Enum_ov017_021c1798_2900));
}
