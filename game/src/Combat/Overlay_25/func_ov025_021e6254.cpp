#include <globaldefs.h>

enum { Enum_ov025_021e6254_12 = 0xc };

extern void* data_ov025_021ef988;

struct Struct_ov025_021e6254 {
    char unknown_0_[8];
    int duration_8_;
};

// USA: RunBACTSetResultDisplayDurationCommand_ov025_021e6254
extern "C" ARM int RunBACTSetResultDisplayDurationCommand_ov025_021e6254(struct Struct_ov025_021e6254* command) {
    *(int*)((char*)*(void**)((char*)&data_ov025_021ef988 + Enum_ov025_021e6254_12) + 0x544) = command->duration_8_;
    return 1;
}
