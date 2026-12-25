#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Resource/Script.h"

struct Struct_0201c1c8;

struct Struct_ov000_02184264_26 {
    char unknown_0_[8];
    SafeAllocator* pAllocator_8_;
};
extern struct Struct_ov000_02184264_26 gBACTParseState_ov000_02184264;

struct Struct_ov000_0216c624 {
    int opcode_0_;
    int pNext_4_;
    unsigned char volume_8_;
    char unknown_9_;
    unsigned short fadeDuration_a_;
};

extern "C" void AppendBACTCommand_ov000_02169b78(struct Struct_ov000_0216c624*);

// USA: func_ov000_0216c624
extern "C" ARM int func_ov000_0216c624(struct Struct_0201c1c8* arg0) {
    struct Struct_ov000_0216c624* var0 = (struct Struct_ov000_0216c624*)gBACTParseState_ov000_02184264.pAllocator_8_->Allocate(0xc);
    var0->opcode_0_ = 0;
    var0->pNext_4_ = 0;
    var0->opcode_0_ = 0x6c;
    var0->volume_8_ = (unsigned char)((Script::Parameter*)arg0)->ToInt();
    var0->fadeDuration_a_ = (unsigned short)((Script::Parameter*)((struct Struct_0201c1c8*)((char*)arg0 + 8)))->ToInt();
    AppendBACTCommand_ov000_02169b78(var0);
    return 1;
}
