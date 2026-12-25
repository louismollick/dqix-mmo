#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_02039df4 { char unknown_0_[0x6]; unsigned short unknown_6_; };

struct ActiveZone_020fdd44;
extern "C" struct ActiveZone_020fdd44* GetActiveZones_02027ca4(void);
extern "C" struct ActiveZone_020fdd44* FindActiveZone_02028bd0(struct ActiveZone_020fdd44* zones, int zoneId);

extern "C" void* func_0202ae18(void);

struct LocalWireless_0202c508 { int state_0_; };
extern "C" int IsNotLocalWirelessGuest_0202c508(struct LocalWireless_0202c508* wireless);

struct Struct_02076df4;
extern "C" unsigned short FindFieldMonsterNearestNodeId_02079040(struct Struct_02076df4* monster, unsigned char* isNodeOccupied);

extern "C" unsigned short func_02078e60(void* arg0, char* arg1);

extern "C" int SetFieldMonsterState_02076ccc(void*, int);

struct Struct_02076df4_2 {
    char unknown_0_[0x134];
    int previousState_134_;
    unsigned char moveType_138_;
    char unknown_139_[0x13];
    unsigned int stateTime_14c_;
    char unknown_150_[0x14];
    unsigned short targetNodeId_164_;
    unsigned short targetObjectIndex_166_;
    char unknown_168_[0x13];
    unsigned char hasReachedOrLostTarget_17b_;
    unsigned char isStoppedByWall_17c_;
    unsigned char monsterFlags_17d_;
};

// USA: UpdateFieldMonsterIdleState_02076df4
extern "C" ARM void UpdateFieldMonsterIdleState_02076df4(struct Struct_02076df4_2* monster) {
    GameState* gameState = GameState::GetInstance();
    void* wireless = func_0202ae18();
    struct ActiveZone_020fdd44* zones = GetActiveZones_02027ca4();
    GameObject* member = gameState->GetPartyMemberByIndex(monster->targetObjectIndex_166_);
    int zoneId = ((Object3D*)((struct Struct_02039df4*)monster))->GetField06();
    struct ActiveZone_020fdd44* activeZone = FindActiveZone_02028bd0(zones, zoneId);
    if (activeZone == 0) {
        return;
    }
    if (IsNotLocalWirelessGuest_0202c508((struct LocalWireless_0202c508*)wireless) == 0) {
        return;
    }
    if (monster->isStoppedByWall_17c_ != 0) {
        return;
    }
    int isFreeToMove = 1;
    if (member != 0 && monster->hasReachedOrLostTarget_17b_ != 0) {
        if (*((unsigned char*)member + 0xbe) == 0) {
            int memberZoneId = ((Object3D*)((struct Struct_02039df4*)member))->GetField06();
            int monsterZoneId = ((Object3D*)((struct Struct_02039df4*)monster))->GetField06();
            if (memberZoneId == monsterZoneId) {
                isFreeToMove = 0;
            }
        }
    }
    if (monster->stateTime_14c_ <= 0xfa0) {
        return;
    }
    if (isFreeToMove == 0) {
        return;
    }
    unsigned short previousNodeId = monster->targetNodeId_164_;
    unsigned char isNodeOccupied = 0;
    int isNewlySpawned = 0;
    if ((monster->monsterFlags_17d_ & 0x40) == 0) {
        isNewlySpawned = 1;
    }
    monster->hasReachedOrLostTarget_17b_ = 0;
    switch (monster->moveType_138_) {
    case 1:
    case 3:
    case 4:
    case 5:
        if (monster->previousState_134_ == 4 || monster->previousState_134_ == 5 || monster->previousState_134_ == 6) {
            monster->targetNodeId_164_ = FindFieldMonsterNearestNodeId_02079040((struct Struct_02076df4*)monster, &isNodeOccupied);
        } else {
            monster->targetNodeId_164_ = func_02078e60((void*)monster, (char*)&isNodeOccupied);
        }
        if (isNewlySpawned == 0 && isNodeOccupied == 0) {
            SetFieldMonsterState_02076ccc(monster, 2);
            return;
        }
        if ((previousNodeId == monster->targetNodeId_164_ && isNewlySpawned == 0) || isNodeOccupied != 0) {
            SetFieldMonsterState_02076ccc(monster, 1);
        } else {
            SetFieldMonsterState_02076ccc(monster, 2);
        }
        return;
    case 2:
        monster->monsterFlags_17d_ |= 0x40;
        monster->targetNodeId_164_ = func_02078e60((void*)monster, (char*)&isNodeOccupied);
        if (previousNodeId == monster->targetNodeId_164_ && isNewlySpawned == 0) {
            SetFieldMonsterState_02076ccc(monster, 1);
        } else {
            SetFieldMonsterState_02076ccc(monster, 3);
        }
        return;
    }
}
