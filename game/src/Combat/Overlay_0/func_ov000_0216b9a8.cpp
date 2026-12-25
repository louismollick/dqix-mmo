#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Resource/Script.h"

struct Struct_0201c1c8;

struct Struct_ov000_02184264_16 {
    char unknown_0_[8];
    SafeAllocator* pAllocator_8_;
};
extern struct Struct_ov000_02184264_16 gBACTParseState_ov000_02184264;

struct Struct_ov000_0216b9a8 {
    int opcode_0_;
    int pNext_4_;
    short effectId_8_;
};

extern "C" void AppendBACTCommand_ov000_02169b78(struct Struct_ov000_0216b9a8*);

// USA: func_ov000_0216b9a8
extern "C" ARM int func_ov000_0216b9a8(struct Struct_0201c1c8* arg0) {
    int var0 = ((Script::Parameter*)arg0)->ToInt();
    if (var0 < 0) return 1;
    struct Struct_ov000_0216b9a8* var1 = (struct Struct_ov000_0216b9a8*)gBACTParseState_ov000_02184264.pAllocator_8_->Allocate(0xc);
    if (var1 == NULL) return 0;
    var1->opcode_0_ = 0;
    var1->pNext_4_ = 0;
    var1->opcode_0_ = 0x42;
    var1->effectId_8_ = (short)var0;
    AppendBACTCommand_ov000_02169b78(var1);
    return 1;
}
