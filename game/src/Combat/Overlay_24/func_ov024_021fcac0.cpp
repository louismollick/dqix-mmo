#include <globaldefs.h>

struct Struct_ov024_021fcac0 {
    char unknown_0_[0x18];
    int unknown_18_;
};

struct Struct_ov024_021fc754_5 {
    char unknown_0_[0x138];
    struct Struct_ov024_021fcac0* pCurrentStats_138_;
};

// USA: func_ov024_021fcac0
extern "C" ARM int func_ov024_021fcac0(struct Struct_ov024_021fc754_5* arg0) {
    return (arg0->pCurrentStats_138_->unknown_18_ & 0x400) != 0;
}
