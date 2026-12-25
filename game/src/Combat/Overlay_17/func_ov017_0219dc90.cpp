#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct LocalWireless_0202c1a4;
struct Queue_0201bdac_2;

struct Struct_ov017_0219dc90_2 {
    unsigned char unknown_0_[2];
    unsigned short slotIndex_2_0_ : 2;
    unsigned short unknown_2_2_ : 2;
    unsigned short unknown_2_4_ : 12;
    unsigned short openDoorMask_4_;
    unsigned char unknown_6_[2];
    int unknown_8_;
    unsigned char unknown_c_;
    unsigned char unknown_d_;
#if defined(jpn)
    unsigned char unknown_e_[0x6];
#else
    unsigned char unknown1_e_[0xa];
#endif
    int nodeGraph_18_[3];
    unsigned char unknown_24_[0x10];
    int unknown_34_;
};

struct Struct_ov017_0219dc90_5 {
    unsigned char unknown_0_[2];
    unsigned char isQueued_2_;
    unsigned char unknown_3_[5];
    Struct_ov017_0219dc90_2* pActiveZone_8_;
    unsigned char unknown_c_[5];
    unsigned char mapType_11_;
    unsigned short bossMonsterId_12_;
#if defined(jpn)

#else
    unsigned char unknown_14_[4];
#endif
};

struct Struct_ov017_0219dc90_6 {
    unsigned short zoneId_0_;
    unsigned short brokenPotOrBarrelMask_2_;
};

struct Struct_ov017_0219dc90_7 {
    unsigned char unknown_0_[0x44];
    int position_44_[3];
    unsigned char unknown_50_[0x68];
    unsigned short nodeIndex_b8_;
    unsigned char unknown_ba_[8];
    unsigned char flags_c2_;
};

struct Struct_ov017_0219dc90 {
#if defined(jpn)
    unsigned char unknown_0_[0x34f4];
#else
    unsigned char unknown1_0_[0x3704];
#endif
    Queue_0201bdac_2* pTaskQueue_3704_;
    unsigned char unknown_3708_[0x3a9c - 0x3708];
    Struct_ov017_0219dc90_5 activeZoneTasks_3a9c_[4];
#if defined(jpn)
    unsigned char unknown_38dc_[0x4204 - 0x38dc];
#else
    unsigned char unknown_3afc_[0x44b4 - 0x3afc];
#endif
    Struct_ov017_0219dc90_6 brokenMaskRecord_44b4_;
};

extern "C" void* func_0202ae18(void);
extern "C" Struct_ov017_0219dc90_2* GetActiveZones_02027ca4(void);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(LocalWireless_0202c1a4* wireless);
extern "C" void ResetUnoccupiedActiveZones_020288e0(Struct_ov017_0219dc90_2* activeZones);
extern "C" void ResetUnusedZoneMonsters_ov017_0219e0ec(void* arg0);
extern "C" int ActivateZone_02028a54(Struct_ov017_0219dc90_2* activeZones, int zoneId);
extern "C" void func_ov017_0219e180(Struct_ov017_0219dc90* arg0, int arg1);
struct ActiveZone_020fdd44;
extern "C" Struct_ov017_0219dc90_2* FindActiveZone_02028bd0(ActiveZone_020fdd44*, int);
extern "C" unsigned short FindNearestNodeGraphNodeIndex_02028460(int* graph, int* position);
extern "C" int func_0201b588(int arg0);
struct Struct_ov017_0219dc90_3;
extern "C" void ResetZoneMonsterLoadTask_ov017_021b46d8(Struct_ov017_0219dc90_3*);
struct QueueNode_0201bdac;
extern "C" void AppendToQueue_020469b4(Queue_0201bdac_2*, QueueNode_0201bdac*);
struct Struct_ov017_0219dc90_4;
extern "C" void func_ov017_021b4760(Struct_ov017_0219dc90_4*);
extern "C" void RemoveFromQueue_02046a8c(Queue_0201bdac_2* queue, Struct_ov017_0219dc90_5* node);

