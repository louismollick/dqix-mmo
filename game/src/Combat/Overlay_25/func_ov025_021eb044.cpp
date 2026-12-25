#include <globaldefs.h>

struct Struct_ov025_021eb044 {
    char unknown_0_[0x57c];
    unsigned short skipLabel_57c_;
};

// USA: SetBACTSkipLabel_ov025_021eb044
extern "C" ARM void SetBACTSkipLabel_ov025_021eb044(Struct_ov025_021eb044* state, int label) {
    state->skipLabel_57c_ = label;
}
