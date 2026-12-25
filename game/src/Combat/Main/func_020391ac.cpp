#include <globaldefs.h>
#include <GameState/GameState.h>
#include <NitroSDK/Matrix.h>
#include "Resource/GameResources.h"

struct Struct_02033b68;
struct Struct_02033834_2;
struct Struct_02033834;
struct Struct_02033b58;
struct Struct_020391ac { unsigned int unknown_0_; };
struct Struct_020391ac_2 { int x_0_, z_4_; };
struct Struct_020391ac_3 {
    Object3D obj3D_0_;
    short fallSpeed_ac_;
    unsigned char unknown_ae_[6];
    unsigned short maxMoveSpeed_b4_;
    unsigned char unknown_b6_[8];
    unsigned char motion_be_;
    unsigned char unknown_bf_;
    unsigned char animationIndex_c0_;
    unsigned char unknown_c1_[0x6f];
    Struct_020391ac* pStatus_130_;
#if defined(jpn)
    unsigned char unknown_134_[0x88];
#else
    unsigned char unknown1_134_[0x94];
#endif
    signed char followedObjectIndex_1c8_;
    unsigned char unknown_1c9_;
    signed char partyLeaderObjectIndex_1ca_;
    signed char newestPointIndex_1cb_;
    signed char nextPointIndex_1cc_;
    unsigned char isTrailStarted_1cd_;
    unsigned char flags_1ce_;
    unsigned char unknown_1cf_;
    Struct_020391ac_2 trailPoints_1d0_[16];
    unsigned char unknown_250_[0x18];
    int ladderFadeAmount_268_;
    unsigned char isOnLadder_26c_;
    unsigned char ladderPhase_26d_;
};

extern "C" void AttachPartyMemberWeapon_ov017_021917f0(int, int);
extern "C" void SetMotionIfDifferent_02033b68(Struct_02033b68*, int);
int fix32ReduceAngle0To2Pi(int);
extern "C" void SetFacing_02033834(Struct_02033834_2*, int);
extern "C" void ResetFollowTrail_02039d24(unsigned char*);
extern "C" void SetMotionKeepingAnimation_02033b58(Struct_02033b58*, unsigned char);
extern "C" int IsQueueEmpty_02046b08(void**);
extern "C" void SetFacingInstantly_02033874(Struct_02033834*, int);

