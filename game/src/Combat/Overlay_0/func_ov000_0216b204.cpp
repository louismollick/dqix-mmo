#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Resource/Script.h"

struct Struct_0201c1c8;

struct Struct_ov000_02184264_13 {
    char unknown_0_[8];
    SafeAllocator* pAllocator_8_;
};
extern struct Struct_ov000_02184264_13 gBACTParseState_ov000_02184264;

struct Struct_ov000_0216b204 {
    int opcode_0_;
    int pNext_4_;
    unsigned char selector_8_;
    unsigned char alpha_9_;
    unsigned short duration_a_;
};

extern "C" void AppendBACTCommand_ov000_02169b78(struct Struct_ov000_0216b204*);

// USA: func_ov000_0216b204
extern "C" ARM int func_ov000_0216b204(struct Struct_0201c1c8* arg0) {
    struct Struct_ov000_0216b204* var0 = (struct Struct_ov000_0216b204*)gBACTParseState_ov000_02184264.pAllocator_8_->Allocate(0xc);
    var0->opcode_0_ = 0;
    var0->pNext_4_ = 0;
    var0->opcode_0_ = 0x2f;
    var0->selector_8_ = (unsigned char)((Script::Parameter*)arg0)->ToInt();
    var0->alpha_9_ = (unsigned char)((Script::Parameter*)((struct Struct_0201c1c8*)((char*)arg0 + 8)))->ToInt();
    var0->duration_a_ = (unsigned short)((Script::Parameter*)((struct Struct_0201c1c8*)((char*)arg0 + 0x10)))->ToInt();
    AppendBACTCommand_ov000_02169b78(var0);
    return 1;
}
