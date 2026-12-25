#include <globaldefs.h>

struct Struct_020a3578 {
    short unknown_0_;
    short battleZoneId_2_;
    signed char unknown_4_;
    signed char timeOfDayIndex_5_;
    short unknown_6_;
    short fieldMonsterId_8_;
    short monsterIndex_a_;
    int scriptedBattleId_c_;
    char unknown_10_[0x24 - 0x10];
    signed char unknown_24_;
    signed char isLegacyMapBoss_25_;
    char unknown_26_[0x2a - 0x26];
    signed char ownerObjectIndex_2a_;
    char unknown_2b_;
    int unknown_2c_;
    int unknown_30_;
    signed char battleMemberMask_34_;
    signed char surpriseSide_35_;
};

// USA: func_020a3578
extern "C" ARM void func_020a3578(struct Struct_020a3578* arg0) {
    arg0->unknown_0_ = 0;
    arg0->unknown_6_ = 0;
    arg0->fieldMonsterId_8_ = 0;
    arg0->monsterIndex_a_ = 0;
    arg0->ownerObjectIndex_2a_ = -1;
    arg0->unknown_2c_ = 0;
    arg0->unknown_30_ = 0;
    arg0->battleMemberMask_34_ = 0;
    arg0->scriptedBattleId_c_ = -1;
    arg0->unknown_4_ = 0;
    arg0->battleZoneId_2_ = 0x75a4;
    arg0->unknown_24_ = 0;
    arg0->isLegacyMapBoss_25_ = 0;
    arg0->surpriseSide_35_ = 0;
    arg0->timeOfDayIndex_5_ = 2;
}