// USA: FollowPartyMember_020391ac
extern "C" ARM void FollowPartyMember_020391ac(Struct_020391ac_3* partyMember) {
    GameState* gameState;
    Struct_020391ac_3* followedMember;
    Struct_020391ac_3* leader;
    int isFalling;
    int followedDistance;
    int trailGap;
    int trailSpacing;
    int pointsLeft;
    int restartDistance;
    int isQueueEmpty;
    int facingAngle;
    int newestPointIndex;
    void** queue;
    if (partyMember->flags_1ce_ & 1)
        return;
    queue = (void**)GetGameResources()->unknown_ptr_array_36fc[0];
    gameState = GameState::GetInstance();
    followedMember = (Struct_020391ac_3*)gameState->GetPartyMemberByIndex(partyMember->followedObjectIndex_1c8_);
    leader = (Struct_020391ac_3*)gameState->GetPartyMemberByIndex(partyMember->partyLeaderObjectIndex_1ca_);
    if (followedMember == 0 || leader == 0)
        return;
    if (followedMember->motion_be_ == 2) {
        if (partyMember->motion_be_ != 2) {
            AttachPartyMemberWeapon_ov017_021917f0(partyMember->obj3D_0_.unknown_4_, 1);
        }
        SetMotionIfDifferent_02033b68((Struct_02033b68*)partyMember, 2);
        return;
    }
    if (partyMember->motion_be_ == 2) {
        AttachPartyMemberWeapon_ov017_021917f0(partyMember->obj3D_0_.unknown_4_, 0);
        SetMotionIfDifferent_02033b68((Struct_02033b68*)partyMember, 0);
    }
    if (leader->isOnLadder_26c_) {
        if (leader->ladderPhase_26d_ == 0 || leader->ladderPhase_26d_ == 1 || leader->ladderPhase_26d_ == 2) {
            Vector3fix ladderFollowerPosition = partyMember->obj3D_0_.position_;
            ladderFollowerPosition.y = 0;
            Vector3fix ladderLeaderPosition = leader->obj3D_0_.position_;
            ladderLeaderPosition.y = 0;
            Vector3fix directionToLeader;
            Vector3fix_Subtract(&ladderLeaderPosition, &ladderFollowerPosition, &directionToLeader);
            int leaderDistance = Vector3fix_Length(&directionToLeader);
            Vector3fix_Normalize(&directionToLeader, &directionToLeader);
            SetFacing_02033834((Struct_02033834_2*)partyMember, fix32ReduceAngle0To2Pi(fix32_Atan2(directionToLeader.x, directionToLeader.z)));
            if (leaderDistance < 0x1000)
                SetMotionIfDifferent_02033b68((Struct_02033b68*)partyMember, 0);
            else {
                partyMember->maxMoveSpeed_b4_ = 0x189;
                SetMotionIfDifferent_02033b68((Struct_02033b68*)partyMember, 1);
            }
            partyMember->obj3D_0_.SetInheritedAlpha(31 - partyMember->ladderFadeAmount_268_);
            partyMember->flags_1ce_ &= ~4;
            partyMember->ladderFadeAmount_268_ += (int)(1.5f * gameState->GetTickCount());
            if (partyMember->ladderFadeAmount_268_ > 31)
                partyMember->ladderFadeAmount_268_ = 31;
        } else if (leader->ladderPhase_26d_ == 3 || leader->ladderPhase_26d_ == 4 || leader->ladderPhase_26d_ == 5) {
            partyMember->ladderFadeAmount_268_ = 0;
            partyMember->obj3D_0_.position_ = leader->obj3D_0_.position_;
            partyMember->obj3D_0_.SetInheritedAlpha(31);
            ResetFollowTrail_02039d24((unsigned char*)partyMember);
            SetMotionIfDifferent_02033b68((Struct_02033b68*)partyMember, 0);
            partyMember->flags_1ce_ |= 4;
        }
        return;
    }
    partyMember->ladderFadeAmount_268_ = 0;
    Vector3fix followedPosition = followedMember->obj3D_0_.position_;
    followedPosition.y = 0;
    Vector3fix ownPosition = partyMember->obj3D_0_.position_;
    ownPosition.y = 0;
    followedDistance = Vector3fix_Distance(&ownPosition, &followedPosition);
    if (partyMember->isTrailStarted_1cd_ == 0) {
        switch (followedMember->animationIndex_c0_) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            partyMember->isTrailStarted_1cd_ = 1;
            partyMember->trailPoints_1d0_[partyMember->newestPointIndex_1cb_].x_0_ = followedPosition.x;
            partyMember->trailPoints_1d0_[partyMember->newestPointIndex_1cb_].z_4_ = followedPosition.z;
            break;
        }
    }
    if (partyMember->isTrailStarted_1cd_ == 0) {
        SetMotionKeepingAnimation_02033b58((Struct_02033b58*)partyMember, 0);
        return;
    }
    isFalling = partyMember->fallSpeed_ac_ != 0;
    Vector3fix newestPoint = {0, 0, 0};
    newestPointIndex = partyMember->newestPointIndex_1cb_;
    newestPoint.x = partyMember->trailPoints_1d0_[newestPointIndex].x_0_;
    newestPoint.z = partyMember->trailPoints_1d0_[newestPointIndex].z_4_;
    trailGap = Vector3fix_Distance(&followedPosition, &newestPoint);
    trailSpacing = 0x800;
    if ((partyMember->pStatus_130_->unknown_0_ & 1) && (followedMember->pStatus_130_->unknown_0_ & 1)) {
        int deadPairPointsLeft = partyMember->newestPointIndex_1cb_ - partyMember->nextPointIndex_1cc_;
        if (deadPairPointsLeft < 0)
            deadPairPointsLeft = 16 - partyMember->nextPointIndex_1cc_ + partyMember->newestPointIndex_1cb_;
        if (deadPairPointsLeft <= 2)
            trailSpacing = 0xe66;
    }
    if (trailGap > trailSpacing) {
        ++partyMember->newestPointIndex_1cb_;
        partyMember->newestPointIndex_1cb_ %= 16;
        partyMember->trailPoints_1d0_[partyMember->newestPointIndex_1cb_].x_0_ = followedPosition.x;
        partyMember->trailPoints_1d0_[partyMember->newestPointIndex_1cb_].z_4_ = followedPosition.z;
    }
    if (partyMember->newestPointIndex_1cb_ < 0)
        return;
    pointsLeft = partyMember->newestPointIndex_1cb_ - partyMember->nextPointIndex_1cc_;
    if (pointsLeft < 0)
        pointsLeft = 16 - partyMember->nextPointIndex_1cc_ + partyMember->newestPointIndex_1cb_;
    if (pointsLeft > 2)
        partyMember->maxMoveSpeed_b4_ = 0x24d;
    else if (pointsLeft <= 1)
        partyMember->maxMoveSpeed_b4_ = 0x9d;
    else
        partyMember->maxMoveSpeed_b4_ = 0x189;
    restartDistance = trailSpacing + 0xb33;
    isQueueEmpty = 1;
    if (!IsQueueEmpty_02046b08(queue))
        isQueueEmpty = 0;
    if (pointsLeft >= 1 || (followedDistance > restartDistance && isQueueEmpty) || isFalling) {
        Vector3fix startPosition = partyMember->obj3D_0_.position_;
        startPosition.y = 0;
        Vector3fix nextPoint = {0, 0, 0};
        nextPoint.x = partyMember->trailPoints_1d0_[partyMember->nextPointIndex_1cc_].x_0_;
        nextPoint.z = partyMember->trailPoints_1d0_[partyMember->nextPointIndex_1cc_].z_4_;
        Vector3fix walkDirection;
        Vector3fix_Subtract(&nextPoint, &startPosition, &walkDirection);
        int nextPointDistance = Vector3fix_Length(&walkDirection);
        Vector3fix_Normalize(&walkDirection, &walkDirection);
        facingAngle = fix32ReduceAngle0To2Pi(fix32_Atan2(walkDirection.x, walkDirection.z));
        if (isFalling)
            SetFacingInstantly_02033874((Struct_02033834*)partyMember, followedMember->obj3D_0_.rotation_.y);
        else
            SetFacing_02033834((Struct_02033834_2*)partyMember, facingAngle);
        if (nextPointDistance <= 0x800 && partyMember->nextPointIndex_1cc_ != partyMember->newestPointIndex_1cb_) {
            ++partyMember->nextPointIndex_1cc_;
            partyMember->nextPointIndex_1cc_ %= 16;
        }
        if (isFalling)
            SetMotionIfDifferent_02033b68((Struct_02033b68*)partyMember, 0);
        else if (partyMember->motion_be_ != 1)
            SetMotionIfDifferent_02033b68((Struct_02033b68*)partyMember, 1);
    } else if (partyMember->motion_be_ != 0)
        SetMotionIfDifferent_02033b68((Struct_02033b68*)partyMember, 0);
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
