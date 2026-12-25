#include <globaldefs.h>

#if defined(jpn)
enum { Enum_02027288_1880 = 0x6ac };
#else
enum { Enum_02027288_1880 = 0x758 };
#endif

struct Struct_0201fbac;
extern "C" void ShowPartyMemberPanel_0201fbac(struct Struct_0201fbac* panel);

struct Struct_020fdc60_5 { char unknown_0_[0x14]; };
extern struct Struct_020fdc60_5 gPartyMemberPanels_020fdc60[4];

// USA: ShowPartyMemberPanels_02027288
extern "C" ARM void ShowPartyMemberPanels_02027288(unsigned char* subScreenDisplay, int memberIndex) {
    if (memberIndex < 0) {
        int i;
        for (i = 0; i < 4; i++) {
            ShowPartyMemberPanel_0201fbac((struct Struct_0201fbac*)&gPartyMemberPanels_020fdc60[i]);
        }
        return;
    }
    if (memberIndex >= 4) return;
    {
        int panelIndex;
        unsigned char* slotBase;
        for (panelIndex = 0; panelIndex < 4; panelIndex++) {
            slotBase = subScreenDisplay + panelIndex;
            if (memberIndex == slotBase[Enum_02027288_1880]) {
                ShowPartyMemberPanel_0201fbac((struct Struct_0201fbac*)&gPartyMemberPanels_020fdc60[panelIndex]);
                return;
            }
        }
    }
}
