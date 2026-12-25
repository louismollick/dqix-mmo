#include <globaldefs.h>

struct QueueNode_0204693c;
extern "C" void ResetQueueNode_0204693c(struct QueueNode_0204693c* node);

// USA: ResetGrottoDiscoveryTask_ov017_021be0a0
extern "C" ARM void ResetGrottoDiscoveryTask_ov017_021be0a0(unsigned char* task) {
	ResetQueueNode_0204693c((struct QueueNode_0204693c*)task);
	task[0] = 0x33;
	*(int*)(task + 8) = 0;
	*(int*)(task + 0xc) = 0;
}
