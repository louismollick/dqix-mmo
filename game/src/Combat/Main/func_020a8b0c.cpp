#include <globaldefs.h>
#if defined(jpn)
enum { Enum_020a8b0c_14076 = 0x34ec };
#else
enum { Enum_020a8b0c_14076 = 0x36fc };
#endif
#include <GameState/GameState.h>
#include <std_library_functions.h>
#include "Resource/GameResources.h"
struct Struct_020a8b0c { char unknown_0_[4]; unsigned char liftedMemberBits_4_; char unknown_5_[3]; int liftSpeed_8_, liftAcceleration_c_, maxLiftSpeed_10_; signed char companionAlpha_14_; };
struct Struct_020a8b0c_2 { Object3D obj3D_0_; short fallSpeed_ac_, targetFacing_ae_; };
struct Struct_020a8b0c_3 { char unknown_0_[0xc]; unsigned char hasEntrySound_c_; };
struct QueueNode_02015438;
struct Struct_020874bc;
struct Struct_020a8b0c_4 { char unknown_0_[Enum_020a8b0c_14076]; QueueNode_02015438** pTaskQueue_36fc_; };
struct Struct_02018300_3;
struct Struct_02033834;
extern "C" Struct_020a8b0c_3* GetZoneEntry_0200fd0c(GameState*);
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3*, int);
extern "C" int GetQueueHeadType_02046b24(QueueNode_02015438**);
extern "C" void UnloadExtraSoundSet_0205eb80(void*);
extern "C" void LoadExtraSoundSet_0205eb54(void*, int, int);
extern "C" void PlayExtraSoundEffect_0205eb90(void*, int, int);
extern "C" void SetFacingInstantly_02033874(Struct_02033834*, int);
extern "C" void func_020874bc(Struct_020874bc*, int);
int fix32abs(int);
extern char gSoundEffectManager_02108760;
// USA: LiftPartyMember_020a8b0c
extern "C" ARM void LiftPartyMember_020a8b0c(Struct_020a8b0c* lift, int partyMemberIndex) {
    if (!(lift->liftedMemberBits_4_ & (1<<partyMemberIndex))) return;
    GameState* gameState = GameState::GetInstance();
    Struct_020a8b0c_2* partyMember = (Struct_020a8b0c_2*)gameState->GetPartyMemberByIndex(partyMemberIndex);
    Struct_020a8b0c_3* zoneEntry = GetZoneEntry_0200fd0c(gameState);
    Struct_020874bc* party;
    QueueNode_02015438** taskQueue = ((Struct_020a8b0c_4*)GetGameResources())->pTaskQueue_36fc_;
    party = (Struct_020874bc*)GetParty_02010828(gameState);
    int previousFallSpeed = partyMember->fallSpeed_ac_;
    zoneEntry->hasEntrySound_c_ = 0;
    DisablePlayerControl_020397cc((Struct_02018300_3*)partyMember, 1);
    lift->liftSpeed_8_+=lift->liftAcceleration_c_;
    if (lift->maxLiftSpeed_10_ < lift->liftSpeed_8_) lift->liftSpeed_8_ = lift->maxLiftSpeed_10_;
    int newFallSpeed;
    if (GetQueueHeadType_02046b24(taskQueue) == 3) { newFallSpeed = -3686; partyMember->obj3D_0_.DisableFlag(0x8000100); }
    else {
        newFallSpeed = previousFallSpeed-lift->liftSpeed_8_;
        if (fix32abs(newFallSpeed) < 40) {
            UnloadExtraSoundSet_0205eb80(&gSoundEffectManager_02108760);
            LoadExtraSoundSet_0205eb54(&gSoundEffectManager_02108760, 114, 114);
            PlayExtraSoundEffect_0205eb90(&gSoundEffectManager_02108760, 3, 0);
        }
    }
    partyMember->fallSpeed_ac_ = newFallSpeed;
    if (newFallSpeed < 0) {
        int facing = partyMember->targetFacing_ae_;
        SetFacingInstantly_02033874((Struct_02033834*)partyMember, facing+labs(newFallSpeed));
        func_020874bc(party, lift->companionAlpha_14_);
        int alpha = lift->companionAlpha_14_;
        if (alpha > 0) alpha--;
        lift->companionAlpha_14_ = alpha;
    }
}
