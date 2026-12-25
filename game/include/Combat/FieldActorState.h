#pragma once

#include "Combat/ObjectStateInitialization.h"

// Shared prefix of the field actors initialized by InitFieldMonster_02076a8c and updated
// dispatcher and member-function-table ABI.
struct FieldMonster_02076a8c_2 {
    GameObject_02032e58 gameObject_0_;
    int state_130_;
    int previousState_134_;
    unsigned char moveType_138_;
    unsigned char speedLevel_139_;
    unsigned char detectionMode_13a_;
    unsigned char strongTargetReaction_13b_;
    unsigned char weakTargetReaction_13c_;
    unsigned char unknown_13d_[3];
    int unknown_140_;
    int unknown_144_;
    int unknown_148_;
    int stateTime_14c_;
    int updateCount_150_;
    int searchWaitTime_154_;
};

extern "C" void UpdateFieldMonster_02076b58(FieldMonster_02076a8c_2* monster);

struct Struct_ov017_021a1d98;
struct Struct_02078998;

// Extent initialized by InitFieldMonster_02076a8c. This does not assert the full actor size.
struct FieldMonster_02076a8c {
    FieldMonster_02076a8c_2 base_0_;
    Vector3fix targetPosition_158_;
    unsigned short targetNodeId_164_;
    unsigned short targetObjectIndex_166_;
    unsigned short encounterGroupId_168_;
    unsigned short id_16a_;
    unsigned char unknown_16c_[4];
    fix32_t alertMarkHeight_170_;
    short alertMarkRise_174_;
    unsigned short unknown_176_;
    unsigned char unknown_178_[2];
    unsigned char isAlertMarkShown_17a_;
    unsigned char hasReachedOrLostTarget_17b_;
    unsigned char unknown_17c_;
    unsigned char monsterFlags_17d_;
    unsigned char despawnVotes_17e_;
    unsigned char unknown_17f_;
    Struct_ov017_021a1d98* pMonsterData_180_;
    Struct_02078998* pFieldMonsterData_184_;
};

extern "C" void InitFieldMonster_02076a8c(FieldMonster_02076a8c* monster);
