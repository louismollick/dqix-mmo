#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

struct Struct_ov017_02197e2c { Object3D obj3D_0_; char unknown_ac_[0x12]; unsigned char motion_be_; };
struct Struct_ov017_02197e2c_2 {
#if defined(jpn)
    char unknown_0_[0xf0];
#else
    char unknown1_0_[0x150];
#endif
    unsigned char messageCount_150_0_ : 6;
    unsigned char unknown_150_6_ : 2;
};
struct Struct_ov017_02197e2c_3 { unsigned char kind_0_; char unknown_1_; short targetIndex_2_; int unknown_4_; Struct_020133fc* pChest_8_; int unknown_c_; short angleOffset_10_; short angleFromChest_12_; };
struct Queue_02046b1c;
struct Struct_ov009_0218aa28;
extern "C" Zone3D* GetZone3D_02012fe4();
extern "C" void* GetMessageWindow_020421a0();
extern "C" void* func_020100bc(GameState*);
extern "C" bool IsPerformingGesture_020535c8(signed char*);
extern "C" void* GetQueueHead_02046b1c(Queue_02046b1c*);
extern "C" Struct_020133fc* GetChest_020177a8(unsigned char*, int);
int fix32abs(int);
extern "C" int ComputeFixedPointCosine_020c32f8(int);
extern "C" int ComputeFixedPointSine_020c3260(int);
extern "C" float ConvertInt64ToFloat_0200c700(int);
extern "C" int GetAbsoluteAngleToTarget_ov017_021a4754(Vector3fix*, int, Vector3fix*);
extern "C" Struct_ov017_02197e2c_2* GetTimedMessageQueue_020d7a50();
extern "C" void ResetInteractionPrompt_ov017_0219a674(unsigned char*);
extern "C" void SubmitInteractionPrompt_ov017_0219b33c(GameResources*, Struct_ov017_02197e2c_3*);

static inline int inline_ov017_02197e2c(int arg0, int arg1) { return (int)(((long long)arg0 * arg1 + 0x800) >> 12); }

// USA: SubmitChestPrompt_ov017_02197e2c
extern "C" ARM void SubmitChestPrompt_ov017_02197e2c(GameResources* gameResources) {
    GameState* gameState = GameState::GetInstance();
    Zone3D* zone = GetZone3D_02012fe4();
    GetMessageWindow_020421a0();
    func_020100bc(gameState);
    Struct_ov017_02197e2c* currentLeader = (Struct_ov017_02197e2c*)gameState->GetUnknownGameObject();
    Vector3i* leaderPosition = &currentLeader->obj3D_0_.position_;
    if (IsPerformingGesture_020535c8((signed char*)currentLeader)) return;
    if (!zone->numChests_) return;
    int angleFromChest = 0;
    int isTaskQueued = 0;
    void* queueHead = GetQueueHead_02046b1c((Queue_02046b1c*)gameResources->unknown_ptr_array_36fc[0]);
    if (queueHead) isTaskQueued = 1;
    int smallestAngle = 0x3244;
    Struct_020133fc* chest = 0;
    Struct_020133fc* nearestChest = 0;
    int nearestChestIndex = -1;
    for (int i = 0; i < zone->numChests_; i++) {
        chest = GetChest_020177a8((unsigned char*)zone, i);
        if (!chest) continue;
        Vector3i offsetFromChest;
        Vector3i flatOffset = *leaderPosition;
        Vector3i chestPosition = chest->position_0_;
        if (fix32abs(flatOffset.y - chestPosition.y) > 0x1000) continue;
        flatOffset.y = 0;
        chestPosition.y = 0;
        Vector3fix_Subtract(&flatOffset, &chestPosition, &flatOffset);
        offsetFromChest = flatOffset;
        int distanceSquared = inline_ov017_02197e2c(flatOffset.x, flatOffset.x) + inline_ov017_02197e2c(flatOffset.z, flatOffset.z);
        if (distanceSquared > 0x1800) continue;
        Vector3i chestSpaceOffset = *leaderPosition;
        chestSpaceOffset.y = 0;
        Vector3fix_Subtract(&chestSpaceOffset, &chestPosition, &chestSpaceOffset);
        int inverseChestAngle = -(chest->rotationY_c_ - 0x6487);
        int cosine = (int)(4096.0f * (ConvertInt64ToFloat_0200c700(ComputeFixedPointCosine_020c32f8(inverseChestAngle)) / 4294967296.0f));
        int sine = (int)(4096.0f * (ConvertInt64ToFloat_0200c700(ComputeFixedPointSine_020c3260(inverseChestAngle)) / 4294967296.0f));
        Matrix3x3 rotationMatrix;
        Mat3x3_WriteRotationY(&rotationMatrix, sine, cosine);
        Mat3x3_ApplyToVector(&chestSpaceOffset, &rotationMatrix, &chestSpaceOffset);
        int angleOffset = GetAbsoluteAngleToTarget_ov017_021a4754(leaderPosition, (short)currentLeader->obj3D_0_.rotation_.y, &chestPosition);
        if (angleOffset >= smallestAngle) continue;
        smallestAngle = angleOffset;
        nearestChestIndex = i;
        nearestChest = chest;
        angleFromChest = fix32_Atan2(offsetFromChest.x, offsetFromChest.z);
    }
    if (isTaskQueued || nearestChestIndex < 0 || !chest || !nearestChest) return;
    if (currentLeader->motion_be_ != 0 && currentLeader->motion_be_ != 1) return;
    if ((nearestChest->chestType_17_ == 1 || nearestChest->chestType_17_ == 2) && nearestChest->state_16_ != 1) return;
    Struct_ov017_02197e2c_2* timedMessageQueue = GetTimedMessageQueue_020d7a50();
    int isClosed = nearestChest->state_16_ == 1 ? 1 : 0;
    if (!isClosed) return;
    if (timedMessageQueue->messageCount_150_0_ > 1) return;
    Struct_ov017_02197e2c_3 prompt;
    ResetInteractionPrompt_ov017_0219a674((unsigned char*)&prompt);
    prompt.kind_0_ = 2;
    prompt.angleOffset_10_ = GetAbsoluteAngleToTarget_ov017_021a4754(&currentLeader->obj3D_0_.position_, (short)currentLeader->obj3D_0_.rotation_.y, &nearestChest->position_0_);
    prompt.pChest_8_ = nearestChest;
    prompt.targetIndex_2_ = nearestChestIndex;
    prompt.angleFromChest_12_ = angleFromChest;
    if (prompt.angleOffset_10_ >= 0xc91) return;
    SubmitInteractionPrompt_ov017_0219b33c(gameResources, &prompt);
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
