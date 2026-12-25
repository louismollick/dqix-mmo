#include <globaldefs.h>
#include "Combat/ActorAction.h"

#if defined(jpn)
enum { Enum_020398b4_620 = 0x260 };
#else
enum { Enum_020398b4_620 = 0x26c };
#endif

// USA: SetLadderAction_020398b4
extern "C" ARM void SetLadderAction_020398b4(GameObject* object, LadderAction_02037d10* ladderAction) {
    ((LadderAction_02037d10*)((char*)object + Enum_020398b4_620))->isOnLadder_0_ = ladderAction->isOnLadder_0_;
    ((LadderAction_02037d10*)((char*)object + Enum_020398b4_620))->phase_1_ = ladderAction->phase_1_;
    ((LadderAction_02037d10*)((char*)object + Enum_020398b4_620))->unknown_2_ = ladderAction->unknown_2_;
    ((LadderAction_02037d10*)((char*)object + Enum_020398b4_620))->isEnteredAtTop_3_ = ladderAction->isEnteredAtTop_3_;
    ((LadderAction_02037d10*)((char*)object + Enum_020398b4_620))->ticksSinceSend_4_ = ladderAction->ticksSinceSend_4_;
    ((LadderAction_02037d10*)((char*)object + Enum_020398b4_620))->facing_6_ = ladderAction->facing_6_;
    ((LadderAction_02037d10*)((char*)object + Enum_020398b4_620))->bottomExitFacing_8_ = ladderAction->bottomExitFacing_8_;
    ((LadderAction_02037d10*)((char*)object + Enum_020398b4_620))->topExitFacing_a_ = ladderAction->topExitFacing_a_;
    ((LadderAction_02037d10*)((char*)object + Enum_020398b4_620))->bottomCenter_c_ = ladderAction->bottomCenter_c_;
    ((LadderAction_02037d10*)((char*)object + Enum_020398b4_620))->loweredTopCenter_18_ = ladderAction->loweredTopCenter_18_;
    ((LadderAction_02037d10*)((char*)object + Enum_020398b4_620))->fromPosition_24_ = ladderAction->fromPosition_24_;
    ((LadderAction_02037d10*)((char*)object + Enum_020398b4_620))->bottomExitPoint_30_ = ladderAction->bottomExitPoint_30_;
    ((LadderAction_02037d10*)((char*)object + Enum_020398b4_620))->topExitPoint_3c_ = ladderAction->topExitPoint_3c_;
    ((LadderAction_02037d10*)((char*)object + Enum_020398b4_620))->pausedAnimationTime_48_ = ladderAction->pausedAnimationTime_48_;
    ((LadderAction_02037d10*)((char*)object + Enum_020398b4_620))->shadowY_4c_ = ladderAction->shadowY_4c_;
    ((LadderAction_02037d10*)((char*)object + Enum_020398b4_620))->shadowAlpha_50_ = ladderAction->shadowAlpha_50_;
    ((LadderAction_02037d10*)((char*)object + Enum_020398b4_620))->isPartyOrderRebuildPending_52_ = ladderAction->isPartyOrderRebuildPending_52_;
    ((LadderAction_02037d10*)((char*)object + Enum_020398b4_620))->isClimbEnabled_53_ = ladderAction->isClimbEnabled_53_;
    ((LadderAction_02037d10*)((char*)object + Enum_020398b4_620))->lastClimbDirection_54_ = ladderAction->lastClimbDirection_54_;
    ((LadderAction_02037d10*)((char*)object + Enum_020398b4_620))->pBottomFeature_58_ = ladderAction->pBottomFeature_58_;
    ((LadderAction_02037d10*)((char*)object + Enum_020398b4_620))->pTopFeature_5c_ = ladderAction->pTopFeature_5c_;
    ((LadderAction_02037d10*)((char*)object + Enum_020398b4_620))->pZoneChangeFeature_60_ = ladderAction->pZoneChangeFeature_60_;
}
