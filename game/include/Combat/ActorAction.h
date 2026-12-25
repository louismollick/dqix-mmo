#pragma once

#include "World/ZoneFeatures.h"

class GameObject;

struct Struct_02038598 {
    unsigned char isOnLadder_0_0_ : 1;
    unsigned char unknown_0_1_ : 7;
};

struct LadderAction_02037d10 {
    unsigned char isOnLadder_0_;
    unsigned char phase_1_;
    unsigned char unknown_2_;
    unsigned char isEnteredAtTop_3_;
    unsigned short ticksSinceSend_4_;
    short facing_6_;
    short bottomExitFacing_8_;
    short topExitFacing_a_;
    Struct_02014900 bottomCenter_c_;
    Struct_02014900 loweredTopCenter_18_;
    Struct_02014900 fromPosition_24_;
    Struct_02014900 bottomExitPoint_30_;
    Struct_02014900 topExitPoint_3c_;
    int pausedAnimationTime_48_;
    int shadowY_4c_;
    short shadowAlpha_50_;
    unsigned char isPartyOrderRebuildPending_52_;
    unsigned char isClimbEnabled_53_;
    unsigned char lastClimbDirection_54_;
    Struct_020134e0::Struct_02018300* pBottomFeature_58_;
    Struct_020134e0::Struct_02018300* pTopFeature_5c_;
    Struct_020134e0::Struct_02018300* pZoneChangeFeature_60_;
};

extern "C" void ResetLadderAction_02038508(LadderAction_02037d10* ladderAction);
extern "C" LadderAction_02037d10* GetLadderAction_020399a8(void* object);
extern "C" void SetLadderAction_020398b4(GameObject* object, LadderAction_02037d10* ladderAction);
extern "C" void QueueLadderActionPacket_ov017_021d3f00(LadderAction_02037d10* ladderAction, unsigned char climbDirection, unsigned char arg2);
