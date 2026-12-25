#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Resource/Script.h"

extern "C" void AppendBACTCommand_ov000_02169b78(void* command);

struct Struct_ov000_02184264_6 {
    unsigned char unknown_0_[8];
    SafeAllocator* pAllocator_8_;
};
extern struct Struct_ov000_02184264_6 gBACTParseState_ov000_02184264;

extern char gPacExtension_ov000_02183fbc[];
extern char gCHRExtension_ov000_02183fc1[];

struct Struct_ov000_0216a570 {
    int opcode_0_;
    void* pNext_4_;
    signed char effectId_8_;
    char* pFileName_c_;
};

// USA: AppendBACTLoadEffectResourceCommand_ov000_0216a570
extern "C" ARM int AppendBACTLoadEffectResourceCommand_ov000_0216a570(Script::Parameter* params) {
    struct Struct_ov000_0216a570* var0 = (struct Struct_ov000_0216a570*)gBACTParseState_ov000_02184264.pAllocator_8_->Allocate(sizeof(struct Struct_ov000_0216a570));
    if (params[0].type == 0) {
        var0->opcode_0_ = 0;
        var0->pNext_4_ = 0;
        var0->opcode_0_ = 0x14;
        var0->effectId_8_ = -1;
        const char* var1 = params[0].ToString();
        var0->pFileName_c_ = (char*)gBACTParseState_ov000_02184264.pAllocator_8_->Allocate(strlen(var1) + 1);
        strcpy(var0->pFileName_c_, var1);
        char* var2 = strstr(var0->pFileName_c_, gPacExtension_ov000_02183fbc);
        if (var2 != NULL) {
            strcpy(var2, gCHRExtension_ov000_02183fc1);
        }
    } else if (params[0].type == 1) {
        var0->opcode_0_ = 0;
        var0->pNext_4_ = 0;
        var0->opcode_0_ = 0x14;
        var0->effectId_8_ = params[0].ToInt();
        const char* var3 = params[1].ToString();
        var0->pFileName_c_ = (char*)gBACTParseState_ov000_02184264.pAllocator_8_->Allocate(strlen(var3) + 1);
        strcpy(var0->pFileName_c_, var3);
        char* var4 = strstr(var0->pFileName_c_, gPacExtension_ov000_02183fbc);
        if (var4 != NULL) {
            strcpy(var4, gCHRExtension_ov000_02183fc1);
        }
    }
    AppendBACTCommand_ov000_02169b78(var0);
    return 1;
}
