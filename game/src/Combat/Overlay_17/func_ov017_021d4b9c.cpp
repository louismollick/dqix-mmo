#include <globaldefs.h>

struct Struct_ov017_021d4b9c { int pCallInstruction_0_; int pCallerFrame_4_; int pCallerFunction_8_; };
struct Struct_ov017_021d4b9c_2 {
	unsigned char unknown_0_[0x28];
	Struct_ov017_021d4b9c* pCallStackTop_28_;
	unsigned char unknown_2c_[4];
	int pFrame_30_;
	int pFunction_34_;
};

// USA: LeaveScriptFunction_ov017_021d4b9c
extern "C" ARM int LeaveScriptFunction_ov017_021d4b9c(Struct_ov017_021d4b9c_2* scriptVM) {
	scriptVM->pCallStackTop_28_--;
	scriptVM->pFrame_30_ = scriptVM->pCallStackTop_28_->pCallerFrame_4_;
	scriptVM->pFunction_34_ = scriptVM->pCallStackTop_28_->pCallerFunction_8_;
	return scriptVM->pCallStackTop_28_->pCallInstruction_0_;
}
