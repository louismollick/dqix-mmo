#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov025_021e3c3c_12 = 0x4 };
#else
enum { Enum_ov025_021e3c3c_12 = 0xc };
#endif

extern "C" int GetBACTSkipLabel_ov025_021eb050(void* state);
extern "C" void SetBACTSkipLabel_ov025_021eb044(void* state, int label);
struct Struct_ov025_021e3c3c;
struct Struct_ov025_021ef988_7 {
    char unknown_0_[Enum_ov025_021e3c3c_12];
    Struct_ov025_021e3c3c* pBACTState_c_;
};
extern Struct_ov025_021ef988_7 data_ov025_021ef988;

struct Struct_ov025_021e3c3c_2 {
    char unknown_0_[0x8];
    unsigned short label_8_;
};

// USA: RunBACTLabelCommand_ov025_021e3c3c
extern "C" ARM int RunBACTLabelCommand_ov025_021e3c3c(struct Struct_ov025_021e3c3c_2* command) {
    Struct_ov025_021e3c3c* state = data_ov025_021ef988.pBACTState_c_;
    int skipLabel = GetBACTSkipLabel_ov025_021eb050(state);
    if (command->label_8_ == skipLabel) {
        state = data_ov025_021ef988.pBACTState_c_;
        SetBACTSkipLabel_ov025_021eb044(state, 0);
    }
    return 1;
}
