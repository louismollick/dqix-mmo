#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Resource/Script.h"

extern "C" void AppendBACTCommand_ov000_02169b78(void* command);
extern "C" void __clear(void* arg0, int arg1);

struct BACTParseState_ov000_02184264_2 {
    unsigned char unknown_0_[8];
    SafeAllocator* pAllocator_8_;
};
extern struct BACTParseState_ov000_02184264_2 gBACTParseState_ov000_02184264;

struct Struct_ov000_0216a68c {
    int opcode_0_;
    int pNext_4_;
    char* pAnimationName_8_;
    unsigned char animationFlags_c_;
    signed char slotIndex_d_;
    short effectId_e_;
    unsigned char placementFlags_10_;
    Vector3fix16 offset_12_;
    short progressThreshold_18_;
    unsigned char unknown_1a_;
    unsigned char unknown_1b_;
};

// USA: AppendBACTPlayEffectCommand_ov000_0216a68c
extern "C" ARM int AppendBACTPlayEffectCommand_ov000_0216a68c(Script::Parameter* params, int numParams) {
    Struct_ov000_0216a68c* var0 = (Struct_ov000_0216a68c*)gBACTParseState_ov000_02184264.pAllocator_8_->Allocate(sizeof(Struct_ov000_0216a68c));
    int var1;
    int var2 = -1;
    const char* var3;
    char* var4 = NULL;
    int var5 = 0;
    int var6 = 1;
    int var7 = 0;
    int var8 = 0;
    short var9 = 0;
    Vector3fix16 var10;
    __clear(&var10, sizeof(var10));
    if (params[0].type == 1) {
        if (numParams >= 3 && params[2].type == 0) {
            var1 = params++->ToInt();
            var2 = params++->ToInt() - 0x1a;
            var3 = params++->ToString();
            if (var3 != NULL) {
                var4 = (char*)gBACTParseState_ov000_02184264.pAllocator_8_->Allocate(strlen(var3) + 1);
                strcpy(var4, var3);
            }
            if (numParams >= 4) {
                var6 = params++->ToInt();
            }
            if (numParams >= 5) {
                var7 = params++->ToInt() != 0;
            }
            if (numParams >= 6) {
                var8 = params++->ToInt() != 0;
            }
        } else {
            var1 = params++->ToInt() + 100;
            if (numParams >= 2) {
                var5 = params++->ToInt();
            }
            if (numParams >= 3) {
                params->ToVec3fix16(&var10);
            }
        }
    } else if (params[0].type == 2) {
        var9 = params++->ToFloat() * 4096.0f;
        if (numParams >= 2) {
            var1 = params++->ToInt() + 100;
        } else {
            return 0;
        }
        if (numParams >= 3) {
            var5 = params++->ToInt();
        }
        if (numParams >= 4) {
            params->ToVec3fix16(&var10);
        }
    } else {
        return 0;
    }
    var0->opcode_0_ = 0;
    var0->pNext_4_ = 0;
    var0->opcode_0_ = 0x15;
    var0->progressThreshold_18_ = var9;
    var0->effectId_e_ = var1;
    var0->slotIndex_d_ = var2;
    var0->placementFlags_10_ = var5;
    var0->pAnimationName_8_ = var4;
    var0->animationFlags_c_ = var6;
    Vector3fix16Copy(&var0->offset_12_, &var10);
    var0->unknown_1a_ = var7;
    var0->unknown_1b_ = var8;
    AppendBACTCommand_ov000_02169b78(var0);
    return 1;
}
