#include <globaldefs.h>

typedef void (*Type_ov017_021d4bc8)(void*, int);

struct Struct_ov017_021d4bc8_2 { unsigned char unknown_0_[4]; int nativeCount_4_; Type_ov017_021d4bc8* pNatives_8_; };
struct Struct_ov017_021d4bc8 { unsigned char unknown_0_[4]; int nativeIndex_4_; unsigned char params_8_[1]; };

// USA: CallScriptNative_ov017_021d4bc8
extern "C" ARM void CallScriptNative_ov017_021d4bc8(Struct_ov017_021d4bc8_2* scriptVM, Struct_ov017_021d4bc8* values, int valueCount) {
	int nativeIndex = values->nativeIndex_4_;
	if (nativeIndex < 0) return;
	if (nativeIndex >= scriptVM->nativeCount_4_) return;
	Type_ov017_021d4bc8 native = scriptVM->pNatives_8_[nativeIndex];
	if (!native) return;
	native(&values->params_8_, valueCount - 1);
}
