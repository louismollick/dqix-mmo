#include <globaldefs.h>

// USA: SetPartyMemberPanelRedrawMask_0202006c
extern "C" ARM void SetPartyMemberPanelRedrawMask_0202006c(unsigned char* subScreenDisplay, int memberIndex) {
    int redrawMask;
    if (memberIndex < 0) redrawMask = 0xf;
    else redrawMask = 1 << memberIndex;
    subScreenDisplay[0x55e] = redrawMask;
}
