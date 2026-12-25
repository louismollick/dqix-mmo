#include <globaldefs.h>

struct Struct_ov017_021d4a38_2 {
	int type_0_;
	union { int value_4_; float floatValue_4_; };
};

struct Struct_ov017_021d4e38 {
	int opcode_0_;
	int firstOperand_4_;
	union { int secondOperand_8_; float floatConstant_8_; };
};

struct Struct_ov017_021d4e38_2 {
	unsigned char unknown_0_[0x14];
	Struct_ov017_021d4a38_2* pValueStackTop_14_;
	unsigned char unknown_18_[4];
	int pGlobals_1c_;
	unsigned char unknown_20_[4];
	int pCallStack_24_;
	int pCallStackTop_28_;
	unsigned char unknown_2c_[4];
	int pFrame_30_;
	void* pFunction_34_;
	Struct_ov017_021d4e38* pInstruction_38_;
	int isFinished_3c_;
	int unknown_40_;
	unsigned char unknown_44_[4];
	int pCode_48_;
	int returnValue_4c_;
	int unknown_50_;
};

struct Struct_ov017_021d4a38;
struct Struct_ov017_021d4a78_2;
struct Struct_ov017_021d4a98_2;
struct Struct_ov017_021d4ab8_2;
struct Struct_ov017_021d4b9c_2;
struct Struct_ov017_021d4bc8_2;
struct Struct_ov017_021d4bc8;
struct Struct_ov017_021d4af8_2;
struct Struct_ov017_021d4af8;

extern "C" void PushScriptValue_ov017_021d4a38(Struct_ov017_021d4a38* scriptVM, Struct_ov017_021d4a38_2 value);
extern "C" void CopyScriptValue_ov017_021d4a64(Struct_ov017_021d4a38_2* destination, Struct_ov017_021d4a38_2* source);
extern "C" void PushScriptInt_ov017_021d4a78(Struct_ov017_021d4a78_2* scriptVM, int number);
extern "C" void PushScriptString_ov017_021d4a98(Struct_ov017_021d4a98_2* scriptVM, int string);
extern "C" void PushScriptRef_ov017_021d4ab8(Struct_ov017_021d4ab8_2* scriptVM, int variable);
extern "C" int LeaveScriptFunction_ov017_021d4b9c(Struct_ov017_021d4b9c_2* scriptVM);
extern "C" void CallScriptNative_ov017_021d4bc8(Struct_ov017_021d4bc8_2* scriptVM, Struct_ov017_021d4bc8* values, int valueCount);
extern "C" int EnterScriptFunction_ov017_021d4af8(Struct_ov017_021d4af8_2* scriptVM, Struct_ov017_021d4af8* function, int callInstruction);

extern "C" int IsScriptValueTrue_ov017_021d49ac(Struct_ov017_021d4a38_2 value);
extern "C" int GetCheckedScriptInt_ov017_021d4980(Struct_ov017_021d4a38_2 value, void* function);
extern "C" void func_ov017_021d4ad8(Struct_ov017_021d4e38_2* arg0, float arg1);

extern "C" void ExitProgram_0200159c(int arg0) __attribute__((noreturn));
extern "C" void FlushStream_02001878(void* stream);
extern "C" float _d2f(double arg0);
extern "C" double ComputeSine_02009424(double angle);
extern "C" double func_02008dcc(double arg0);
extern int data_020eec2c;

#define IsTruthy IsScriptValueTrue_ov017_021d49ac
#define Resolve GetCheckedScriptInt_ov017_021d4980
#define PushFloat func_ov017_021d4ad8
#define PushInt(s, v) PushScriptInt_ov017_021d4a78((Struct_ov017_021d4a78_2*)(s), (v))
#define PushCode(s, v) PushScriptString_ov017_021d4a98((Struct_ov017_021d4a98_2*)(s), (v))
#define PushRef(s, v) PushScriptRef_ov017_021d4ab8((Struct_ov017_021d4ab8_2*)(s), (v))
#define Push(s, v) PushScriptValue_ov017_021d4a38((Struct_ov017_021d4a38*)(s), (v))

