#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Resource/Script.h"

struct Struct_0201d530 { int unknown_0_; union { int unknown_0_; float unknown1_0_; } unknown_4_; };

struct Struct_ov000_02184264_30 {
    char unknown_0_[8];
    SafeAllocator* pAllocator_8_;
};
extern struct Struct_ov000_02184264_30 gBACTParseState_ov000_02184264;

struct Struct_ov000_0216cd28 {
    int opcode_0_;
    int unknown_4_;
    int halfAngle_8_;
};

extern "C" void AppendBACTCommand_ov000_02169b78(struct Struct_ov000_0216cd28*);

// USA: func_ov000_0216cd28
extern "C" ARM int func_ov000_0216cd28(struct Struct_0201d530* arg0, int arg1) {
    struct Struct_ov000_0216cd28* var0 = (struct Struct_ov000_0216cd28*)gBACTParseState_ov000_02184264.pAllocator_8_->Allocate(0xc);
    var0->opcode_0_ = 0x7b;
    int var1 = 0xf000;
    if (arg1 > 0) {
        float var2 = ((Script::Parameter*)arg0)->ToFloat();
        var1 = (int)(var2 * 4096.0f);
    }
    var0->halfAngle_8_ = var1;
    AppendBACTCommand_ov000_02169b78(var0);
    return 1;
}
