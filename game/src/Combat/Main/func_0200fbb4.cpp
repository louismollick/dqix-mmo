#include <globaldefs.h>

union Struct_0200fbb4 { int unknown_0_[3]; };
union Struct_0200fbb4_2 { int unknown_0_[12]; };

struct ZoneEntry_0200fba4 {
    unsigned short zoneId_0_;
    unsigned char unknown_2_, unknown_3_, unknown_4_, unknown_5_, unknown_6_, hasPosition_7_;
    unsigned char unknown_8_, unknown_9_, unknown_a_;
    signed char unknown_b_;
    unsigned char unknown_c_, unknown_d_, unknown_e_;
    unsigned char unknown_f_;
    Struct_0200fbb4 position_10_;
    short unknown_1c_, lastScriptedBattleId_1e_;
    int unknown_20_, unknown_24_, unknown_28_, battleZoneId_2c_;
    Struct_0200fbb4_2 unknown_30_;
    unsigned char unknown_60_, unknown_61_, unknown_62_, unknown_63_, unknown_64_;
    unsigned char unknown_65_, unknown_66_, unknown_67_, unknown_68_, unknown_69_;
    short unknown_6a_, ladderFeatureId_6c_;
    unsigned char loadFlags_6e_;
};

// USA: func_0200fbb4
extern "C" ARM ZoneEntry_0200fba4* func_0200fbb4(ZoneEntry_0200fba4* arg0, const ZoneEntry_0200fba4* arg1) {
    arg0->zoneId_0_ = arg1->zoneId_0_;
    arg0->unknown_2_ = arg1->unknown_2_;
    arg0->unknown_3_ = arg1->unknown_3_;
    arg0->unknown_4_ = arg1->unknown_4_;
    arg0->unknown_5_ = arg1->unknown_5_;
    arg0->unknown_6_ = arg1->unknown_6_;
    arg0->hasPosition_7_ = arg1->hasPosition_7_;
    arg0->unknown_8_ = arg1->unknown_8_;
    arg0->unknown_9_ = arg1->unknown_9_;
    arg0->unknown_a_ = arg1->unknown_a_;
    arg0->unknown_b_ = arg1->unknown_b_;
    arg0->unknown_c_ = arg1->unknown_c_;
    arg0->unknown_d_ = arg1->unknown_d_;
    arg0->unknown_e_ = arg1->unknown_e_;
    arg0->position_10_ = arg1->position_10_;
    arg0->unknown_1c_ = arg1->unknown_1c_;
    arg0->lastScriptedBattleId_1e_ = arg1->lastScriptedBattleId_1e_;
    arg0->unknown_20_ = arg1->unknown_20_;
    arg0->unknown_24_ = arg1->unknown_24_;
    arg0->unknown_28_ = arg1->unknown_28_;
    arg0->battleZoneId_2c_ = arg1->battleZoneId_2c_;
    arg0->unknown_30_ = arg1->unknown_30_;
    arg0->unknown_60_ = arg1->unknown_60_;
    arg0->unknown_61_ = arg1->unknown_61_;
    arg0->unknown_62_ = arg1->unknown_62_;
    arg0->unknown_63_ = arg1->unknown_63_;
    arg0->unknown_64_ = arg1->unknown_64_;
    arg0->unknown_65_ = arg1->unknown_65_;
    arg0->unknown_66_ = arg1->unknown_66_;
    arg0->unknown_67_ = arg1->unknown_67_;
    arg0->unknown_68_ = arg1->unknown_68_;
    arg0->unknown_69_ = arg1->unknown_69_;
    arg0->unknown_6a_ = arg1->unknown_6a_;
    arg0->ladderFeatureId_6c_ = arg1->ladderFeatureId_6c_;
    arg0->loadFlags_6e_ = arg1->loadFlags_6e_;
    return arg0;
}
