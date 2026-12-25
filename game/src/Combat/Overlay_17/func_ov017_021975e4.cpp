#include <globaldefs.h>
#include "Combat/ActorAction.h"
#include "GameState/GameState.h"
#include "Graphics/Vector.h"
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "Input/Input.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

typedef Struct_020134e0::Struct_02018300 Struct_02018300;

struct Struct_0203402c;
struct Queue_02038598_5;

extern "C" void* GetZone3D_02012fe4(void);
extern "C" unsigned int* func_020d6c00();
extern "C" int IsPerformingGesture_020535c8(signed char* gameObject);
extern "C" int IsInPitfall_0203402c(Struct_0203402c* gameObject);
extern "C" int IsTypeInQueue_02046b60(Queue_02038598_5* queue, int type);
extern "C" void* GetFirstZoneFeatureOfType_0201e838(unsigned char* zoneFeatures, unsigned int type);
extern "C" int IsInsideZoneFeature_02094b9c(Struct_02018300* feature, Vector3i* position);
extern "C" void SetGlobalFlags_020466e4(unsigned int* globalFlags, unsigned int mask);

// USA: TryStartLadderClimb_ov017_021975e4
extern "C" ARM void TryStartLadderClimb_ov017_021975e4(GameResources* gameResources) {
    GameState* gameState = GameState::GetInstance();
    Zone3D* zone = (Zone3D*)GetZone3D_02012fe4();
    unsigned int* globalFlags = func_020d6c00();
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    Vector3i leaderPosition = currentLeader->obj3D_.position_;
    LadderAction_02037d10* currentAction = GetLadderAction_020399a8(currentLeader);
    GameResources* globalResources = GetGameResources();
    Queue_02038598_5* taskQueue = (Queue_02038598_5*)globalResources->unknown_ptr_array_36fc[0];

    if (g_keyManager.TestKeysHeld(0x402)) return;
    if (IsPerformingGesture_020535c8((signed char*)currentLeader) || currentAction->isOnLadder_0_) return;
    if (IsInPitfall_0203402c((Struct_0203402c*)currentLeader)) return;
    if (IsTypeInQueue_02046b60(taskQueue, 0xc)) return;
    if (IsTypeInQueue_02046b60(taskQueue, 0x2d)) return;
    if (IsTypeInQueue_02046b60(taskQueue, 0x26)) return;
    if (IsTypeInQueue_02046b60(taskQueue, 0x35)) return;
    int isStandingStill = ((unsigned char*)currentLeader)[0xbe] == 0 ? 1 : 0;
    if (isStandingStill == 1) return;

    Struct_02018300* ladderFeature = (Struct_02018300*)GetFirstZoneFeatureOfType_0201e838((unsigned char*)&zone->substruct_6c_, 9);
    while (ladderFeature != 0) {
        LadderAction_02037d10 newAction;
        ResetLadderAction_02038508(&newAction);
        if (IsInsideZoneFeature_02094b9c(ladderFeature, &leaderPosition)) {
            Vector3i ladderDirection;
            int cosine = fix32cos(ladderFeature->facing_20_);
            ladderDirection.x = fix32sin(ladderFeature->facing_20_);
            ladderDirection.y = 0;
            ladderDirection.z = cosine;
            Vector3fix_Normalize(&ladderDirection, &ladderDirection);

            short leaderFacing = *(short*)((char*)currentLeader + 0xae);
            Vector3i leaderDirection;
            cosine = fix32cos(leaderFacing);
            leaderDirection.x = fix32sin(leaderFacing);
            leaderDirection.y = 0;
            leaderDirection.z = cosine;
            Vector3fix_Normalize(&leaderDirection, &leaderDirection);

            Vector3i inputDirection = *(Vector3i*)(globalResources->unknown_4420_ + 0x18);
            int facingDot = Vector3fix_InnerProduct(&ladderDirection, &leaderDirection);
            int inputDot = Vector3fix_InnerProduct(&ladderDirection, &inputDirection);
            Vector3i offsetFromLadder;
            Vector3fix_Subtract(&leaderPosition, &ladderFeature->center_8_.unknown1_0_, &offsetFromLadder);

            if (ladderFeature->typeData_2c_.unknown5_0_.unknown_5_ & 1) {
                if (facingDot >= 0) {
                    ladderFeature = ladderFeature->pNext_70_;
                    continue;
                }
            } else {
                if (facingDot <= 0) {
                    ladderFeature = ladderFeature->pNext_70_;
                    continue;
                }
            }

            int isClimbStarting = 0;
            if ((*(short*)(gameResources->unknown_42e3_ + 0xb)) <= 1) {
                if (((unsigned char*)currentLeader)[0xbe] == 1 && (inputDot < -0xccc || inputDot > 0xccc || facingDot < -0xccc || facingDot > 0xccc)) {
                    (*(short*)(gameResources->unknown_42e3_ + 0xb))++;
                } else {
                    (*(short*)(gameResources->unknown_42e3_ + 0xb)) = 0;
                }
            } else if ((*(short*)(gameResources->unknown_42e3_ + 0xb)) > 1) {
                (*(short*)(gameResources->unknown_42e3_ + 0xb)) = 0;
                isClimbStarting = 1;
            }
            if (!isClimbStarting) {
                ladderFeature = ladderFeature->pNext_70_;
                continue;
            }

            Struct_02018300* otherFeature = FindLadderFeatureById_0201e6d4((Struct_020134e0*)(&zone->substruct_6c_), ladderFeature->typeData_2c_.unknown5_0_.unknown_2_);
            if (!otherFeature) return;

            newAction.isOnLadder_0_ = 1;
            newAction.facing_6_ = ladderFeature->facing_20_;
            if (ladderFeature->typeData_2c_.unknown5_0_.unknown_5_ & 1) {
                newAction.pTopFeature_5c_ = ladderFeature;
                newAction.pBottomFeature_58_ = otherFeature;
                newAction.bottomCenter_c_.unknown1_0_ = otherFeature->center_8_.unknown1_0_;
                newAction.loweredTopCenter_18_.unknown1_0_ = ladderFeature->center_8_.unknown1_0_;
                newAction.bottomExitPoint_30_.unknown1_0_ = otherFeature->center_8_.unknown1_0_;
                newAction.topExitPoint_3c_.unknown1_0_ = ladderFeature->center_8_.unknown1_0_;
                newAction.bottomExitFacing_8_ = otherFeature->facing_20_;
                newAction.topExitFacing_a_ = ladderFeature->facing_20_;
                newAction.isEnteredAtTop_3_ = 1;
                newAction.topExitPoint_3c_.unknown1_0_.x += ladderDirection.x;
                newAction.topExitPoint_3c_.unknown1_0_.z += ladderDirection.z;
                newAction.bottomExitPoint_30_.unknown1_0_.x += -ladderDirection.x >> 2;
                newAction.bottomExitPoint_30_.unknown1_0_.z += -ladderDirection.z >> 2;
                newAction.loweredTopCenter_18_.unknown1_0_.y -= 0x1000;
                newAction.bottomExitFacing_8_ -= 0x3243;
                if (newAction.bottomExitFacing_8_ < 0) newAction.bottomExitFacing_8_ += 0x6487;
            } else {
                newAction.pTopFeature_5c_ = otherFeature;
                newAction.pBottomFeature_58_ = ladderFeature;
                newAction.bottomCenter_c_.unknown1_0_ = ladderFeature->center_8_.unknown1_0_;
                newAction.loweredTopCenter_18_.unknown1_0_ = otherFeature->center_8_.unknown1_0_;
                newAction.bottomExitPoint_30_.unknown1_0_ = ladderFeature->center_8_.unknown1_0_;
                newAction.topExitPoint_3c_.unknown1_0_ = otherFeature->center_8_.unknown1_0_;
                newAction.bottomExitFacing_8_ = ladderFeature->facing_20_;
                newAction.topExitFacing_a_ = otherFeature->facing_20_;
                newAction.isEnteredAtTop_3_ = 0;
                newAction.topExitPoint_3c_.unknown1_0_.x += ladderDirection.x;
                newAction.topExitPoint_3c_.unknown1_0_.z += ladderDirection.z;
                newAction.bottomExitPoint_30_.unknown1_0_.x += -ladderDirection.x >> 2;
                newAction.bottomExitPoint_30_.unknown1_0_.z += -ladderDirection.z >> 2;
                newAction.loweredTopCenter_18_.unknown1_0_.y -= 0x1000;
                newAction.bottomExitFacing_8_ -= 0x3243;
                if (newAction.bottomExitFacing_8_ < 0) newAction.bottomExitFacing_8_ += 0x6487;
            }
            SetLadderAction_020398b4(currentLeader, &newAction);
            SetGlobalFlags_020466e4(globalFlags, 0x400);
        }
        ladderFeature = ladderFeature->pNext_70_;
    }
}
