#include <globaldefs.h>

struct Struct_0203c0cc;
extern "C" void ResetSpriteText_0203c0f0(struct Struct_0203c0cc* spriteText);
extern "C" void ResetPanelCommandState_ov000_0216fe9c(void* commandState);
extern "C" void SetPartyMemberPanelMember_ov000_021710ac(void* panel, int memberIndex, int isProtagonist);
extern "C" void PositionPartyMemberPanels_ov000_02174b14(void* battleUI);
extern int data_ov000_02183ff0;

struct PartyMemberPanel_ov000_02174a50 {
    char unknown_0_[0x4c];
    int memberIndex_4c_;
#if defined(jpn)
    char unknown_50_[0x488 - 0x50];
#else
    char unknown1_50_[0x448 - 0x50];
#endif
};

// USA: RemovePartyMemberPanel_ov000_02174a50
extern "C" ARM void RemovePartyMemberPanel_ov000_02174a50(void* battleUI, int memberIndex) {
    int isPartyMemberIndex = (memberIndex >= 0 && memberIndex <= 3) ? 1 : 0;
    if (!isPartyMemberIndex) {
        return;
    }
    struct PartyMemberPanel_ov000_02174a50* panels = (struct PartyMemberPanel_ov000_02174a50*)((char*)battleUI + 0x958);
    for (int i = 0; i < 4; i++) {
        signed char panelIndex = *(signed char*)((char*)battleUI + i + 0x6c);
        struct PartyMemberPanel_ov000_02174a50* panel = panels + panelIndex;
        if (memberIndex == panel->memberIndex_4c_) {
            ResetSpriteText_0203c0f0((struct Struct_0203c0cc*)((char*)panel + 0x50));
#if defined(jpn)
            enum { Enum_ov000_02174a50_104 = 0x88 };
#else
            enum { Enum_ov000_02174a50_104 = 0x68 };
#endif
            ResetSpriteText_0203c0f0((struct Struct_0203c0cc*)((char*)panel + Enum_ov000_02174a50_104));
            ResetPanelCommandState_ov000_0216fe9c((char*)panel + 0x8);
            SetPartyMemberPanelMember_ov000_021710ac(panel, -1, 0);
            data_ov000_02183ff0 -= 1;
            PositionPartyMemberPanels_ov000_02174b14(battleUI);
            if (data_ov000_02183ff0 <= 0) {
                data_ov000_02183ff0 = 1;
            }
            return;
        }
    }
}
