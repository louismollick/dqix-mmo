#include <globaldefs.h>
#include "std_library_functions.h"

struct Struct_ov017_021d4af8_3 { int pCallInstruction_0_; int pCallerFrame_4_; int pCallerFunction_8_; };
struct Struct_ov017_021d4af8 { int codeOffset_0_; char unknown_4_[4]; int frameSlotCount_8_; int argCount_c_; };

struct Struct_ov017_021d4af8_2 {
	char unknown_0_[0x14];
	int pValueStackTop_14_;
	char unknown_18_[0x28 - 0x14 - 4];
	struct Struct_ov017_021d4af8_3* pCallStackTop_28_;
	struct Struct_ov017_021d4af8_3* pCallStackEnd_2c_;
	int pFrame_30_;
	struct Struct_ov017_021d4af8* pFunction_34_;
	char unknown_38_[0x48 - 0x34 - 4];
	int pCode_48_;
};

extern "C" void ExitProgram_0200159c(int arg0);

// USA: EnterScriptFunction_ov017_021d4af8
extern "C" ARM int EnterScriptFunction_ov017_021d4af8(struct Struct_ov017_021d4af8_2* scriptVM, struct Struct_ov017_021d4af8* function, int callInstruction) {
	struct Struct_ov017_021d4af8_3* callRecord = scriptVM->pCallStackTop_28_;
	if (callRecord >= scriptVM->pCallStackEnd_2c_) {
		ExitProgram_0200159c(-2);
	}
	callRecord->pCallInstruction_0_ = callInstruction;
	scriptVM->pCallStackTop_28_->pCallerFunction_8_ = (int)scriptVM->pFunction_34_;
	scriptVM->pCallStackTop_28_->pCallerFrame_4_ = scriptVM->pFrame_30_;

	scriptVM->pFrame_30_ = scriptVM->pValueStackTop_14_ - (function->argCount_c_ << 3);
	scriptVM->pValueStackTop_14_ = scriptVM->pFrame_30_ + (function->frameSlotCount_8_ << 3);
	scriptVM->pFunction_34_ = function;
	scriptVM->pCallStackTop_28_ = (struct Struct_ov017_021d4af8_3*)((char*)scriptVM->pCallStackTop_28_ + 0xc);

	memset((void*)(scriptVM->pFrame_30_ + (scriptVM->pFunction_34_->argCount_c_ << 3)), 0, (scriptVM->pFunction_34_->frameSlotCount_8_ - scriptVM->pFunction_34_->argCount_c_) << 3);

	return scriptVM->pCode_48_ + function->codeOffset_0_;
}
