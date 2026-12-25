#include <globaldefs.h>

#include "Combat/ObjectStateInitialization.h"

// USA: InitGameObject_02032e58
extern "C" ARM void InitGameObject_02032e58(void *object) {
    GameObject_02032e58 *gameObject = (GameObject_02032e58*)object;

    gameObject->obj3D_0_.Initialize();
    gameObject->obj3D_0_.unknown_0_ |= 2;
    gameObject->obj3D_0_.EnableFlag(4);
    gameObject->motion_be_     = 0;
    gameObject->previousMotion_bf_     = 0;
    gameObject->animationIndex_c0_     = 0;
    gameObject->unknown_ac_     = 0;
    gameObject->targetFacing_ae_     = 0;
    gameObject->turnSpeed_b0_     = 0x324;
    gameObject->moveSpeed_b2_     = 0;
    gameObject->maxMoveSpeed_b4_     = 0x189;
    gameObject->moveAcceleration_b6_     = 0x28;
    gameObject->nodeIndex_b8_     = 0;
    gameObject->touchingMemberMask_c2_0_  = 0;
    gameObject->unknown_c1_0_  = 0;
    gameObject->battleCooldown_c3_     = 0;
    gameObject->targetMoveStep_c6_     = 0;
    gameObject->idlePose_c1_4_ = 0;
    gameObject->unknown_c2_4_ = 0;
    gameObject->shakeOffset_ba_     = 0;
    gameObject->shakeTime_bc_     = 0;
    gameObject->isOnLadder_e0_0_ = 0;
    gameObject->isInBattle_c2_5_ = 0;
    gameObject->hasNodeIndex_c2_6_ = 0;
    gameObject->unknown_c1_3_ = 0;
    gameObject->unknown_c4_0_  = 0;
    gameObject->unknown_c2_7_ = 0;
    gameObject->drawY_124_    = 0;
    gameObject->unknown_128_    = 0;
    gameObject->unknown_12c_    = 0;
    gameObject->shakeOffset_ba_     = 0x199;
    gameObject->isMovementPaused_e0_2_ = 0;
    gameObject->isAnimationPaused_e0_1_ = 0;
    func_02032fb8(&gameObject->groundAttributes_114_);
    func_02032fb8(&gameObject->wallAttributes_11c_);
    gameObject->isRemoteLeader_c1_2_ = 0;
    gameObject->isFadeOutPending_e0_3_ = 0;
    gameObject->hasMoveTarget_e0_4_ = 0;
    gameObject->isSnappingToMoveTarget_e0_5_ = 0;
    gameObject->isTurnAnimated_c5_7_ = 0;
}
