#include <globaldefs.h>

struct Struct_02026f08 {
    char unknown_0_[0x558];
    unsigned char isPanelShownOnStatsChange_558_;
};

// USA: SetPanelShownOnStatsChange_02026f08
extern "C" ARM void SetPanelShownOnStatsChange_02026f08(unsigned char* subScreenDisplay, int memberIndex, int isShown) {
    ((struct Struct_02026f08*)(subScreenDisplay + memberIndex))->isPanelShownOnStatsChange_558_ = isShown != 0;
}
