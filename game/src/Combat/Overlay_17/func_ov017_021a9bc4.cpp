#include <globaldefs.h>

#if defined(jpn)
#define REGION_FIELD_0 0x30c
#define REGION_FIELD_1 0x29e
#else
#define REGION_FIELD_0 0x26c
#define REGION_FIELD_1 0x4de
#endif

#include "GameState/GameState.h"

struct QueueNode_0204693c;
extern "C" void ResetQueueNode_0204693c(QueueNode_0204693c* node);

struct Struct_ov017_021a9bc4 {
	unsigned char type_0_;
	unsigned char unknown_1_[7];
	unsigned char step_8_;
	unsigned char unknown_9_[REGION_FIELD_0 - 0x9];
	unsigned char isMapListFull_26c_;
};

// USA: ResetTreasureMapRewardTask_ov017_021a9bc4
extern "C" ARM void ResetTreasureMapRewardTask_ov017_021a9bc4(Struct_ov017_021a9bc4* task, unsigned char triggerConditionValue) {
	ResetQueueNode_0204693c((QueueNode_0204693c*)task);
	task->type_0_ = 0x3b;
	task->step_8_ = 0;
	task->isMapListFull_26c_ = 0;
	GameState* gameState = GameState::GetInstance();
	*((unsigned char*)gameState + 0x6000 + REGION_FIELD_1) = triggerConditionValue;
}
