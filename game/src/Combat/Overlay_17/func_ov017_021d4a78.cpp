#include <globaldefs.h>

struct Struct_ov017_021d4a78 { int type_0_; int value_4_; };
struct Struct_ov017_021d4a78_2 { unsigned char unknown_0_[0x14]; Struct_ov017_021d4a78* pValueStackTop_14_; };

// USA: PushScriptInt_ov017_021d4a78
extern "C" ARM void PushScriptInt_ov017_021d4a78(Struct_ov017_021d4a78_2* scriptVM, int number) {
	scriptVM->pValueStackTop_14_->type_0_ = 0;
	Struct_ov017_021d4a78* slot = scriptVM->pValueStackTop_14_;
	scriptVM->pValueStackTop_14_ = slot + 1;
	slot->value_4_ = number;
}
