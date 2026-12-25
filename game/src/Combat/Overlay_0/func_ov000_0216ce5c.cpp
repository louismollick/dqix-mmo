#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Resource/Script.h"

struct Struct_0201d530 { int unknown_0_; union { int unknown_0_; float unknown1_0_; } unknown_4_; };

struct Struct_0201c1c8;

struct Struct_ov000_02184264_33 {
    char unknown_0_[8];
    SafeAllocator* pAllocator_8_;
};
extern struct Struct_ov000_02184264_33 gBACTParseState_ov000_02184264;

struct Struct_ov000_0216ce5c {
    int opcode_0_;
    int unknown_4_;
    unsigned short panAngleOrSpeed_8_;
    unsigned short panUpdateCount_a_;
};

extern "C" void AppendBACTCommand_ov000_02169b78(struct Struct_ov000_0216ce5c*);

// USA: func_ov000_0216ce5c
extern "C" ARM int func_ov000_0216ce5c(struct Struct_0201d530* arg0) {
    struct Struct_ov000_0216ce5c* var0 = (struct Struct_ov000_0216ce5c*)gBACTParseState_ov000_02184264.pAllocator_8_->Allocate(0xc);
    var0->opcode_0_ = 0x7f;
    var0->panAngleOrSpeed_8_ = (unsigned short)(int)(((Script::Parameter*)arg0)->ToFloat() * 4096.0f);
    var0->panUpdateCount_a_ = (unsigned short)((Script::Parameter*)((struct Struct_0201c1c8*)((char*)arg0 + 8)))->ToInt();
    AppendBACTCommand_ov000_02169b78(var0);
    return 1;
}
