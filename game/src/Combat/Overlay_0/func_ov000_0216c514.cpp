#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Resource/Script.h"

struct Struct_0201c1c8;

struct Struct_ov000_02184264_25 {
    char unknown_0_[8];
    SafeAllocator* pAllocator_8_;
};
extern struct Struct_ov000_02184264_25 gBACTParseState_ov000_02184264;

struct Struct_ov000_0216c514 {
    int opcode_0_;
    int pNext_4_;
    unsigned short selector_8_;
    unsigned short monsterId_a_;
};

extern "C" void AppendBACTCommand_ov000_02169b78(struct Struct_ov000_0216c514*);

// USA: func_ov000_0216c514
extern "C" ARM int func_ov000_0216c514(struct Struct_0201c1c8* arg0) {
    struct Struct_ov000_0216c514* var0 = (struct Struct_ov000_0216c514*)gBACTParseState_ov000_02184264.pAllocator_8_->Allocate(0xc);
    var0->opcode_0_ = 0;
    var0->pNext_4_ = 0;
    var0->opcode_0_ = 0x68;
    var0->selector_8_ = (unsigned short)((Script::Parameter*)arg0)->ToInt();
    var0->monsterId_a_ = (unsigned short)((Script::Parameter*)((struct Struct_0201c1c8*)((char*)arg0 + 8)))->ToInt();
    AppendBACTCommand_ov000_02169b78(var0);
    return 1;
}
