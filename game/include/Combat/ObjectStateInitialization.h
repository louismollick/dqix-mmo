#pragma once

#include "World/Object3D.h"

struct Struct_02032fb8 {
    unsigned short unknown_0_;
    unsigned short unknown_2_;
    unsigned short unknown_4_;
    unsigned short unknown_6_;
};

struct GameObject_02032e58 {
    Object3D obj3D_0_;
    unsigned short unknown_ac_;
    unsigned short targetFacing_ae_;
    unsigned short turnSpeed_b0_;
    unsigned short moveSpeed_b2_;
    unsigned short maxMoveSpeed_b4_;
    unsigned short moveAcceleration_b6_;
    unsigned short nodeIndex_b8_;
    unsigned short shakeOffset_ba_;
    unsigned short shakeTime_bc_;
    unsigned char motion_be_;
    unsigned char previousMotion_bf_;
    unsigned char animationIndex_c0_;
    unsigned char unknown_c1_0_ : 2;
    unsigned char isRemoteLeader_c1_2_ : 1;
    unsigned char unknown_c1_3_ : 1;
    unsigned char idlePose_c1_4_ : 4;
    unsigned char touchingMemberMask_c2_0_ : 4;
    unsigned char unknown_c2_4_ : 1;
    unsigned char isInBattle_c2_5_ : 1;
    unsigned char hasNodeIndex_c2_6_ : 1;
    unsigned char unknown_c2_7_ : 1;
    unsigned char battleCooldown_c3_;
    unsigned short unknown_c4_0_ : 15;
    unsigned short isTurnAnimated_c5_7_ : 1;
    unsigned short targetMoveStep_c6_;
    unsigned char unknown_c8_[0x18];
    unsigned char isOnLadder_e0_0_ : 1;
    unsigned char isAnimationPaused_e0_1_ : 1;
    unsigned char isMovementPaused_e0_2_ : 1;
    unsigned char isFadeOutPending_e0_3_ : 1;
    unsigned char hasMoveTarget_e0_4_ : 1;
    unsigned char isSnappingToMoveTarget_e0_5_ : 1;
    unsigned char unknown_e0_6_ : 1;
    unsigned char unknown_e0_7_ : 1;
    unsigned char unknown_e1_[0x33];
    Struct_02032fb8 groundAttributes_114_;
    Struct_02032fb8 wallAttributes_11c_;
    unsigned int drawY_124_;
    unsigned int unknown_128_;
    unsigned short unknown_12c_;
};


extern "C" void func_02032fb8(Struct_02032fb8 *arg0);
extern "C" void InitGameObject_02032e58(void *object);
