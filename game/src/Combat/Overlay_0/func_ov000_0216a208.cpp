#include <globaldefs.h>
#include <Resource/Script.h>
#include <Memory/SafeAllocator.h>

struct Struct_ov000_0216a208 {
    unsigned int opcode_0_;
    Struct_ov000_0216a208* unknown_4_;
    short label_8_;
    short condition_a_;
    int floatOperands_c_[1];
    short intOperands_10_[2];
};
struct Struct_ov000_02184264_4 {
    void* unknown_0_;
    void* unknown_4_;
    SafeAllocator* pAllocator_8_;
};
extern "C" {
    extern Struct_ov000_02184264_4 gBACTParseState_ov000_02184264;
    void AppendBACTCommand_ov000_02169b78(Struct_ov000_0216a208*);
}

// USA: AppendBACTBranchCommand_ov000_0216a208
extern "C" ARM int AppendBACTBranchCommand_ov000_0216a208(Script::Parameter* params, int numParams)
{
    Struct_ov000_0216a208* command = static_cast<Struct_ov000_0216a208*>(
        gBACTParseState_ov000_02184264.pAllocator_8_->Allocate(sizeof(Struct_ov000_0216a208)));
    command->opcode_0_ = 9;
    command->label_8_ = params[0].ToInt();
    if (numParams > 1) {
        Script::Parameter* conditionParam = &params[1];
        params += 2;
        command->condition_a_ = conditionParam->ToInt();
        int i;
        int intOperandCount;
        int floatOperandCount;
        floatOperandCount = 0;
        intOperandCount = 0;
        for (i = 0; i < numParams - 2; i++) {
            if (params->type == 1) {
                command->intOperands_10_[intOperandCount] = params->ToInt();
                params++;
                intOperandCount++;
            } else if (params->type == 2) {
                float floatOperand = params->ToFloat();
                params++;
                command->floatOperands_c_[floatOperandCount] = 4096.0f * floatOperand;
                floatOperandCount++;
            } else if (params->type == 0) {
                params++;
            }
        }
    } else {
        command->condition_a_ = 0;
    }
    AppendBACTCommand_ov000_02169b78(command);
    return 1;
}
