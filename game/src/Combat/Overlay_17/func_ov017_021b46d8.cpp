#include <globaldefs.h>

struct QueueNode_0204693c;
extern "C" void ResetQueueNode_0204693c(QueueNode_0204693c* node);

struct Struct_ov017_0219dc90_3 {
	unsigned char type_0_;
	unsigned char unknown_1_[7];
	int pActiveZone_8_;
	int loadTaskId_c_;
	unsigned char step_10_;
	unsigned char mapType_11_;
	unsigned short bossMonsterId_12_;
	int pPaddingSizes_14_;
};

// USA: ResetZoneMonsterLoadTask_ov017_021b46d8
extern "C" ARM void ResetZoneMonsterLoadTask_ov017_021b46d8(struct Struct_ov017_0219dc90_3* task) {
	ResetQueueNode_0204693c((QueueNode_0204693c*)task);
	task->type_0_ = 0x14;
	task->pActiveZone_8_ = 0;
	task->step_10_ = 0;
	task->loadTaskId_c_ = -1;
	task->bossMonsterId_12_ = 0;
#if !defined(jpn)
	task->pPaddingSizes_14_ = 0;
#endif
	task->mapType_11_ = 0;
}
