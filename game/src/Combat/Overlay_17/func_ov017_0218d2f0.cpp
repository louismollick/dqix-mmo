#include <globaldefs.h>
#include "Combat/CombatantRecovery.h"
#include "GameState/GameState.h"

struct Struct_ov000_02175808_4 { char unknown_0_[0xf78]; signed char memberObjectIndices_f78_[4]; unsigned char memberCount_f7c_; };
struct Struct_ov017_021d82e0 { int unknown_0_; void* gameResources_4_; };
extern Struct_ov017_021d82e0 data_ov017_021d82e0;
extern "C" void ApplyPlayerControlRequest_02039830(void*);
extern "C" unsigned char IsControllable_02039820(void*);
extern "C" unsigned char GetOwnPartyLeaderObjectIndex_020100b0(GameState*);
extern "C" void ClearStatusFlags_02048418(unsigned char*, unsigned short);
extern "C" void QueuePartyMemberStatusPacket_ov017_021c9e00(int, int, int, int);
extern "C" void RebuildFieldPartyOrder_ov017_02191108(void*, int, int, int, int);
extern "C" void EnablePlayerControl_020397c0(void*);
struct Struct_02018300_3;
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3*, int);

// USA: RecoverFieldParty_ov017_0218d2f0
extern "C" ARM void RecoverFieldParty_ov017_0218d2f0(unsigned char hasRevival, unsigned char hasAilmentCure, int recoveryAmount, unsigned char isWholeParty) {
    GameState* gameState = GameState::GetInstance();
    Struct_ov000_02175808_4* party = (Struct_ov000_02175808_4*)GetParty_02010828(gameState);
    int isControllable = 1;
    unsigned char memberCount = party->memberCount_f7c_;
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    if (currentLeader) {
        ApplyPlayerControlRequest_02039830(currentLeader);
        isControllable = IsControllable_02039820(currentLeader) != 0;
    }
    for (unsigned char i = 0; i < memberCount; ++i) {
        short memberObjectIndex = party->memberObjectIndices_f78_[i];
        GameObject* partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, memberObjectIndex);
        if (!partyMember || (!isWholeParty && memberObjectIndex != GetOwnPartyLeaderObjectIndex_020100b0(gameState))) continue;
        if (hasRevival) {
            if (partyMember->unknown_ac_.unknown_84_->unknown_0_ & 1) {
                RevivePartyMemberFromCoffin_02053fe4(partyMember, 1, 1);
                ClearStatusFlags_02048418((unsigned char*)partyMember, 1);
            }
        }
        if (hasAilmentCure && !(partyMember->unknown_ac_.unknown_84_->unknown_0_ & 1)) {
            if (partyMember->unknown_ac_.unknown_84_->unknown_0_) partyMember->unknown_ac_.unknown_84_->unknown_0_ &= 4;
        }
        if (recoveryAmount && !(partyMember->unknown_ac_.unknown_84_->unknown_0_ & 1)) {
            int recoveredValue = partyMember->unknown_ac_.unknown_84_->unknown_4_ + recoveryAmount;
            if (partyMember->baseStats_->primaryStats.maxHP < recoveredValue) recoveredValue = partyMember->baseStats_->primaryStats.maxHP;
            partyMember->unknown_ac_.unknown_84_->unknown_4_ = recoveredValue;
            recoveredValue = partyMember->unknown_ac_.unknown_84_->unknown_6_ + recoveryAmount;
            if (partyMember->baseStats_->primaryStats.maxMP < recoveredValue) recoveredValue = partyMember->baseStats_->primaryStats.maxMP;
            partyMember->unknown_ac_.unknown_84_->unknown_6_ = recoveredValue;
        }
        QueuePartyMemberStatusPacket_ov017_021c9e00(memberObjectIndex, 1, 0, 1);
        RebuildFieldPartyOrder_ov017_02191108(data_ov017_021d82e0.gameResources_4_, 1, 1, 1, 1);
    }
    currentLeader = gameState->GetUnknownGameObject();
    if (currentLeader) {
        if (isControllable) EnablePlayerControl_020397c0(currentLeader);
        else DisablePlayerControl_020397cc((Struct_02018300_3*)currentLeader, 1);
    }
}
