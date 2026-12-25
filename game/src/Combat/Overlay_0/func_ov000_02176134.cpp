#include <globaldefs.h>

struct Struct_ov000_02176134 { char unknown_0_[0xc]; short currHP_c_; };

extern "C" void SendPartyMemberPanelStats_ov000_0217616c(struct Struct_ov000_02176134*);

// USA: SetPartyMemberPanelHP_ov000_02176134
extern "C" ARM void SetPartyMemberPanelHP_ov000_02176134(struct Struct_ov000_02176134* panel, short hp) {
    if (hp == panel->currHP_c_) return;
    panel->currHP_c_ = hp;
    SendPartyMemberPanelStats_ov000_0217616c(panel);
}
