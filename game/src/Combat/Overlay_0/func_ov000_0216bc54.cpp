#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Resource/Script.h"

struct Struct_0201d530;

struct Struct_ov000_02184264_18 {
    char unknown_0_[8];
    SafeAllocator* pAllocator_8_;
};
extern struct Struct_ov000_02184264_18 gBACTParseState_ov000_02184264;

struct Struct_ov000_0216bc54 {
    int opcode_0_;
    int unknown_4_;
    int gapDistance_8_;
};

extern "C" void AppendBACTCommand_ov000_02169b78(struct Struct_ov000_0216bc54*);

// USA: func_ov000_0216bc54
extern "C" ARM int func_ov000_0216bc54(struct Struct_0201d530* arg0) {
    struct Struct_ov000_0216bc54* var0 = (struct Struct_ov000_0216bc54*)gBACTParseState_ov000_02184264.pAllocator_8_->Allocate(0xc);
    var0->opcode_0_ = 0x4d;
    var0->gapDistance_8_ = (int)(4096.0f * ((Script::Parameter*)arg0)->ToFloat());
    AppendBACTCommand_ov000_02169b78(var0);
    return 1;
}
