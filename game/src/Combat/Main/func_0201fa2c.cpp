#include <globaldefs.h>

unsigned long long GetCurrentTimestamp(void);
extern "C" unsigned long long _ll_udiv(unsigned long long arg0, unsigned int arg1, unsigned int arg2);

struct Struct_020fdc60_4 {
    unsigned char slideState_0_;
    unsigned char requestedState_1_;
    unsigned char flags_2_;
    unsigned char unknown_3_;
    unsigned short showTime_4_;
    unsigned short unknown_6_;
    unsigned long long showStartTimestamp_8_;
    float y_10_;
};

// USA: UpdatePartyMemberPanelSlide_0201fa2c
extern "C" ARM void UpdatePartyMemberPanelSlide_0201fa2c(Struct_020fdc60_4* panel, unsigned int deltaTime) {
    if (panel->slideState_0_ == 1) {
        if (panel->requestedState_1_ == 3) {
            panel->slideState_0_ = 3;
            panel->requestedState_1_ = 0;
            return;
        } else {
            panel->y_10_ = 176.0f;
            panel->requestedState_1_ = 0;
            return;
        }
    }
    if (panel->slideState_0_ == 2) {
        if (panel->flags_2_ != 0) return;
        if (panel->showTime_4_ != 0) {
            unsigned long long elapsedTicks = GetCurrentTimestamp() - panel->showStartTimestamp_8_;
            unsigned long long elapsedTime = _ll_udiv(elapsedTicks << 6, 0x82ea, 0);
            if (elapsedTime >= panel->showTime_4_) panel->requestedState_1_ = 4;
        }
        if (panel->requestedState_1_ == 4) {
            panel->slideState_0_ = 4;
            panel->requestedState_1_ = 4;
            panel->showTime_4_ = 0;
        }
        panel->y_10_ = 136.0f;
        return;
    }
    if (panel->slideState_0_ == 3) {
        panel->y_10_ = panel->y_10_ - 6.0f * ((float)deltaTime / 33.333332f);
        if (panel->y_10_ < 136.0f) {
            panel->y_10_ = 136.0f;
            panel->slideState_0_ = 2;
        }
        return;
    }
    if (panel->slideState_0_ != 4) return;
    panel->y_10_ = panel->y_10_ + 6.0f * ((float)deltaTime / 33.333332f);
    if (176.0f < panel->y_10_) {
        panel->y_10_ = 176.0f;
        panel->slideState_0_ = 1;
    }
}
