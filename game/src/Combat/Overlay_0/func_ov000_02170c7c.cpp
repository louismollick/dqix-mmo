#include <globaldefs.h>

struct PartyMemberPanel_ov000_02170c7c {
    char unknown_0_[8];
    short maxHP_8_;
    short unknown_a_;
    short currHP_c_;
};

// USA: GetHPLevel_ov000_02170c7c
extern "C" ARM int GetHPLevel_ov000_02170c7c(struct PartyMemberPanel_ov000_02170c7c* panel) {
    int hpLevel = 0;
    short maxHP = panel->maxHP_8_;
    if (maxHP == 0) return 6;
    short currHP = panel->currHP_c_;
    float hpRatio = (float)currHP / (float)maxHP;
    if (hpRatio <= 0.0f) {
        hpLevel = 6;
    } else if (hpRatio <= 0.08f) {
        hpLevel = 5;
    } else if (hpRatio <= 0.25f) {
        hpLevel = 4;
    }
    return hpLevel;
}
