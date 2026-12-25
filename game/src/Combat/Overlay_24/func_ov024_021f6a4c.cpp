#include <globaldefs.h>

struct Struct_ov024_021f6a4c { unsigned int amount_0_; unsigned char statusEffect_4_, isEnemyTarget_5_, targetIndex_6_, chance_7_, kind_8_, unknown_9_; };

// USA: CopyActionEffect_ov024_021f6a4c
extern "C" ARM void CopyActionEffect_ov024_021f6a4c(struct Struct_ov024_021f6a4c* destination, struct Struct_ov024_021f6a4c* source) {
	destination->amount_0_ = source->amount_0_;
	destination->statusEffect_4_ = source->statusEffect_4_;
	destination->isEnemyTarget_5_ = source->isEnemyTarget_5_;
	destination->targetIndex_6_ = source->targetIndex_6_;
	destination->chance_7_ = source->chance_7_;
	destination->kind_8_ = source->kind_8_;
	destination->unknown_9_ = source->unknown_9_;
}
