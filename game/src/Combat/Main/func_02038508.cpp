#include <globaldefs.h>
#include "Combat/ActorAction.h"

// USA: ResetLadderAction_02038508
extern "C" ARM void ResetLadderAction_02038508(struct LadderAction_02037d10* ladderAction) {
    ladderAction->isOnLadder_0_ = 0;
    ladderAction->phase_1_ = 0;
    ladderAction->unknown_2_ = 0;
    ladderAction->isEnteredAtTop_3_ = 0;
    ladderAction->ticksSinceSend_4_ = 0;
    ladderAction->facing_6_ = 0;
    ladderAction->bottomExitFacing_8_ = 0;
    ladderAction->topExitFacing_a_ = 0;
    ladderAction->pausedAnimationTime_48_ = 0;
    ladderAction->shadowY_4c_ = 0;
    ladderAction->shadowAlpha_50_ = 0;
    ladderAction->isPartyOrderRebuildPending_52_ = 0;
    ladderAction->isClimbEnabled_53_ = 1;
    ladderAction->lastClimbDirection_54_ = 0x64;
    ladderAction->pBottomFeature_58_ = 0;
    ladderAction->pTopFeature_5c_ = 0;
    ladderAction->pZoneChangeFeature_60_ = 0;
    ladderAction->bottomCenter_c_.unknown_0_[0] = 0; ladderAction->bottomCenter_c_.unknown_0_[1] = 0; ladderAction->bottomCenter_c_.unknown_0_[2] = 0;
    ladderAction->loweredTopCenter_18_.unknown_0_[0] = 0; ladderAction->loweredTopCenter_18_.unknown_0_[1] = 0; ladderAction->loweredTopCenter_18_.unknown_0_[2] = 0;
    ladderAction->fromPosition_24_.unknown_0_[0] = 0; ladderAction->fromPosition_24_.unknown_0_[1] = 0; ladderAction->fromPosition_24_.unknown_0_[2] = 0;
    ladderAction->bottomExitPoint_30_.unknown_0_[0] = 0; ladderAction->bottomExitPoint_30_.unknown_0_[1] = 0; ladderAction->bottomExitPoint_30_.unknown_0_[2] = 0;
    ladderAction->topExitPoint_3c_.unknown_0_[0] = 0; ladderAction->topExitPoint_3c_.unknown_0_[1] = 0; ladderAction->topExitPoint_3c_.unknown_0_[2] = 0;
}
