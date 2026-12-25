#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov025_021e628c_12 = 0x4 };
#else
enum { Enum_ov025_021e628c_12 = 0xc };
#endif

extern void* data_ov025_021ef988;

struct Struct_ov025_021e628c {
    char unknown_0_[8];
    int firstResultTime_8_;
};

// USA: RunBACTSetFirstResultTimeCommand_ov025_021e628c
extern "C" ARM int RunBACTSetFirstResultTimeCommand_ov025_021e628c(struct Struct_ov025_021e628c* command) {
    *(int*)((char*)*(void**)((char*)&data_ov025_021ef988 + Enum_ov025_021e628c_12) + 0x54c) = command->firstResultTime_8_;
    return 1;
}
