#include <globaldefs.h>
#include "std_library_functions.h"

struct Struct_ov000_0215fef0 {
	unsigned char unknown_0_[0xc];
	short rageTargetIndex_c_;
	unsigned char combatantIndices_e_[6];
	unsigned char unknown_14_[0x20 - 0x14];
};

// USA: InitActionTarget_ov000_0215fef0
extern "C" ARM void InitActionTarget_ov000_0215fef0(struct Struct_ov000_0215fef0* target) {
	memset(target, 0, 0x20);
	memset(target->combatantIndices_e_, -1, 6);
	target->rageTargetIndex_c_ = -1;
}
