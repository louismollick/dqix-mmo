#include <globaldefs.h>

struct Struct_ov017_021b8c70 { unsigned char type_0_; unsigned char unknown_1_[7]; int loadTaskId_8_; };

// USA: ResetZoneTriggerLoadTask_ov017_021b8c70
extern "C" ARM void ResetZoneTriggerLoadTask_ov017_021b8c70(Struct_ov017_021b8c70* task) {
	task->type_0_ = 0xe;
	task->loadTaskId_8_ = 0xe - 0xf;
}
