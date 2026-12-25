#include <globaldefs.h>

struct Struct_ov024_021fb460 {
    char unknown_0_[0x14];
    int unknown_14_;
};

struct Struct_ov024_021fa7ec_7 {
    char unknown_0_[0x138];
    struct Struct_ov024_021fb460* pCurrentStats_138_;
};

// USA: func_ov024_021fb460
extern "C" ARM int func_ov024_021fb460(struct Struct_ov024_021fa7ec_7* arg0) {
    return (arg0->pCurrentStats_138_->unknown_14_ & 0x10000) != 0;
}
