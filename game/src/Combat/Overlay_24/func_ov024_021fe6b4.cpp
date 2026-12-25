#include <globaldefs.h>

struct Struct_ov024_021fd1bc {
    char unknown_0_[0x3c];
    int statusOption_3c_;
};

// USA: SetStatusTacticOption_ov024_021fe6b4
extern "C" ARM void SetStatusTacticOption_ov024_021fe6b4(struct Struct_ov024_021fd1bc* tacticAI, int statusOption) {
    tacticAI->statusOption_3c_ = statusOption;
    *((unsigned char*)tacticAI + 0x40) = *((unsigned char*)tacticAI + statusOption + 0x10);
}