#define SlotPtr(base, idx) (((Struct_ov017_021d4a38_2*)(base)) + (idx))
#define Slot(base, idx) (*SlotPtr((base), (idx)))

inline Struct_ov017_021d4a38_2 inline_ov017_021d4e38(Struct_ov017_021d4e38_2* arg0) {
	arg0->pValueStackTop_14_--;
	return *arg0->pValueStackTop_14_;
}

#pragma opt_dead_assignments off

// USA: RunScriptInstructions_ov017_021d4e38
extern "C" ARM void RunScriptInstructions_ov017_021d4e38(Struct_ov017_021d4e38_2* scriptVM, Struct_ov017_021d4e38* code) {
	Struct_ov017_021d4a38_2 storedValue, rightValue, leftValue;

	scriptVM->pInstruction_38_ = code;
	for (;;) {
		switch (scriptVM->pInstruction_38_->opcode_0_) {
		case 1:
			switch (scriptVM->pInstruction_38_->secondOperand_8_) {
			case 1:
				Push(scriptVM, Slot(scriptVM->pFrame_30_, scriptVM->pInstruction_38_->firstOperand_4_));
				break;
			case 0x40:
				Push(scriptVM, Slot(scriptVM->pGlobals_1c_, scriptVM->pInstruction_38_->firstOperand_4_));
				break;
			case 2: {
				int elementIndex = Resolve(inline_ov017_021d4e38(scriptVM), scriptVM->pFunction_34_);
				Push(scriptVM, SlotPtr(scriptVM->pFrame_30_, scriptVM->pInstruction_38_->firstOperand_4_)[elementIndex]);
				break;
			}
			case 4: {
				int refElementIndex = Resolve(inline_ov017_021d4e38(scriptVM), scriptVM->pFunction_34_);
				Push(scriptVM, Slot(Slot(scriptVM->pFrame_30_, scriptVM->pInstruction_38_->firstOperand_4_).value_4_, refElementIndex));
				break;
			}
			case 8:
				Slot(scriptVM->pFrame_30_, scriptVM->pInstruction_38_->firstOperand_4_).type_0_ = 1;
				Push(scriptVM, Slot(scriptVM->pFrame_30_, scriptVM->pInstruction_38_->firstOperand_4_));
				break;
			case 0x200:
				Slot(scriptVM->pGlobals_1c_, scriptVM->pInstruction_38_->firstOperand_4_).type_0_ = 1;
				Push(scriptVM, Slot(scriptVM->pGlobals_1c_, scriptVM->pInstruction_38_->firstOperand_4_));
				break;
			case 0x10: {
				int floatElementIndex = Resolve(inline_ov017_021d4e38(scriptVM), scriptVM->pFunction_34_);
				SlotPtr(scriptVM->pFrame_30_, scriptVM->pInstruction_38_->firstOperand_4_)[floatElementIndex].type_0_ = 1;
				Push(scriptVM, SlotPtr(scriptVM->pFrame_30_, scriptVM->pInstruction_38_->firstOperand_4_)[floatElementIndex]);
				break;
			}
			case 0x20: {
				int refFloatElementIndex = Resolve(inline_ov017_021d4e38(scriptVM), scriptVM->pFunction_34_);
				Slot(Slot(scriptVM->pFrame_30_, scriptVM->pInstruction_38_->firstOperand_4_).value_4_, refFloatElementIndex).type_0_ = 1;
				Push(scriptVM, Slot(Slot(scriptVM->pFrame_30_, scriptVM->pInstruction_38_->firstOperand_4_).value_4_, refFloatElementIndex));
				break;
			}
			}
			break;

		case 2:
			switch (scriptVM->pInstruction_38_->secondOperand_8_) {
			case 1:
				PushRef(scriptVM, (int)SlotPtr(scriptVM->pFrame_30_, scriptVM->pInstruction_38_->firstOperand_4_));
				break;
			case 0x40:
				PushRef(scriptVM, (int)SlotPtr(scriptVM->pGlobals_1c_, scriptVM->pInstruction_38_->firstOperand_4_));
				break;
			case 2: {
				int targetIndex = Resolve(inline_ov017_021d4e38(scriptVM), scriptVM->pFunction_34_);
				PushRef(scriptVM, (int)(SlotPtr(scriptVM->pFrame_30_, scriptVM->pInstruction_38_->firstOperand_4_) + targetIndex));
				break;
			}
			case 4: {
				int refTargetIndex = Resolve(inline_ov017_021d4e38(scriptVM), scriptVM->pFunction_34_);
				PushRef(scriptVM, (int)SlotPtr(Slot(scriptVM->pFrame_30_, scriptVM->pInstruction_38_->firstOperand_4_).value_4_, refTargetIndex));
				break;
			}
			case 8:
				PushRef(scriptVM, (int)SlotPtr(scriptVM->pFrame_30_, scriptVM->pInstruction_38_->firstOperand_4_));
				break;
			case 0x200:
				PushRef(scriptVM, (int)SlotPtr(scriptVM->pGlobals_1c_, scriptVM->pInstruction_38_->firstOperand_4_));
				break;
			case 0x10: {
				int floatTargetIndex = Resolve(inline_ov017_021d4e38(scriptVM), scriptVM->pFunction_34_);
				PushRef(scriptVM, (int)(SlotPtr(scriptVM->pFrame_30_, scriptVM->pInstruction_38_->firstOperand_4_) + floatTargetIndex));
				break;
			}
			case 0x20: {
				int refFloatTargetIndex = Resolve(inline_ov017_021d4e38(scriptVM), scriptVM->pFunction_34_);
				PushRef(scriptVM, (int)SlotPtr(Slot(scriptVM->pFrame_30_, scriptVM->pInstruction_38_->firstOperand_4_).value_4_, refFloatTargetIndex));
				break;
			}
			}
			break;

		case 5:
			storedValue = inline_ov017_021d4e38(scriptVM);
			CopyScriptValue_ov017_021d4a64((Struct_ov017_021d4a38_2*)inline_ov017_021d4e38(scriptVM).value_4_, &storedValue);
			Push(scriptVM, storedValue);
			break;

		case 3:
			if (scriptVM->pInstruction_38_->firstOperand_4_ == 1) {
				PushInt(scriptVM, scriptVM->pInstruction_38_->secondOperand_8_);
			} else if (scriptVM->pInstruction_38_->firstOperand_4_ == 3) {
				PushCode(scriptVM, scriptVM->pCode_48_ + scriptVM->pInstruction_38_->secondOperand_8_);
			} else if (scriptVM->pInstruction_38_->firstOperand_4_ == 2) {
				PushFloat(scriptVM, scriptVM->pInstruction_38_->floatConstant_8_);
			}
			break;

		case 4:
			scriptVM->pValueStackTop_14_--;
			break;

		case 16:
			if (scriptVM->unknown_40_ == 0) {
				scriptVM->pInstruction_38_ = (Struct_ov017_021d4e38*)(scriptVM->pCode_48_ + scriptVM->pInstruction_38_->firstOperand_4_);
				continue;
			}
			break;

		case 18:
			if (scriptVM->unknown_40_ != 0) {
				break;
			}
			if (IsTruthy(inline_ov017_021d4e38(scriptVM))) {
				if (scriptVM->pInstruction_38_->secondOperand_8_ != 0) {
					PushInt(scriptVM, 1);
				}
				scriptVM->pInstruction_38_ = (Struct_ov017_021d4e38*)(scriptVM->pCode_48_ + scriptVM->pInstruction_38_->firstOperand_4_);
				continue;
			}
			break;

		case 17:
			if (scriptVM->unknown_40_ != 0) {
				break;
			}
			if (!IsTruthy(inline_ov017_021d4e38(scriptVM))) {
				if (scriptVM->pInstruction_38_->secondOperand_8_ != 0) {
					PushInt(scriptVM, 0);
				}
				scriptVM->pInstruction_38_ = (Struct_ov017_021d4e38*)(scriptVM->pCode_48_ + scriptVM->pInstruction_38_->firstOperand_4_);
				continue;
			}
			break;

		case 14:
			rightValue = inline_ov017_021d4e38(scriptVM);
			leftValue = inline_ov017_021d4e38(scriptVM);
			if (leftValue.type_0_ == 0 && rightValue.type_0_ == 0) {
				switch (scriptVM->pInstruction_38_->firstOperand_4_) {
				case 0x28: PushInt(scriptVM, rightValue.value_4_ == leftValue.value_4_); break;
				case 0x29: PushInt(scriptVM, rightValue.value_4_ != leftValue.value_4_); break;
				case 0x2a: PushInt(scriptVM, leftValue.value_4_ < rightValue.value_4_); break;
				case 0x2b: PushInt(scriptVM, leftValue.value_4_ <= rightValue.value_4_); break;
				case 0x2c: PushInt(scriptVM, leftValue.value_4_ > rightValue.value_4_); break;
				case 0x2d: PushInt(scriptVM, leftValue.value_4_ >= rightValue.value_4_); break;
				}
			} else {
				float rightNumber, leftNumber;
				if (leftValue.type_0_ == 1 && rightValue.type_0_ == 1) {
					rightNumber = rightValue.floatValue_4_;
					leftNumber = leftValue.floatValue_4_;
				} else if (leftValue.type_0_ == 0 && rightValue.type_0_ == 1) {
					rightNumber = rightValue.floatValue_4_;
					leftNumber = (float)leftValue.value_4_;
				} else if (leftValue.type_0_ == 1 && rightValue.type_0_ == 0) {
					rightNumber = (float)rightValue.value_4_;
					leftNumber = leftValue.floatValue_4_;
				} else {
					ExitProgram_0200159c(-1);
				}
				switch (scriptVM->pInstruction_38_->firstOperand_4_) {
				case 0x28: PushInt(scriptVM, rightNumber == leftNumber); break;
				case 0x29: PushInt(scriptVM, rightNumber != leftNumber); break;
				case 0x2a: PushInt(scriptVM, leftNumber < rightNumber); break;
				case 0x2b: PushInt(scriptVM, leftNumber <= rightNumber); break;
				case 0x2c: PushInt(scriptVM, leftNumber > rightNumber); break;
				case 0x2d: PushInt(scriptVM, leftNumber >= rightNumber); break;
				}
			}
			break;

		case 6:
			rightValue = inline_ov017_021d4e38(scriptVM);
			leftValue = inline_ov017_021d4e38(scriptVM);
			if (leftValue.type_0_ == 0 && rightValue.type_0_ == 0) {
				PushInt(scriptVM, leftValue.value_4_ + rightValue.value_4_);
			} else if (leftValue.type_0_ == 1 && rightValue.type_0_ == 1) {
				PushFloat(scriptVM, leftValue.floatValue_4_ + rightValue.floatValue_4_);
			} else if (leftValue.type_0_ == 0 && rightValue.type_0_ == 1) {
				PushFloat(scriptVM, (float)leftValue.value_4_ + rightValue.floatValue_4_);
			} else if (leftValue.type_0_ == 1 && rightValue.type_0_ == 0) {
				PushFloat(scriptVM, leftValue.floatValue_4_ + (float)rightValue.value_4_);
			} else {
				ExitProgram_0200159c(-1);
			}
			break;

		case 7:
			rightValue = inline_ov017_021d4e38(scriptVM);
			leftValue = inline_ov017_021d4e38(scriptVM);
			if (leftValue.type_0_ == 0 && rightValue.type_0_ == 0) {
				PushInt(scriptVM, leftValue.value_4_ - rightValue.value_4_);
			} else if (leftValue.type_0_ == 1 && rightValue.type_0_ == 1) {
				PushFloat(scriptVM, leftValue.floatValue_4_ - rightValue.floatValue_4_);
			} else if (leftValue.type_0_ == 0 && rightValue.type_0_ == 1) {
				PushFloat(scriptVM, (float)leftValue.value_4_ - rightValue.floatValue_4_);
			} else if (leftValue.type_0_ == 1 && rightValue.type_0_ == 0) {
				PushFloat(scriptVM, leftValue.floatValue_4_ - (float)rightValue.value_4_);
			} else {
				ExitProgram_0200159c(-1);
			}
			break;

		case 8:
			rightValue = inline_ov017_021d4e38(scriptVM);
			leftValue = inline_ov017_021d4e38(scriptVM);
			if (leftValue.type_0_ == 0 && rightValue.type_0_ == 0) {
				PushInt(scriptVM, leftValue.value_4_ * rightValue.value_4_);
			} else if (leftValue.type_0_ == 1 && rightValue.type_0_ == 1) {
				PushFloat(scriptVM, leftValue.floatValue_4_ * rightValue.floatValue_4_);
			} else if (leftValue.type_0_ == 0 && rightValue.type_0_ == 1) {
				PushFloat(scriptVM, (float)leftValue.value_4_ * rightValue.floatValue_4_);
			} else if (leftValue.type_0_ == 1 && rightValue.type_0_ == 0) {
				PushFloat(scriptVM, leftValue.floatValue_4_ * (float)rightValue.value_4_);
			} else {
				ExitProgram_0200159c(-1);
			}
			break;

		case 9:
			rightValue = inline_ov017_021d4e38(scriptVM);
			leftValue = inline_ov017_021d4e38(scriptVM);
			if (leftValue.type_0_ == 0 && rightValue.type_0_ == 0) {
				PushInt(scriptVM, leftValue.value_4_ / rightValue.value_4_);
			} else if (leftValue.type_0_ == 1 && rightValue.type_0_ == 1) {
				PushFloat(scriptVM, leftValue.floatValue_4_ / rightValue.floatValue_4_);
			} else if (leftValue.type_0_ == 0 && rightValue.type_0_ == 1) {
				PushFloat(scriptVM, (float)leftValue.value_4_ / rightValue.floatValue_4_);
			} else if (leftValue.type_0_ == 1 && rightValue.type_0_ == 0) {
				PushFloat(scriptVM, leftValue.floatValue_4_ / (float)rightValue.value_4_);
			} else {
				ExitProgram_0200159c(-1);
			}
			break;

		case 10: {
			int divisor = Resolve(inline_ov017_021d4e38(scriptVM), scriptVM->pFunction_34_);
			int dividend = Resolve(inline_ov017_021d4e38(scriptVM), scriptVM->pFunction_34_);
			PushInt(scriptVM, dividend % divisor);
			break;
		}

		case 24: {
			int andRightBits = Resolve(inline_ov017_021d4e38(scriptVM), scriptVM->pFunction_34_);
			int andLeftBits = Resolve(inline_ov017_021d4e38(scriptVM), scriptVM->pFunction_34_);
			PushInt(scriptVM, andRightBits & andLeftBits);
			break;
		}

		case 25: {
			int orRightBits = Resolve(inline_ov017_021d4e38(scriptVM), scriptVM->pFunction_34_);
			int orLeftBits = Resolve(inline_ov017_021d4e38(scriptVM), scriptVM->pFunction_34_);
			PushInt(scriptVM, orRightBits | orLeftBits);
			break;
		}

		case 11:
			rightValue = inline_ov017_021d4e38(scriptVM);
			if (rightValue.type_0_ == 0) {
				PushInt(scriptVM, -rightValue.value_4_);
			} else if (rightValue.type_0_ == 1) {
				PushFloat(scriptVM, -rightValue.floatValue_4_);
			} else {
				ExitProgram_0200159c(-1);
			}
			break;

		case 29:
			rightValue = inline_ov017_021d4e38(scriptVM);
			if (rightValue.type_0_ == 0) {
				PushFloat(scriptVM, _d2f(ComputeSine_02009424((double)((float)rightValue.value_4_))));
			} else if (rightValue.type_0_ == 1) {
				PushFloat(scriptVM, _d2f(ComputeSine_02009424((double)(rightValue.floatValue_4_))));
			} else {
				ExitProgram_0200159c(-1);
			}
			break;

		case 30:
			rightValue = inline_ov017_021d4e38(scriptVM);
			if (rightValue.type_0_ == 0) {
				PushFloat(scriptVM, _d2f(func_02008dcc((double)((float)rightValue.value_4_))));
			} else if (rightValue.type_0_ == 1) {
				PushFloat(scriptVM, _d2f(func_02008dcc((double)(rightValue.floatValue_4_))));
			} else {
				ExitProgram_0200159c(-1);
			}
			break;

		case 26:
			rightValue = inline_ov017_021d4e38(scriptVM);
			if (rightValue.type_0_ == 0) {
				PushInt(scriptVM, rightValue.value_4_ == 0);
			} else {
				ExitProgram_0200159c(-1);
			}
			break;

		case 12:
			rightValue = inline_ov017_021d4e38(scriptVM);
			if (rightValue.type_0_ == 0) {
				PushFloat(scriptVM, (float)rightValue.value_4_);
			} else if (rightValue.type_0_ == 1) {
				PushFloat(scriptVM, rightValue.floatValue_4_);
			} else {
				ExitProgram_0200159c(-1);
			}
			break;

		case 13:
			rightValue = inline_ov017_021d4e38(scriptVM);
			if (rightValue.type_0_ == 0) {
				PushInt(scriptVM, rightValue.value_4_);
			} else if (rightValue.type_0_ == 1) {
				PushInt(scriptVM, (int)rightValue.floatValue_4_);
			} else {
				ExitProgram_0200159c(-1);
			}
			break;

		case 20: {
			scriptVM->pValueStackTop_14_ -= scriptVM->pInstruction_38_->firstOperand_4_;
			Struct_ov017_021d4a38_2* poppedValue = scriptVM->pValueStackTop_14_;
			int poppedCount = scriptVM->pInstruction_38_->firstOperand_4_;
			for (int i = 0; i < poppedCount; i++, poppedValue++) {
				FlushStream_02001878(&data_020eec2c);
			}
			break;
		}

		case 21:
			scriptVM->pValueStackTop_14_ -= scriptVM->pInstruction_38_->firstOperand_4_;
			if (scriptVM->unknown_40_ == 0) {
				CallScriptNative_ov017_021d4bc8((Struct_ov017_021d4bc8_2*)scriptVM, (Struct_ov017_021d4bc8*)scriptVM->pValueStackTop_14_,
				                                scriptVM->pInstruction_38_->firstOperand_4_);
			}
			break;

		case 27:
			scriptVM->isFinished_3c_ = 1;
			scriptVM->pInstruction_38_ = NULL;
			return;

		case 19:
			scriptVM->pInstruction_38_ = (Struct_ov017_021d4e38*)(EnterScriptFunction_ov017_021d4af8((Struct_ov017_021d4af8_2*)scriptVM,
			                                               (Struct_ov017_021d4af8*)(scriptVM->pCode_48_ + scriptVM->pInstruction_38_->secondOperand_8_),
			                                               (int)scriptVM->pInstruction_38_) - 0xc);
			break;

		case 15:
			storedValue = inline_ov017_021d4e38(scriptVM);
			if (scriptVM->pCallStackTop_28_ != scriptVM->pCallStack_24_) {
				scriptVM->pValueStackTop_14_ = (Struct_ov017_021d4a38_2*)scriptVM->pFrame_30_;
				scriptVM->pInstruction_38_ = (Struct_ov017_021d4e38*)LeaveScriptFunction_ov017_021d4b9c((Struct_ov017_021d4b9c_2*)scriptVM);
			} else {
				scriptVM->returnValue_4c_ = storedValue.value_4_;
				Push(scriptVM, storedValue);
				scriptVM->pInstruction_38_ = NULL;
				scriptVM->isFinished_3c_ = 1;
				return;
			}
			Push(scriptVM, storedValue);
			break;

		case 23:
			if (scriptVM->unknown_40_ != 0) {
				break;
			}
			scriptVM->pInstruction_38_ = scriptVM->pInstruction_38_ + 1;
			return;

		case 28:
			scriptVM->unknown_50_++;
			if (scriptVM->unknown_40_ != 0) {
				scriptVM->unknown_40_ = 0;
				scriptVM->pInstruction_38_ = scriptVM->pInstruction_38_ + 1;
				return;
			}
			break;
		}
		scriptVM->pInstruction_38_++;
	}
}

#pragma opt_dead_assignments reset
