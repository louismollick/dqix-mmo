#include <globaldefs.h>

struct Struct_020fdcb0_3 {
    int currHP_0_;
    int currMP_4_;
    int maxHP_8_;
    int maxMP_c_;
    int vocation_10_;
    unsigned char level_14_;
    char unknown_15_[0x3];
    int statusFlags_18_;
    unsigned char hasStatsChanged_1c_;
    unsigned char hasLabelChanged_1d_;
};

// USA: func_0201f9b8
extern "C" ARM void func_0201f9b8(struct Struct_020fdcb0_3* arg0) {
    arg0->currHP_0_ = -1;
    arg0->currMP_4_ = -1;
    arg0->maxHP_8_ = -1;
    arg0->maxMP_c_ = -1;
    arg0->vocation_10_ = 0;
    arg0->level_14_ = 0;
    arg0->statusFlags_18_ = 0;
    arg0->hasStatsChanged_1c_ = 0;
    arg0->hasLabelChanged_1d_ = 0;
}
