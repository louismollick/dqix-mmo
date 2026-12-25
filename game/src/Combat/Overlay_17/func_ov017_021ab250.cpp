#include <globaldefs.h>

struct QueueNode_0204693c;
extern "C" void ResetQueueNode_0204693c(QueueNode_0204693c* node);

struct Struct_ov017_021ab250 {
	unsigned char type_0_;
	unsigned char unknown_1_[7];
	int step_8_;
	int updateCount_c_;
	unsigned char unknown_10_[4];
	int targetPositionX_14_;
	int targetPositionY_18_;
	int targetPositionZ_1c_;
};

// USA: ResetDoorZoneChangeTask_ov017_021ab250
extern "C" ARM void ResetDoorZoneChangeTask_ov017_021ab250(Struct_ov017_021ab250* task) {
	ResetQueueNode_0204693c((QueueNode_0204693c*)task);
	task->type_0_ = 6;
	task->step_8_ = 0;
	task->updateCount_c_ = 0;
	task->targetPositionX_14_ = 0;
	task->targetPositionY_18_ = 0;
	task->targetPositionZ_1c_ = 0;
}
