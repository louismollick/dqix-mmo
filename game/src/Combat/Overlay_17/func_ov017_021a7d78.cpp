#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

struct QueueNode_0204693c;
extern "C" void ResetQueueNode_0204693c(QueueNode_0204693c* node);

struct Struct_ov017_021a7c94 {
	unsigned char unknown_0_;
	unsigned char unknown_1_[7];
	SafeAllocator unknown_8_;
	int unknown_1c_;
	int unknown_20_;
	int unknown_24_;
	int unknown_28_;
	int unknown_2c_;
	short itemId_30_;
	short unknown_32_;
	int partyMemberIndex_34_;
	short waitTime_38_;
	short unknown_3a_;
	int pItemNoun_3c_;
	int pMemberNoun_40_;
	int pVocationNoun_44_;
	int pItemSingularText_48_;
	int pItemPluralText_4c_;
};

// USA: func_ov017_021a7d78
extern "C" ARM void func_ov017_021a7d78(Struct_ov017_021a7c94* arg0) {
	ResetQueueNode_0204693c((QueueNode_0204693c*)arg0);
	arg0->unknown_0_ = 0x41;
	arg0->unknown_8_.ResetAllocatorPointer();
	arg0->unknown_1c_ = 0;
	arg0->unknown_20_ = 0;
	arg0->unknown_24_ = 0;
	arg0->unknown_28_ = -1;
	arg0->unknown_2c_ = 0;
	arg0->itemId_30_ = -1;
	arg0->partyMemberIndex_34_ = -1;
	arg0->waitTime_38_ = 0;
	arg0->unknown_3a_ = 0;
#if !defined(jpn)
	arg0->pItemNoun_3c_ = 0;
	arg0->pMemberNoun_40_ = 0;
	arg0->pVocationNoun_44_ = 0;
	arg0->pItemSingularText_48_ = 0;
	arg0->pItemPluralText_4c_ = 0;
#endif
}
