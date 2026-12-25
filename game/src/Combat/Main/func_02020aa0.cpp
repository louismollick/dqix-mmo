#include <globaldefs.h>

extern "C" void LoadPartyMemberColors_020dc7e8(int destination, int partyMemberIndex);
extern "C" void DrawPartyMemberPanelText_020200c0(int partyMemberIndex, void* metatile);

// USA: DrawAllPartyMemberPanelTexts_02020aa0
extern "C" ARM void DrawAllPartyMemberPanelTexts_02020aa0(void* subScreenDisplay) {
    char i;
    LoadPartyMemberColors_020dc7e8(6, -1);
    LoadPartyMemberColors_020dc7e8(7, -1);
    for (i = 0; i < 4; i++) {
        DrawPartyMemberPanelText_020200c0(i, (char*)subScreenDisplay + 0xe8);
    }
}
