#include <globaldefs.h>

unsigned long long GetCurrentTimestamp(void);

struct Struct_0201fc40 {
    unsigned char slideState_0_;
    unsigned char requestedState_1_;
    unsigned char flags_2_;
    unsigned char unknown_3_;
    unsigned short showTime_4_;
    unsigned short unknown_6_;
    long long showStartTimestamp_8_;
};

// USA: ShowPartyMemberPanelForTime_0201fc40
extern "C" ARM void ShowPartyMemberPanelForTime_0201fc40(struct Struct_0201fc40* panel, int showTime) {
    if (panel->flags_2_ != 0) return;
    if (panel->slideState_0_ == 1 || panel->slideState_0_ == 4) {
        panel->requestedState_1_ = 3;
        panel->showTime_4_ = showTime;
        panel->showStartTimestamp_8_ = GetCurrentTimestamp();
        return;
    }
    if (panel->slideState_0_ == 3 || panel->slideState_0_ == 2) {
        panel->showTime_4_ = showTime;
        panel->showStartTimestamp_8_ = GetCurrentTimestamp();
    }
}
