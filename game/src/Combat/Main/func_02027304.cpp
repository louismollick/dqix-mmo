#include <globaldefs.h>

#if defined(jpn)
enum { Enum_02027304_1880 = 0x6ac };
#else
enum { Enum_02027304_1880 = 0x758 };
#endif

#include "Combat/ActionState.h"

// USA: HidePartyMemberPanels_02027304
extern "C" ARM void HidePartyMemberPanels_02027304(unsigned char *subScreenDisplay, int memberIndex) {
    if (memberIndex < 0) {
        int i;
        for (i = 0; i < 4; i++) {
            HidePartyMemberPanel_0201fbe0(&gPartyMemberPanels_020fdc60[i], 0);
        }
        return;
    }
    if (memberIndex >= 4) return;
    {
        int panelIndex;
        unsigned char *slotBase;
        for (panelIndex = 0; panelIndex < 4; panelIndex++) {
            slotBase = subScreenDisplay + panelIndex;
            if (memberIndex == slotBase[Enum_02027304_1880]) {
                HidePartyMemberPanel_0201fbe0(&gPartyMemberPanels_020fdc60[panelIndex], 0);
                return;
            }
        }
    }
}
