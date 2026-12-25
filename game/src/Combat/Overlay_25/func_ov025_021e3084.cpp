#include <globaldefs.h>

struct Struct_ov025_021e3084 {
    unsigned int pAction_0_;
    unsigned int duration_4_;
    unsigned int effectTime_8_;
    unsigned int firstResultTime_c_;
    unsigned int resultInterval_10_;
    short effectId_14_;
    short reviveEffectId_16_;
    unsigned int effectPositionFlags_18_;
    short soundEffectIndex_1c_;
    short reviveSoundEffectIndex_1e_;
    unsigned int soundEffectTime_20_;
    short isCameraFocusedOnCombatant_24_;
    short displayFlags_26_;
    short effectTransformFlags_28_;
    short unknown_2a_;
    short unknown_2c_;
    short unknown_2e_;
    short unknown_30_;
    short unknown_32_;
    unsigned char scaleMode_34_;
    unsigned char offsetMode_35_;
    unsigned char unknown_36_[2];
    unsigned char isResultWaitSkipped_38_;
};

// USA: ResetResultDisplaySettings_ov025_021e3084
extern "C" ARM void ResetResultDisplaySettings_ov025_021e3084(struct Struct_ov025_021e3084* settings) {
    settings->pAction_0_ = 0;
    settings->duration_4_ = 0;
    settings->effectTime_8_ = 0;
    settings->firstResultTime_c_ = 0;
    settings->resultInterval_10_ = 0;
    settings->effectId_14_ = -1;
    settings->reviveEffectId_16_ = -1;
    settings->effectPositionFlags_18_ = 0;
    settings->soundEffectIndex_1c_ = -1;
    settings->reviveSoundEffectIndex_1e_ = -1;
    settings->soundEffectTime_20_ = 0;
    settings->isCameraFocusedOnCombatant_24_ = 0;
    settings->displayFlags_26_ = 0;
    settings->effectTransformFlags_28_ = 0;
    settings->unknown_2c_ = 0;
    settings->unknown_2a_ = 0;
    settings->unknown_32_ = 0;
    settings->unknown_30_ = 0;
    settings->unknown_2e_ = 0;
    settings->scaleMode_34_ = 0;
    settings->offsetMode_35_ = 0;
    settings->isResultWaitSkipped_38_ = 0;
}
