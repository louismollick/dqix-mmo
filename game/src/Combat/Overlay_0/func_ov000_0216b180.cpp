#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"
#include "Resource/Script.h"

struct Struct_0201c3a4;
extern "C" void AppendBACTCommand_ov000_02169b78(void* command);

struct Struct_ov000_02184264_6 {
    char unknown_0_[0x8];
    SafeAllocator* pAllocator_8_;
};
extern struct Struct_ov000_02184264_6 gBACTParseState_ov000_02184264;

// USA: func_ov000_0216b180
extern "C" ARM int func_ov000_0216b180(struct Struct_0201c3a4* arg0, int arg1) {
    char* var0 = (char*)gBACTParseState_ov000_02184264.pAllocator_8_->Allocate(0xc);
    *(int*)(var0 + 0x0) = 0;
    *(int*)(var0 + 0x4) = 0;
    *(int*)(var0 + 0x0) = 0x2e;
    *(void**)(var0 + 0x8) = 0;

    if (arg1 <= 1) {
        char* var1 = (char*)(void*)((Script::Parameter*)arg0)->ToString();
        if (var1) {
            int var2 = strlen(var1);
            char* var3 = (char*)gBACTParseState_ov000_02184264.pAllocator_8_->Allocate(var2 + 1);
            *(void**)(var0 + 0x8) = var3;
            strcpy(var3, var1);
        }
    }

    AppendBACTCommand_ov000_02169b78(var0);
    return 1;
}
