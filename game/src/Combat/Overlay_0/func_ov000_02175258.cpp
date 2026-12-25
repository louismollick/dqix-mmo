#include <globaldefs.h>

extern "C" void PositionPartyMemberPanels_ov000_02174b14(void* battleUI);

struct PartyMemberPanel_ov000_02175258 {
    char unknown_0_[0x18];
    signed char windowStackTop_18_;
    char unknown_19_[0x24 - 0x19];
    unsigned char flags_24_;
    char unknown_25_[0x4c - 0x25];
    int memberIndex_4c_;
#if defined(jpn)
    char unknown_50_[0x488 - 0x50];
#else
    char unknown1_50_[0x448 - 0x50];
#endif
};

static inline int inline_ov000_02175258(PartyMemberPanel_ov000_02175258* arg0) { return (arg0->flags_24_ & 4) != 0; }

// USA: ExpandSelectedMemberPanel_ov000_02175258
extern "C" ARM void ExpandSelectedMemberPanel_ov000_02175258(char* battleUI) {
    for (int i = 0; i < 4; i++) {
        struct PartyMemberPanel_ov000_02175258* panels = (struct PartyMemberPanel_ov000_02175258*)(battleUI + 0x958);
        signed char panelIndex = *(signed char*)(battleUI + i + 0x6c);
        struct PartyMemberPanel_ov000_02175258* panel = panels + panelIndex;
        panel->flags_24_ = panel->flags_24_ & ~4;
        PositionPartyMemberPanels_ov000_02174b14(battleUI);
    }

    struct PartyMemberPanel_ov000_02175258* panels = (struct PartyMemberPanel_ov000_02175258*)(battleUI + 0x958);
    for (int i = 0; i < 4; i++) {
        signed char panelIndex = *(signed char*)(battleUI + i + 0x6c);
        struct PartyMemberPanel_ov000_02175258* panel = panels + panelIndex;
        if (*(int*)(battleUI + 0x17c) != panel->memberIndex_4c_) continue;

        int isExpanded = inline_ov000_02175258(panel);
        signed char windowStackTop = panel->windowStackTop_18_;
        signed char windowId = *(signed char*)((char*)panel + windowStackTop + 0x10);
        if (windowId >= 0x64) {
            if (isExpanded == 0) return;
            panel->flags_24_ &= ~4;
            PositionPartyMemberPanels_ov000_02174b14(battleUI);
            return;
        } else {
            if (isExpanded != 0) return;
            panel->flags_24_ |= 4;
            PositionPartyMemberPanels_ov000_02174b14(battleUI);
            return;
        }
    }
}
