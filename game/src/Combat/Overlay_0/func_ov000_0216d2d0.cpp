#include <globaldefs.h>
#include "std_library_functions.h"

struct Struct_ov000_0216d2d0 {
    char unknown_0_[0x21c];
    int pBattle_21c_;
    unsigned char shotMode_220_;
    unsigned char isNextFadeInstant_221_;
    char unknown_222_[2];
    int anchorObjectIndex_224_;
    int partyLineupWidth_228_;
    int partyLineupHeight_22c_;
    int enemyLineupWidth_230_;
    int enemyLineupHeight_234_;
    int yawSpeed_238_;
    int distancePerUpdate_23c_;
    int lineupEyeX_240_;
    int lineupEyeY_244_;
    int lineupEyeZ_248_;
    int lineupTargetX_24c_;
    int lineupTargetY_250_;
    int lineupTargetZ_254_;
    int minEyeHeight_258_;
    int shotsSinceRandomOrbit_25c_;
    unsigned char unknown_260_[4];
    unsigned char unknown_264_[0x14];
    char unknown_278_[0x278 - 0x278];
    unsigned char isCombatantFadeEnabled_278_;
    char unknown_279_[3];
    int pAction_27c_;
};

struct Struct_0204a120_2;
extern "C" void InitKeyControlledCamera_020a2cf0(Struct_0204a120_2*);
extern "C" void SetCameraClassFlags_0202e08c(unsigned int*, unsigned int);

// USA: func_ov000_0216d2d0
extern "C" ARM void func_ov000_0216d2d0(struct Struct_ov000_0216d2d0* arg0) {
    InitKeyControlledCamera_020a2cf0((Struct_0204a120_2*)arg0);
    SetCameraClassFlags_0202e08c((unsigned int*)arg0, 8);
    arg0->pBattle_21c_ = 0;
    arg0->shotMode_220_ = 0;
    arg0->isNextFadeInstant_221_ = 0;
    arg0->anchorObjectIndex_224_ = -1;
    arg0->partyLineupWidth_228_ = 0x1000;
    arg0->partyLineupHeight_22c_ = 0x1000;
    arg0->enemyLineupWidth_230_ = 0x1000;
    arg0->enemyLineupHeight_234_ = 0x1000;
    arg0->yawSpeed_238_ = 0;
    arg0->distancePerUpdate_23c_ = 0;
    arg0->lineupEyeX_240_ = 0;
    arg0->lineupEyeY_244_ = 0;
    arg0->lineupEyeZ_248_ = 0;
    arg0->lineupTargetX_24c_ = 0;
    arg0->lineupTargetY_250_ = 0;
    arg0->lineupTargetZ_254_ = 0;
    arg0->shotsSinceRandomOrbit_25c_ = 0;
    arg0->minEyeHeight_258_ = 0;
    memset(arg0->unknown_260_, 0, 4);
    memset(arg0->unknown_264_, 0, 0x14);
    arg0->isCombatantFadeEnabled_278_ = 0;
    arg0->pAction_27c_ = 0;
}
