#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Resource/Script.h"

struct Struct_0201d530 { int unknown_0_; union { int unknown_0_; float unknown1_0_; } unknown_4_; };

struct Struct_0201c1c8;

struct Struct_ov000_02184264_23 {
    char unknown_0_[8];
    SafeAllocator* pAllocator_8_;
};
extern struct Struct_ov000_02184264_23 gBACTParseState_ov000_02184264;

struct Struct_ov000_0216c414 {
    int opcode_0_;
    int pNext_4_;
    unsigned short selector_8_;
    unsigned short shakeOffset_a_;
    unsigned short shakeTime_c_;
};

extern "C" void AppendBACTCommand_ov000_02169b78(struct Struct_ov000_0216c414*);

// USA: func_ov000_0216c414
extern "C" ARM int func_ov000_0216c414(struct Struct_0201c1c8* arg0) {
    struct Struct_ov000_0216c414* var0 = (struct Struct_ov000_0216c414*)gBACTParseState_ov000_02184264.pAllocator_8_->Allocate(0x10);
    var0->opcode_0_ = 0;
    var0->pNext_4_ = 0;
    var0->opcode_0_ = 0x64;
    var0->selector_8_ = (unsigned short)((Script::Parameter*)arg0)->ToInt();
    var0->shakeOffset_a_ = (unsigned short)(int)(((Script::Parameter*)((struct Struct_0201d530*)((char*)arg0 + 8)))->ToFloat() * 4096.0f);
    var0->shakeTime_c_ = (unsigned short)((Script::Parameter*)((struct Struct_0201c1c8*)((char*)arg0 + 0x10)))->ToInt();
    AppendBACTCommand_ov000_02169b78(var0);
    return 1;
}
