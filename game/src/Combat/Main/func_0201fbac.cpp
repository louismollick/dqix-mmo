#include <globaldefs.h>

struct Struct_0201fbac {
    unsigned char slideState_0_;    // +0
    unsigned char requestedState_1_;       // +1
    unsigned char unknown_2_;       // +2
    unsigned char unknown_3_;       // +3
    unsigned short showTime_4_;      // +4
    unsigned short unknown_6_;      // +6
    int unknown_8_;                 // +8
    int unknown_c_;                 // +0xc
    int y_10_;                // +0x10
};

// USA: ShowPartyMemberPanel_0201fbac
extern "C" ARM void ShowPartyMemberPanel_0201fbac(struct Struct_0201fbac* panel) {
    unsigned char slideState = panel->slideState_0_;
    if (slideState == 1 || slideState == 4) {
        panel->requestedState_1_ = 3;
    } else if (slideState == 2) {
        panel->y_10_ = 0x43080000;
    }
    panel->showTime_4_ = 0;
}
