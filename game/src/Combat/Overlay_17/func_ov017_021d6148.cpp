#include <globaldefs.h>

struct Struct_ov001_0215af34 { unsigned int type_0_; Struct_ov001_0215af34* pVariable_4_; };

// USA: SetScriptRefFloat_ov017_021d6148
extern "C" ARM void SetScriptRefFloat_ov017_021d6148(Struct_ov001_0215af34* value, unsigned int number) {
	if (value->type_0_ == 3) {
		value = value->pVariable_4_;
		value->pVariable_4_ = (Struct_ov001_0215af34*)number;
	}
}
