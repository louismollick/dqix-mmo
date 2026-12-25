#include <globaldefs.h>

struct Struct_ov017_021d4ab8 { int type_0_; int value_4_; };
struct Struct_ov017_021d4ab8_2 { unsigned char unknown_0_[0x14]; Struct_ov017_021d4ab8* pValueStackTop_14_; };

// USA: PushScriptRef_ov017_021d4ab8
extern "C" ARM void PushScriptRef_ov017_021d4ab8(Struct_ov017_021d4ab8_2* scriptVM, int variable) {
	scriptVM->pValueStackTop_14_->type_0_ = 3;
	Struct_ov017_021d4ab8* slot = scriptVM->pValueStackTop_14_;
	scriptVM->pValueStackTop_14_ = slot + 1;
	slot->value_4_ = variable;
}
