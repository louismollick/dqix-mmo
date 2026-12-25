#include <globaldefs.h>

#if defined(jpn)
#define REGION_FIELD_0 0x51c
#define REGION_FIELD_1 0x4ec
#else
#define REGION_FIELD_0 0x72c
#define REGION_FIELD_1 0x6fc
#endif


extern "C" int GetMessageWindow_020421a0();

struct QueueNode_0201bdac { unsigned char unknown_0_[2]; unsigned char isQueued_2_; unsigned char unknown_3_; void* pNext_4_; };
struct Queue_0201bdac_2 { void* pHead_0_; void* pTail_4_; };
extern "C" void AppendToQueue_020469b4(Queue_0201bdac_2* queue, QueueNode_0201bdac* node);

struct Struct_ov017_0219bfb4;
extern "C" void func_ov017_021ba90c(Struct_ov017_0219bfb4* arg0);

// USA: QueueChurchTask_ov017_021ba8e0
extern "C" ARM void QueueChurchTask_ov017_021ba8e0(unsigned char* gameResources) {
    GetMessageWindow_020421a0();
    func_ov017_021ba90c(*(Struct_ov017_0219bfb4**)(gameResources + 0x3000 + REGION_FIELD_0));
    Queue_0201bdac_2* queue = *(Queue_0201bdac_2**)(gameResources + 0x3000 + REGION_FIELD_1);
    QueueNode_0201bdac* churchTask = *(QueueNode_0201bdac**)(gameResources + 0x3000 + REGION_FIELD_0);
    AppendToQueue_020469b4(queue, churchTask);
}
