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

// USA: AppendBACTWaitForAnimationCommand_ov000_0216a9dc
extern "C" ARM int AppendBACTWaitForAnimationCommand_ov000_0216a9dc(char* params, int numParams) {
    char* command = (char*)gBACTParseState_ov000_02184264.pAllocator_8_->Allocate(0xc);
    *(int*)(command + 0x0) = 0;
    *(int*)(command + 0x4) = 0;
    *(int*)(command + 0x0) = 0x1a;

    int paramIndex = 1;
    int firstParamType = *(int*)params;
    if (firstParamType == 2) {
        *(unsigned char*)(command + 0x8) = 7;
        *(unsigned short*)(command + 0xa) = 0x1000;
    } else if (firstParamType == 1) {
        int selector = ((Script::Parameter*)((struct Struct_0201c1c8*)params))->ToInt();
        *(unsigned char*)(command + 0x8) = (unsigned char)selector;
        *(unsigned short*)(command + 0xa) = 0x1000;
        params += 8;
        paramIndex = 2;
    }

    if (paramIndex <= numParams) {
        int progressParamType = *(int*)params;
        if (progressParamType == 2) {
            float progressFraction = ((Script::Parameter*)((struct Struct_0201d530*)params))->ToFloat();
            *(unsigned short*)(command + 0xa) = (unsigned short)(int)(progressFraction * 4096.0f);
        } else if (progressParamType == 1) {
            int progressThousandths = ((Script::Parameter*)((struct Struct_0201c1c8*)params))->ToInt();
            float progressThousandthsFloat = (float)progressThousandths;
            *(unsigned short*)(command + 0xa) = (unsigned short)(int)((progressThousandthsFloat / 1000.0f) * 4096.0f);
        }
    }

    AppendBACTCommand_ov000_02169b78(command);
    return 1;
}
