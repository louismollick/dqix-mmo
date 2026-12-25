#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov025_021e7450_12 = 0x4 };
#else
enum { Enum_ov025_021e7450_12 = 0xc };
#endif

struct Struct_ov025_021e7450 {
    char unknown_0_[0x26];
    unsigned short displayFlags_26_;
};

struct Struct_ov025_021e7450_2 {
    char unknown_0_[0x540];
    struct Struct_ov025_021e7450 unknown_540_;

    struct Struct_ov025_021e7450* inline_ov025_021e7450() { return &unknown_540_; }
};

struct Struct_ov025_021ef988_28 {
    char unknown_0_[Enum_ov025_021e7450_12];
    struct Struct_ov025_021e7450_2* pBACTState_c_;
};
extern struct Struct_ov025_021ef988_28 data_ov025_021ef988;

// USA: RunBACTSetResultDisplayFlagsCommand_ov025_021e7450
extern "C" ARM int RunBACTSetResultDisplayFlagsCommand_ov025_021e7450(void* command) {
    data_ov025_021ef988.pBACTState_c_->inline_ov025_021e7450()->displayFlags_26_ = *(unsigned short*)((char*)command + 8);
    return 1;
}
