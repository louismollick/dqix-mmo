#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Resource/Script.h"

struct Struct_0201c1c8;

struct Struct_ov000_02184264_24 {
    char unknown_0_[8];
    SafeAllocator* pAllocator_8_;
};
extern struct Struct_ov000_02184264_24 gBACTParseState_ov000_02184264;

struct Struct_ov000_0216c4a4 {
    int opcode_0_;
    int pNext_4_;
    unsigned short selector_8_;
    unsigned short unknown_a_;
    int unknown_c_;
};

extern "C" void AppendBACTCommand_ov000_02169b78(struct Struct_ov000_0216c4a4*);

// USA: func_ov000_0216c4a4
extern "C" ARM int func_ov000_0216c4a4(struct Struct_0201c1c8* arg0) {
    struct Struct_ov000_0216c4a4* var0 = (struct Struct_ov000_0216c4a4*)gBACTParseState_ov000_02184264.pAllocator_8_->Allocate(0x10);
    var0->opcode_0_ = 0;
    var0->pNext_4_ = 0;
    var0->opcode_0_ = 0x66;
    var0->selector_8_ = (unsigned short)((Script::Parameter*)arg0)->ToInt();
    var0->unknown_c_ = ((Script::Parameter*)((struct Struct_0201c1c8*)((char*)arg0 + 8)))->ToInt();
    AppendBACTCommand_ov000_02169b78(var0);
    return 1;
}
