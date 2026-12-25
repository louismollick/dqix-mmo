#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Resource/Script.h"

struct Struct_0201d530 { int unknown_0_; union { int unknown_0_; float unknown1_0_; } unknown_4_; };

struct Struct_ov000_02184264_5 {
    char unknown_0_[8];
    SafeAllocator* pAllocator_8_;
};
extern struct Struct_ov000_02184264_5 gBACTParseState_ov000_02184264;

struct Struct_ov000_02169fa4 {
    int opcode_0_;
    int unknown_4_;
    unsigned short unknown_8_;
    unsigned short unknown_a_;
};

extern "C" void AppendBACTCommand_ov000_02169b78(struct Struct_ov000_02169fa4*);

// USA: func_ov000_02169fa4
extern "C" ARM int func_ov000_02169fa4(struct Struct_0201d530* arg0) {
    struct Struct_ov000_02169fa4* var0 = (struct Struct_ov000_02169fa4*)gBACTParseState_ov000_02184264.pAllocator_8_->Allocate(0xc);
    var0->opcode_0_ = 6;
    var0->unknown_8_ = (unsigned short)(int)(((Script::Parameter*)arg0)->ToFloat() * 4096.0f);
    var0->unknown_a_ = (unsigned short)(int)(((Script::Parameter*)((struct Struct_0201d530*)((char*)arg0 + 8)))->ToFloat() * 4096.0f);
    AppendBACTCommand_ov000_02169b78(var0);
    return 1;
}
