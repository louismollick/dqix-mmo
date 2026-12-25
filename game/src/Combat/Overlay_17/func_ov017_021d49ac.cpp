#include <globaldefs.h>

// USA: IsScriptValueTrue_ov017_021d49ac
struct Struct_ov017_021d49ac { int type_0_; int value_4_; int unknown_8_; int unknown_c_; };

extern "C" ARM int IsScriptValueTrue_ov017_021d49ac(struct Struct_ov017_021d49ac value) {
	return value.type_0_ != 0 || value.value_4_ != 0;
}
