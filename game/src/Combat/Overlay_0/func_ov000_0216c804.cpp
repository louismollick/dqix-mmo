#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Resource/Script.h"

struct Struct_0201c1c8;

struct Struct_ov000_02184264_28 {
    char unknown_0_[8];
    SafeAllocator* pAllocator_8_;
};
extern struct Struct_ov000_02184264_28 gBACTParseState_ov000_02184264;

struct Struct_ov000_0216c804 {
    int opcode_0_;
    int unknown_4_;
    unsigned char unknown_8_;
};

extern "C" void AppendBACTCommand_ov000_02169b78(struct Struct_ov000_0216c804*);

// USA: func_ov000_0216c804
#pragma optimize_for_size off
extern "C" ARM int func_ov000_0216c804(struct Struct_0201c1c8* arg0, int arg1) {
    struct Struct_ov000_0216c804* var0 = (struct Struct_ov000_0216c804*)gBACTParseState_ov000_02184264.pAllocator_8_->Allocate(0xc);
    var0->opcode_0_ = 0x72;
    unsigned char var1 = 0;
    if (arg1 >= 1) {
        var1 = (unsigned char)((Script::Parameter*)arg0)->ToInt();
    }
    var0->unknown_8_ = var1;
    AppendBACTCommand_ov000_02169b78(var0);
    return 1;
}
