#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Resource/Script.h"

struct Struct_0201c1c8;
struct Struct_0201d530;
extern "C" void AppendBACTCommand_ov000_02169b78(void* command);

struct Struct_ov000_02184264_6 {
    char unknown_0_[0x8];
    SafeAllocator* pAllocator_8_;
};
extern struct Struct_ov000_02184264_6 gBACTParseState_ov000_02184264;

// USA: func_ov000_0216b088
extern "C" ARM int func_ov000_0216b088(char* arg0, int arg1) {
    char* var0 = (char*)gBACTParseState_ov000_02184264.pAllocator_8_->Allocate(0x10);
    *(int*)(var0 + 0x0) = 0;
    *(int*)(var0 + 0x4) = 0;
    *(int*)(var0 + 0x0) = 0x2b;

    int var1 = ((Script::Parameter*)((struct Struct_0201c1c8*)arg0))->ToInt();
    *(unsigned char*)(var0 + 0x8) = (unsigned char)var1;
    int var2 = ((Script::Parameter*)((struct Struct_0201c1c8*)(arg0 + 8)))->ToInt();
    *(unsigned char*)(var0 + 0x9) = (unsigned char)var2;

    if (arg1 >= 3) {
        float var3 = ((Script::Parameter*)((struct Struct_0201d530*)(arg0 + 0x10)))->ToFloat();
        *(int*)(var0 + 0xc) = (int)(var3 * 4096.0f);
    }

    AppendBACTCommand_ov000_02169b78(var0);
    return 1;
}
