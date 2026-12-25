#include <globaldefs.h>

extern "C" void* FindPartyMemberPanel_ov000_02161318(int, int);
extern "C" int GetHPLevel_ov000_02170c7c(void*);

// USA: GetPartyMemberPanelHPLevel_ov000_02174e34
extern "C" ARM int GetPartyMemberPanelHPLevel_ov000_02174e34(int battleUI, int memberIndex) {
    void* panel = FindPartyMemberPanel_ov000_02161318(battleUI, memberIndex);
    if (!panel) return -1;
    return GetHPLevel_ov000_02170c7c(panel);
}
