#include <globaldefs.h>

struct Struct_ov025_021ebb24 {
    unsigned int pAction_0_;
    unsigned char entryIndex_4_0_ : 6;
    unsigned char entryKind_4_6_ : 2;
    unsigned char shownListOrder_5_;
    unsigned char flags_6_;
    unsigned char unknown_7_;
    unsigned int elapsedTime_8_;
    unsigned int duration_c_;
    unsigned int effectTime_10_;
    unsigned int firstResultTime_14_;
    unsigned int resultInterval_18_;
    unsigned int unknown_1c_;
    short effectId_20_;
    short soundEffectIndex_22_;
    unsigned int soundEffectTime_24_;
    unsigned int effectPositionFlags_28_;
    short effectTransformFlags_2c_;
    short unknown_2e_;
    short unknown_30_;
    short unknown_32_;
    unsigned char unknown_34_[4];
    unsigned char scaleMode_38_;
    unsigned char unknown_39_;
    unsigned char shownResultCount_3a_;
    unsigned char unknown_3b_;
    short resultElapsedTime_3c_;
};

// USA: func_ov025_021ebb24
extern "C" ARM void func_ov025_021ebb24(struct Struct_ov025_021ebb24* arg0) {
    arg0->pAction_0_ = 0;
    arg0->entryIndex_4_0_ = 0;
    arg0->entryKind_4_6_ = 0;
    arg0->shownListOrder_5_ = 0;
    arg0->elapsedTime_8_ = 0;
    arg0->duration_c_ = 0;
    arg0->effectTime_10_ = 0;
    arg0->firstResultTime_14_ = 0;
    arg0->resultInterval_18_ = 0;
    arg0->unknown_1c_ = 0;
    arg0->effectId_20_ = -1;
    arg0->soundEffectIndex_22_ = -1;
    arg0->soundEffectTime_24_ = 0;
    arg0->flags_6_ = 0;
    arg0->effectPositionFlags_28_ = 0;
    arg0->effectTransformFlags_2c_ = 0;
    arg0->unknown_30_ = 0;
    arg0->unknown_2e_ = 0;
    arg0->scaleMode_38_ = 0;
    arg0->shownResultCount_3a_ = 0;
    arg0->resultElapsedTime_3c_ = 0;
}