// USA: ActivateZoneForMember_ov017_0219dc90
extern "C" ARM void ActivateZoneForMember_ov017_0219dc90(Struct_ov017_0219dc90* gameResources, int protagonistObjectIndex, int zoneId, unsigned char mapType, unsigned short bossMonsterId) {
    GameState* gameState = GameState::GetInstance();
    void* wireless = func_0202ae18();
    Struct_ov017_0219dc90_2* activeZones = GetActiveZones_02027ca4();
    GetZone3D_02012fe4();
    Struct_ov017_0219dc90_7* member = (Struct_ov017_0219dc90_7*)GetPartyMemberBaseByIndex_0200ff1c(gameState, protagonistObjectIndex);
    if (GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4*)wireless) != 0) return;
    ResetUnoccupiedActiveZones_020288e0(activeZones);
    ResetUnusedZoneMonsters_ov017_0219e0ec(gameResources);
    if (member == NULL) return;
    int isNewlyActivated = ActivateZone_02028a54(activeZones, zoneId);
    func_ov017_0219e180(gameResources, zoneId);
    Struct_ov017_0219dc90_2* activeZone = FindActiveZone_02028bd0((ActiveZone_020fdd44*)activeZones, zoneId);
    Struct_ov017_0219dc90_6* brokenMaskRecord = &gameResources->brokenMaskRecord_44b4_;
    if (activeZone != NULL) {
        member->nodeIndex_b8_ = activeZone->unknown_34_ != 0 ? FindNearestNodeGraphNodeIndex_02028460(activeZone->nodeGraph_18_, member->position_44_) : 0;
        signed char* grotto = (signed char*)gameState->GetGrottoStruct();
        if (func_0201b588(zoneId) && isNewlyActivated) {
            activeZone->unknown_d_ = grotto[8];
        }
        activeZone->unknown_8_ = 0;
        if (isNewlyActivated) {
            if (brokenMaskRecord->zoneId_0_ == zoneId) {
                activeZone->unknown_2_4_ = brokenMaskRecord->brokenPotOrBarrelMask_2_;
                brokenMaskRecord->zoneId_0_ = 0;
                brokenMaskRecord->brokenPotOrBarrelMask_2_ = 0;
            }
            Struct_ov017_0219dc90_5* activeZoneTask = &gameResources->activeZoneTasks_3a9c_[activeZone->slotIndex_2_0_];
            if (activeZoneTask->isQueued_2_ == 0) {
                ResetZoneMonsterLoadTask_ov017_021b46d8((Struct_ov017_0219dc90_3*)activeZoneTask);
                activeZoneTask->pActiveZone_8_ = activeZone;
                activeZoneTask->mapType_11_ = mapType;
                activeZoneTask->bossMonsterId_12_ = bossMonsterId;
                AppendToQueue_020469b4(gameResources->pTaskQueue_3704_, (QueueNode_0201bdac*)activeZoneTask);
            } else {
                func_ov017_021b4760((Struct_ov017_0219dc90_4*)activeZoneTask);
                RemoveFromQueue_02046a8c(gameResources->pTaskQueue_3704_, activeZoneTask);
                ResetZoneMonsterLoadTask_ov017_021b46d8((Struct_ov017_0219dc90_3*)activeZoneTask);
                activeZoneTask->pActiveZone_8_ = activeZone;
                activeZoneTask->mapType_11_ = mapType;
                activeZoneTask->bossMonsterId_12_ = bossMonsterId;
                AppendToQueue_020469b4(gameResources->pTaskQueue_3704_, (QueueNode_0201bdac*)activeZoneTask);
            }
        } else {
            member->flags_c2_ |= 0x40;
        }
    }
    if (brokenMaskRecord->zoneId_0_ == zoneId) {
        brokenMaskRecord->zoneId_0_ = 0;
        brokenMaskRecord->brokenPotOrBarrelMask_2_ = 0;
    }
}
