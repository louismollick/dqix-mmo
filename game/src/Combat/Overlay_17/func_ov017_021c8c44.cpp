#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

struct BattleJoinRecord_0207d7f4;
struct PartyMember_02053f7c_3;

struct Struct_ov017_021c8c44 {
    unsigned char unknown_0_;
    unsigned char unknown_1_[3];
    int zoneId_4_;
    unsigned short fieldMonsterId_8_;
    unsigned char isFieldMonsterKept_a_;
};

struct Struct_ov017_021c8c44_2 {
    Object3D obj3D_0_;
#if defined(jpn)
    unsigned char unknown_ac_[0x150 - sizeof(Object3D)];
#else
    unsigned char unknown1_ac_[0x15c - sizeof(Object3D)];
#endif
    int battleStartZoneId_15c_;
    unsigned char unknown_160_[0x1b2 - 0x160];
    unsigned short battleId_1b2_;
};

struct Struct_ov017_021d6d18 {
    int memberIndices_0_[4];
};

extern const Struct_ov017_021d6d18 gInitialPartyMemberIndicesInZone_ov017_021d6d18;

extern "C" GameObject* GetCompanionByIndex_0200ff58(GameState* gameState, int index);
extern "C" int GetLeaderObjectIndex_020546a8(void* companion);
extern "C" void SetPartyMemberPanelFlags_0202738c(void* subScreenDisplay, int isSet, int flagBits, int memberIndex);
extern "C" void HidePartyMemberPanels_02027304(void* subScreenDisplay, int memberIndex);
extern "C" void CancelBattleJoin_ov017_021b86f8(void* battleManager, int battleId, int isMessageShown, int isFieldMonsterKept);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
extern "C" BattleJoinRecord_0207d7f4* GetBattleJoinTable_0207d78c(void);
extern "C" void RemoveBattleJoinRecord_0207da7c(BattleJoinRecord_0207d7f4* battleJoinTable, unsigned short battleId);
extern "C" void func_ov017_021a33e0(void* arg0, int arg1);
extern "C" void SetPartyMemberBattleId_02053f7c(PartyMember_02053f7c_3* member, unsigned short battleId, int isForced);
extern "C" void LinkPartyFollowers_ov017_021907dc(int gameResources, int leaderIndex, int resumeFollowing, int updatePlayerControl, int clearFollowTrails);
extern "C" void func_ov017_02197324(unsigned char* arg0, unsigned short arg1);

// USA: HandleBattleReturnPacket_ov017_021c8c44
extern "C" ARM void HandleBattleReturnPacket_ov017_021c8c44(int protagonistObjectIndex, Struct_ov017_021c8c44* packet, GameState* gameState, unsigned char* gameResources, void* wireless) {
    int isInLeaderGroup;
    int fieldMonsterId = packet->fieldMonsterId_8_;
    int isFieldMonsterKept = packet->isFieldMonsterKept_a_ != 0;
    int zoneId = packet->zoneId_4_;
    GameState* companionGameState = GameState::GetInstance();
    void* subScreenDisplay = GetGameResources()->unknown_ptr_36d0;
    int i;

    for (i = 0; i < 4; i++) {
        isInLeaderGroup = 0;
        if (i == protagonistObjectIndex) {
            isInLeaderGroup = 1;
        } else {
            GameObject* companion = GetCompanionByIndex_0200ff58(companionGameState, i);
            if (companion != NULL && protagonistObjectIndex == GetLeaderObjectIndex_020546a8(companion)) {
                isInLeaderGroup = 1;
            }
        }
        if (isInLeaderGroup) {
            SetPartyMemberPanelFlags_0202738c(subScreenDisplay, 0, 1, i);
            HidePartyMemberPanels_02027304(subScreenDisplay, i);
        }
    }

#if defined(jpn)
    CancelBattleJoin_ov017_021b86f8(*(void**)(gameResources + 0x3508), fieldMonsterId, 1, isFieldMonsterKept);
#else
    CancelBattleJoin_ov017_021b86f8(*(void**)(gameResources + 0x3718), fieldMonsterId, 1, isFieldMonsterKept);
#endif

    if (IsNotLocalWirelessGuest_0202c508(wireless)) {
        RemoveBattleJoinRecord_0207da7c(GetBattleJoinTable_0207d78c(), fieldMonsterId);
        if (zoneId != -1) {
            Struct_ov017_021d6d18 memberIndicesInZone = gInitialPartyMemberIndicesInZone_ov017_021d6d18;
            int memberCount = 0;
            for (i = 0; i < 4; i++) {
                Struct_ov017_021c8c44_2* member = (Struct_ov017_021c8c44_2*)gameState->GetPartyMemberByIndex(i);
                if (member != NULL) {
                    if (zoneId == member->obj3D_0_.GetField06() || zoneId == member->battleStartZoneId_15c_) {
                        memberIndicesInZone.memberIndices_0_[memberCount] = i;
                        memberCount++;
                    }
                }
            }
            if (memberCount == 1 && memberIndicesInZone.memberIndices_0_[0] != 0) {
                func_ov017_021a33e0(gameResources, zoneId);
            }
        }
    }

    for (int j = 0; j < 4; j++) {
        Struct_ov017_021c8c44_2* partyMemberBase = (Struct_ov017_021c8c44_2*)GetPartyMemberBaseByIndex_0200ff1c(gameState, j);
        if (partyMemberBase != NULL) {
            if (protagonistObjectIndex == partyMemberBase->obj3D_0_.unknown_4_) {
                SetPartyMemberBattleId_02053f7c((PartyMember_02053f7c_3*)partyMemberBase, 0, 1);
            } else if (partyMemberBase->obj3D_0_.unknown_0_ & 0x1000) {
                Struct_ov017_021c8c44_2* firstMemberBase = (Struct_ov017_021c8c44_2*)GetPartyMemberBaseByIndex_0200ff1c(gameState, 0);
                if (firstMemberBase != NULL) {
                    SetPartyMemberBattleId_02053f7c((PartyMember_02053f7c_3*)partyMemberBase, firstMemberBase->battleId_1b2_, 1);
                }
            }
        }
    }

    LinkPartyFollowers_ov017_021907dc((int)gameResources, protagonistObjectIndex, 1, 1, 1);
    func_ov017_02197324(gameResources, fieldMonsterId);
}
