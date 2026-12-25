#include <globaldefs.h>

struct QueueNode_0204693c;
extern "C" void ResetQueueNode_0204693c(struct QueueNode_0204693c* node);

// USA: ResetFieldObjectReloadTask_ov017_021c16a8
extern "C" ARM void ResetFieldObjectReloadTask_ov017_021c16a8(unsigned char* task) {
	ResetQueueNode_0204693c((struct QueueNode_0204693c*)task);
	task[0] = 0x30;
	task[8] = 0;
	task[9] = 0;
}
