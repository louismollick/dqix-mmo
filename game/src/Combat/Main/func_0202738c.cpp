#include <globaldefs.h>

#include "Combat/ActionState.h"

#if defined(jpn)
enum { Enum_0202738c_1880 = 0x6ac };
#else
enum { Enum_0202738c_1880 = 0x758 };
#endif

// USA: SetPartyMemberPanelFlags_0202738c
extern "C" ARM void SetPartyMemberPanelFlags_0202738c(unsigned char *subScreenDisplay, int isSet, int flagBits, int memberIndex) {
    if (memberIndex < 0) {
        int i;
        for (i = 0; i < 4; i++) {
            Struct_020fdc60 *panel = &gPartyMemberPanels_020fdc60[i];
            if (isSet) {
                panel->flags_2_ = panel->flags_2_ | flagBits;
            } else {
                panel->flags_2_ = panel->flags_2_ & ~flagBits;
            }
        }
        return;
    }
    if (memberIndex >= 4) return;
    {
        int panelIndex;
        unsigned char *slotBase;
        Struct_020fdc60 *slotPanel;
        for (panelIndex = 0; panelIndex < 4; panelIndex++) {
            slotBase = subScreenDisplay + panelIndex;
            slotPanel = &gPartyMemberPanels_020fdc60[panelIndex];
            if (memberIndex == slotBase[Enum_0202738c_1880]) {
                if (isSet) {
                    slotPanel->flags_2_ = slotPanel->flags_2_ | flagBits;
                    return;
                }
                slotPanel->flags_2_ = slotPanel->flags_2_ & ~flagBits;
                return;
            }
        }
    }
}
