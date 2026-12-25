#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

struct QueueNode_0204693c;
extern "C" void ResetQueueNode_0204693c(QueueNode_0204693c* node);

extern int data_ov017_021d83ec;

struct Struct_ov017_021b146c {
	unsigned char type_0_;
	unsigned char unknown_1_[7];
	SafeAllocator allocator_8_;
	int pBankSwitch_1c_;
	unsigned char unknown_20_[0x10];
	unsigned char isMainSaved_30_;
	unsigned char isSubSaved_31_;
	unsigned char unknown_32_[0x16];
	unsigned char state_48_;
	unsigned char isOpenedFromRecordsMenu_49_;
	unsigned char hasHostDisconnected_4a_;
};

// USA: ResetKrakPotTask_ov017_021b14a0
extern "C" ARM void ResetKrakPotTask_ov017_021b14a0(Struct_ov017_021b146c* node) {
	ResetQueueNode_0204693c((QueueNode_0204693c*)node);
	node->type_0_ = 0x2b;
	node->allocator_8_.ResetAllocatorPointer();
	node->pBankSwitch_1c_ = 0;
	data_ov017_021d83ec = 0;
	node->isMainSaved_30_ = 0;
	node->isSubSaved_31_ = 0;
	node->state_48_ = 0;
	node->isOpenedFromRecordsMenu_49_ = 1;
	node->hasHostDisconnected_4a_ = 0;
}
