#include <globaldefs.h>
#include "std_library_functions.h"
#include "Resource/GameResources.h"

struct QueueNode_0204693c;
extern "C" void ResetQueueNode_0204693c(QueueNode_0204693c* node);

struct Struct_02061c04_8 { unsigned char type_0_; unsigned char unknown_1_[7]; unsigned char memberIndices_8_[8]; unsigned char memberCount_10_; unsigned char shownCount_11_; unsigned short step_12_; };

// USA: ResetPartyHPToOneTask_ov017_021aa16c
extern "C" ARM void ResetPartyHPToOneTask_ov017_021aa16c(Struct_02061c04_8* task) {
	GetGameResources();
	ResetQueueNode_0204693c((QueueNode_0204693c*)task);
	task->type_0_ = 0x3c;
	memset(task->memberIndices_8_, task->type_0_ - 0x3d, 8);
	task->memberCount_10_ = 0;
	task->shownCount_11_ = 0;
	task->step_12_ = 0;
}
