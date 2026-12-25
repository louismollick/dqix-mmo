#include <globaldefs.h>

struct QueueNode_0204693c;
extern "C" void ResetQueueNode_0204693c(QueueNode_0204693c* node);

struct Struct_ov003_02164400 {
	unsigned char type_0_;
	unsigned char unknown_1_[7];
	unsigned char step_8_;
	unsigned char unknown_9_[6];
	signed char joinResult_f_;
	signed char ownProtagonistObjectIndex_10_;
	unsigned char unknown_11_;
	unsigned short waitTime_12_;
};

// USA: ResetLocalWirelessJoinTask_ov017_021aeedc
extern "C" ARM void ResetLocalWirelessJoinTask_ov017_021aeedc(Struct_ov003_02164400* task) {
	signed char unsetValue = 0 - 1;
	ResetQueueNode_0204693c((QueueNode_0204693c*)task);
	task->type_0_ = 0x25;
	task->step_8_ = 0;
	task->joinResult_f_ = unsetValue;
	task->waitTime_12_ = 0;
	task->ownProtagonistObjectIndex_10_ = unsetValue;
}
