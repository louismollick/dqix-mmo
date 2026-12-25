#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Resource/Script.h"

struct Struct_0201c1c8;

struct Struct_ov000_02184264_32 {
    char unknown_0_[8];
    SafeAllocator* pAllocator_8_;
};
extern struct Struct_ov000_02184264_32 gBACTParseState_ov000_02184264;

struct Struct_ov000_0216cdec {
    int opcode_0_;
    int unknown_4_;
    signed short unknown_8_;
};

extern "C" void AppendBACTCommand_ov000_02169b78(struct Struct_ov000_0216cdec*);

// USA: func_ov000_0216cdec
extern "C" ARM int func_ov000_0216cdec(struct Struct_0201c1c8* arg0, int arg1) {
    struct Struct_ov000_0216cdec* var0 = (struct Struct_ov000_0216cdec*)gBACTParseState_ov000_02184264.pAllocator_8_->Allocate(0xc);
    var0->opcode_0_ = 0x7d;
    signed short var1 = -1;
    if (arg1 > 0) {
        var1 = (signed short)((Script::Parameter*)arg0)->ToInt();
    }
    var0->unknown_8_ = var1;
    AppendBACTCommand_ov000_02169b78(var0);
    return 1;
}
