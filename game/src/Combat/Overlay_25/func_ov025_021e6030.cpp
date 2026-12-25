#include <globaldefs.h>

enum { Enum_ov025_021e6030_12 = 0xc };

extern void* data_ov025_021ef988;

struct Struct_ov025_021e6030 {
    char unknown_0_[8];
    int unknown_8_;
};

// USA: func_ov025_021e6030
extern "C" ARM int func_ov025_021e6030(struct Struct_ov025_021e6030* arg0) {
    *(int*)((char*)*(void**)((char*)&data_ov025_021ef988 + Enum_ov025_021e6030_12) + 0x224) = arg0->unknown_8_;
    return 1;
}
