#include <globaldefs.h>

struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
struct QueueNode_0204693c { signed char type_0_, isFinished_1_, isQueued_2_, isRunning_3_; };
struct Struct_ov017_021c12fc;

extern "C" void func_ov017_021c1350(struct Struct_ov017_021c12fc* arg0, unsigned char arg1, unsigned char arg2);
extern "C" void AppendToQueue_020469b4(Queue_0201bdac_2* queue, QueueNode_0201bdac* node);
extern "C" void func_ov017_021c12b0(unsigned char arg0);

#if defined(jpn)
#define NODE_OFFSET 0x3930
#define LIST_OFFSET 0x34ec
#else
#define NODE_OFFSET 0x3b50
#define LIST_OFFSET 0x36fc
#endif

// USA: QueueAbbeyTask_ov017_021c12fc
extern "C" ARM void QueueAbbeyTask_ov017_021c12fc(char* gameResources, unsigned char isOpenedByPartyMember, unsigned char isPacketSkipped) {
    struct Struct_ov017_021c12fc* task = *(struct Struct_ov017_021c12fc**)(gameResources + NODE_OFFSET);
    if (*((unsigned char*)task + 2) != 0) {
        return;
    }
    func_ov017_021c1350(task, isOpenedByPartyMember, isPacketSkipped);
    AppendToQueue_020469b4(*(Queue_0201bdac_2**)(gameResources + LIST_OFFSET), *(QueueNode_0201bdac**)(gameResources + NODE_OFFSET));
    if (isOpenedByPartyMember == 0) return;
    if (isPacketSkipped != 0) return;
    func_ov017_021c12b0(1);
}
