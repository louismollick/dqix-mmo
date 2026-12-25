#include <globaldefs.h>

#include "Combat/FieldActorState.h"

// USA: InitFieldMonster_02076a8c
extern "C" ARM void InitFieldMonster_02076a8c(FieldMonster_02076a8c* monster) {
    InitGameObject_02032e58(&monster->base_0_.gameObject_0_);

    monster->base_0_.gameObject_0_.obj3D_0_.unknown_0_ |= 0x20;
    monster->base_0_.gameObject_0_.maxMoveSpeed_b4_ = 0x1c2;
    monster->base_0_.state_130_ = 1;
    monster->base_0_.previousState_134_ = 1;
    monster->base_0_.moveType_138_ = 1;
    monster->base_0_.speedLevel_139_ = 2;
    monster->base_0_.detectionMode_13a_ = 1;
    monster->base_0_.strongTargetReaction_13b_ = 3;
    monster->base_0_.weakTargetReaction_13c_ = 1;
    monster->base_0_.unknown_140_ = 0x1e;
    monster->base_0_.unknown_144_ = 5;
    monster->base_0_.unknown_148_ = 0x1000;
    monster->base_0_.stateTime_14c_ = 0;
    monster->base_0_.updateCount_150_ = 0;
    monster->base_0_.searchWaitTime_154_ = 0;
    monster->targetNodeId_164_ = 0;
    monster->targetObjectIndex_166_ = 0;
    monster->encounterGroupId_168_ = 0;
    monster->monsterFlags_17d_ = 0;
    monster->alertMarkHeight_170_ = 0;
    monster->alertMarkRise_174_ = 0;
    monster->unknown_176_ = 0;
    monster->isAlertMarkShown_17a_ = 0;
    monster->hasReachedOrLostTarget_17b_ = 0;
    monster->unknown_17c_ = 0;
    monster->pMonsterData_180_ = 0;
    monster->pFieldMonsterData_184_ = 0;
    monster->id_16a_ = 0;
    monster->despawnVotes_17e_ = 0;
    monster->targetPosition_158_.x = 0;
    monster->targetPosition_158_.y = 0;
    monster->targetPosition_158_.z = 0;

    monster->base_0_.gameObject_0_.obj3D_0_.DisableFlag(0x80);
}
