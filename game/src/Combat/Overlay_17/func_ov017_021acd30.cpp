#include <globaldefs.h>

#if defined(jpn)
#define RG(u, j) (j)
#else
#define RG(u, j) (u)
#endif

extern "C" void ResetTeleportTask_ov017_021acd7c(void* task);
struct Queue_02046a3c_2;
struct QueueNode_02046a3c;
extern "C" void InsertAfterQueueHead_02046a3c(Queue_02046a3c_2*, QueueNode_02046a3c*);

// USA: QueueTeleportTask_ov017_021acd30
extern "C" ARM void QueueTeleportTask_ov017_021acd30(char* gameResources, unsigned char arg1, unsigned char arg2, unsigned char isCeilingHit) {
	ResetTeleportTask_ov017_021acd7c(*(void**)(gameResources + 0x3000 + RG(0xb20, 0x900)));
	((unsigned char*)(*(void**)(gameResources + 0x3000 + RG(0xb20, 0x900))))[RG(0x27c, 0x20c)] = arg1;
	((unsigned char*)(*(void**)(gameResources + 0x3000 + RG(0xb20, 0x900))))[RG(0x27d, 0x20d)] = arg2;
	((unsigned char*)(*(void**)(gameResources + 0x3000 + RG(0xb20, 0x900))))[RG(0x27e, 0x20e)] = isCeilingHit;
	void* queue = *(void**)(gameResources + 0x3000 + RG(0x6fc, 0x4ec));
	InsertAfterQueueHead_02046a3c((Queue_02046a3c_2*)queue, (QueueNode_02046a3c*)(*(void**)(gameResources + 0x3000 + RG(0xb20, 0x900))));
}
