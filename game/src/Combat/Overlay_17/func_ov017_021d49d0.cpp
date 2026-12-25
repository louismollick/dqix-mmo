#include <globaldefs.h>

struct Struct_ov001_021538d4;
extern "C" void func_ov017_021d4a24(Struct_ov001_021538d4* arg0);

struct Struct_ov001_02165828 {
	int unknown_0_;
	int nativeCount_4_;
	unsigned char unknown_8_[4];
	int valueStackCapacity_c_;
	int pValueStack_10_;
	int pValueStackTop_14_;
	int pValueStackEnd_18_;
	unsigned char unknown_1c_[4];
	int callStackCapacity_20_;
	int pCallStack_24_;
	int pCallStackTop_28_;
	int pCallStackEnd_2c_;
	unsigned char unknown_30_[8];
	int pInstruction_38_;
	unsigned char unknown_3c_[4];
	int unknown_40_;
};

// USA: ResetScriptVM_ov017_021d49d0
extern "C" ARM Struct_ov001_02165828* ResetScriptVM_ov017_021d49d0(Struct_ov001_02165828* scriptVM) {
	scriptVM->pValueStackTop_14_ = scriptVM->pValueStack_10_;
	scriptVM->pValueStackEnd_18_ = scriptVM->pValueStack_10_;
	scriptVM->pCallStackTop_28_ = scriptVM->pCallStack_24_;
	scriptVM->pCallStackEnd_2c_ = scriptVM->pCallStack_24_;
	scriptVM->pInstruction_38_ = 0;
	scriptVM->nativeCount_4_ = 0;
	scriptVM->valueStackCapacity_c_ = 0;
	scriptVM->callStackCapacity_20_ = 0;
	scriptVM->unknown_40_ = 0;
	scriptVM->unknown_0_ = 1;
	func_ov017_021d4a24((Struct_ov001_021538d4*)scriptVM);
	return scriptVM;
}
