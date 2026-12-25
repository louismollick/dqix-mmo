#include <globaldefs.h>

struct QueueNode_0204693c;
extern "C" void ResetQueueNode_0204693c(struct QueueNode_0204693c* node);

struct Struct_ov003_0217ef24 {
	unsigned char type_0_;              // 0x0
	char unknown_1_[0xc - 1];
	int pReception_c_;                     // 0xc
	int state_10_;                    // 0x10
	char unknown_14_[0x28 - 0x14];
	unsigned char unknown_28_;          // 0x28
	char unknown_29_[0x3a - 0x29];
	unsigned char isMainSaved_3a_;          // 0x3a
	unsigned char isSubSaved_3b_;          // 0x3b
};

// USA: ResetInnReceptionTask_ov003_0217ef24
extern "C" ARM void ResetInnReceptionTask_ov003_0217ef24(struct Struct_ov003_0217ef24* task) {
	ResetQueueNode_0204693c((struct QueueNode_0204693c*)task);
	task->type_0_ = 0x2a;
	task->pReception_c_ = 0;
	task->state_10_ = 0;
	task->isMainSaved_3a_ = 0;
	task->isSubSaved_3b_ = 0;
	task->unknown_28_ = 0xff;
}
