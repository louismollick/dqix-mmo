#include <globaldefs.h>

struct Struct_ov017_021d4a38_2 { int type_0_; int value_4_; };
extern "C" void CopyScriptValue_ov017_021d4a64(Struct_ov017_021d4a38_2* destination, Struct_ov017_021d4a38_2* source);

struct Struct_ov017_021d4a38 { unsigned char unknown_0_[0x14]; Struct_ov017_021d4a38_2* pValueStackTop_14_; };

// USA: PushScriptValue_ov017_021d4a38
extern "C" ARM void PushScriptValue_ov017_021d4a38(Struct_ov017_021d4a38* scriptVM, Struct_ov017_021d4a38_2 value) {
	Struct_ov017_021d4a38_2* slot = scriptVM->pValueStackTop_14_;
	scriptVM->pValueStackTop_14_ = slot + 1;
	CopyScriptValue_ov017_021d4a64(slot, &value);
}
