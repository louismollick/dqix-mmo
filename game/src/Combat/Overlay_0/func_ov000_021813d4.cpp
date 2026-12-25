#include <globaldefs.h>

extern "C" void* FindPartyMemberPanel_ov000_02161318(void* battleUI, int memberIndex);
extern "C" void PositionPartyMemberPanels_ov000_02174b14(void* battleUI);

// USA: CollapsePartyMemberPanels_ov000_021813d4
extern "C" ARM void CollapsePartyMemberPanels_ov000_021813d4(void* battleUI) {
    int i;
    for (i = 0; i < 4; i++) {
        void* panel = FindPartyMemberPanel_ov000_02161318(battleUI, i);
        if (panel) {
            signed char windowStackTop = *(signed char*)((char*)panel + 0x18);
            *(unsigned char*)((char*)panel + windowStackTop + 0x10) = 0x64;
            unsigned char flags = *(unsigned char*)((char*)panel + 0x24);
            flags &= ~0x4;
            *(unsigned char*)((char*)panel + 0x24) = flags;
            PositionPartyMemberPanels_ov000_02174b14(battleUI);
        }
    }
}
