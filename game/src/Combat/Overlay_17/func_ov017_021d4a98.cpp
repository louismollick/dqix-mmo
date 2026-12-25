#include <globaldefs.h>

struct Struct_ov017_021d4a98 { int type_0_; int value_4_; };
struct Struct_ov017_021d4a98_2 { unsigned char unknown_0_[0x14]; Struct_ov017_021d4a98* pValueStackTop_14_; };

// USA: PushScriptString_ov017_021d4a98
extern "C" ARM void PushScriptString_ov017_021d4a98(Struct_ov017_021d4a98_2* scriptVM, int string) {
	scriptVM->pValueStackTop_14_->type_0_ = 2;
	Struct_ov017_021d4a98* slot = scriptVM->pValueStackTop_14_;
	scriptVM->pValueStackTop_14_ = slot + 1;
	slot->value_4_ = string;
}
