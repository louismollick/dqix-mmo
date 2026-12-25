#include <globaldefs.h>
#include "GameState/GameState.h"
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_02046708 func_02047528
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct GlobalFlags_02012de8;
struct Struct_02018300_3;
struct Struct_02033834;
struct LocalWireless_0202c1a4;

struct Struct_ov017_02190884 {
    unsigned int statusFlags_0_;
};

struct Struct_ov017_02190884_2 {
    Object3D obj3D_0_;
    char unknown_ac_[4];
    short turnSpeed_b0_;
    char unknown_b2_[2];
    short maxMoveSpeed_b4_;
    short moveAcceleration_b6_;
    char unknown_b8_[0xc1 - 0xb8];
    unsigned char unknown_c1_0_ : 2;
    char unknown_c2_[0x130 - 0xc2];
    Struct_ov017_02190884* pStatus_130_;
#if defined(jpn)
    char unknown_134_[0x2c6 - 0x134];
#else
    char unknown1_134_[0x2d2 - 0x134];
#endif
    unsigned char partyOrderIndex_2d2_;
};

struct Struct_ov017_02190884_3 {
    char unknown_0_[3];
    unsigned char isRunning_3_;
};

struct Struct_ov017_021d61dc {
    int memberIndices_0_[8];
};

extern "C" GlobalFlags_02012de8* func_020d6c00();
extern "C" int func_02046708(GlobalFlags_02012de8* arg0, unsigned int arg1);
extern "C" void GetLeaderGroupOfMember_020dc548(signed char memberIndex, signed char* outMembers, signed char* outCount);
extern "C" int IsOnLadder_02039d7c(char* object);
extern "C" LocalWireless_0202c1a4* func_0202ae18();
extern "C" GameObject* GetPlayerByIndex_0200fee0(GameState* gameState, int index);
extern "C" char* GetZone3D_02012fe4();
extern "C" int IsQuestersRestZone_020981e4(int questersRest, int zoneId);
extern "C" GameObject* GetCompanionByIndex_0200ff58(GameState* gameState, int index);
extern "C" int GetLeaderObjectIndex_020546a8(void* companion);
extern "C" int func_ov017_02190818(int arg0);
extern "C" int GetPartyLeaderObjectIndex_02039888(void* object);
extern "C" int IsControllable_02039820(void* object);
extern "C" int IsControlRequested_02039828(void* object);
extern "C" int GetObjectZeroAndCompanionIndices_02010038(GameState* gameState, unsigned char* outMemberObjectIndices);
extern "C" int IsPerformingGesture_020535c8(signed char* gameObject);
extern "C" void StopGesture_020531f0(void* gameObject);
extern "C" int GetFollowLineIndex_02039874(void* object);
extern "C" unsigned char GetOwnPartyLeaderObjectIndex_020100b0(GameState* gameState);
extern "C" void ClearRemoteLeaderFlag_020340f4(unsigned char* object);
extern "C" void SetFollowedObjectIndex_02039858(unsigned char*, int);
extern "C" void EnablePlayerControl_020397c0(void* object);
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3* object, int standStill);
extern "C" void ClearFadeInOnMove_02039d58(unsigned char* object);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" int GetOwnProtagonistObjectIndex_0202c1a4(LocalWireless_0202c1a4* wireless);
extern "C" void SetRemoteLeaderFlag_020340e4(unsigned char* object);
extern "C" void ResetFollowTrail_02039d24(unsigned char* object);
extern "C" void SetFollowLineIndex_0203986c(unsigned char*, int);
extern "C" void SetPartyLeaderObjectIndex_02039880(unsigned char*, int);
extern "C" void func_020398a4(unsigned char* arg0);
extern "C" void SetFacingInstantly_02033874(Struct_02033834* object, int angle);
extern "C" void SetPartyMemberPanelRedrawMask_0202006c(unsigned char* subScreenDisplay, int memberIndex);

#if defined(jpn)
#define data_ov017_021d61dc data_ov017_021d662c
#endif
extern Struct_ov017_021d61dc data_ov017_021d61dc;

// USA: OrderPartyFollowers_ov017_02190884
extern "C" ARM void OrderPartyFollowers_ov017_02190884(int leaderIndex, int* partyOrder, int* partyCount, int resumeFollowing, int updatePlayerControl, int clearFollowTrails) {
    GameState* gameState = GameState::GetInstance();

    if (func_02046708(func_020d6c00(), 0x2000) != 0) {
        unsigned char* party = (unsigned char*)GetParty_02010828(gameState);
        int i;
        for (i = 0; i < party[0xf7c]; i++) {
            partyOrder[i] = (party + i)[0xf78];
        }
        *partyCount = party[0xf7c];
        return;
    }

    signed char count;
    signed char members[6];
    unsigned char memberIndices[5];
    count = 0;
    GetLeaderGroupOfMember_020dc548((signed char)leaderIndex, members, &count);
    for (int i = 0; i < count; i++) {
        GameObject* partyMember = gameState->GetPartyMemberByIndex(members[i]);
        if (partyMember != NULL && IsOnLadder_02039d7c((char*)partyMember) != 0) {
            return;
        }
    }

    LocalWireless_0202c1a4* wireless = func_0202ae18();
    GameResources* gameResources = GetGameResources();
    if (gameResources == NULL) {
        return;
    }
    Struct_ov017_02190884_2* leader = (Struct_ov017_02190884_2*)GetPlayerByIndex_0200fee0(gameState, leaderIndex);
    if (leader == NULL) {
        return;
    }

    char* zone = GetZone3D_02012fe4();
    int isQuestersRest = 0;
    int isOtherPartyLeader;
    GameObject* part;
    if (IsQuestersRestZone_020981e4((int)((Zone3D*)zone)->unk_840, *(unsigned short*)zone)) {
        isQuestersRest = 1;
    }

    int livingIndices[4];
    int deadIndices[4];
    int livingCount = 0;
    int deadCount = 0;
    Struct_ov017_02190884_3* battleManager = (Struct_ov017_02190884_3*)gameResources->unknown_ptr_3718;
    Struct_ov017_02190884_3* eventTask = (Struct_ov017_02190884_3*)gameResources->unknown_ptr_array_371c[6];
    Struct_ov017_02190884_3* joinTask = (Struct_ov017_02190884_3*)gameResources->unknown_ptr_array_3afc[13];
    if (!(leader->pStatus_130_->statusFlags_0_ & 1)) {
        livingIndices[livingCount++] = leaderIndex;
    } else {
        deadIndices[deadCount++] = leaderIndex;
    }

    for (int i = 3; i >= 0; i--) {
        Struct_ov017_02190884_2* companion = (Struct_ov017_02190884_2*)GetCompanionByIndex_0200ff58(gameState, i);
        if (companion != NULL && leaderIndex == GetLeaderObjectIndex_020546a8(companion)) {
            if (!(companion->pStatus_130_->statusFlags_0_ & 1)) {
                livingIndices[livingCount++] = i;
            } else {
                deadIndices[deadCount++] = i;
            }
        }
    }

    Struct_ov017_021d61dc partySlots = data_ov017_021d61dc;
    int* cursor = livingIndices;
    for (int i = 0; i < livingCount; i++, cursor++) {
        Struct_ov017_02190884_2* companion = (Struct_ov017_02190884_2*)GetCompanionByIndex_0200ff58(gameState, *cursor);
        if (companion != NULL) {
            partySlots.memberIndices_0_[companion->partyOrderIndex_2d2_] = *cursor;
        } else {
            partySlots.memberIndices_0_[0] = *cursor;
        }
    }
    cursor = deadIndices;
    for (int i = 0; i < deadCount; i++, cursor++) {
        Struct_ov017_02190884_2* companion = (Struct_ov017_02190884_2*)GetCompanionByIndex_0200ff58(gameState, *cursor);
        if (companion != NULL) {
            partySlots.memberIndices_0_[companion->partyOrderIndex_2d2_ + 4] = *cursor;
        } else {
            partySlots.memberIndices_0_[4] = *cursor;
        }
    }

    *partyCount = 0;
    cursor = partySlots.memberIndices_0_;
    for (int i = 0; i < 8; i++, cursor++) {
        if (*cursor >= 0) {
            partyOrder[(*partyCount)++] = *cursor;
        }
    }

    if (isQuestersRest != 0 && func_ov017_02190818(partyOrder[0])) {
        for (int i = 1; i < *partyCount; i++) {
            if (!func_ov017_02190818(partyOrder[i])) {
                int memberIndex = partyOrder[i];
                partyOrder[i] = partyOrder[0];
                partyOrder[0] = memberIndex;
                break;
            }
        }
    }

    GetParty_02010828(gameState);
    gameState->GetProtagonist();
    int hasControl = 1;
    GameObject* previousLeader = gameState->GetPartyMemberByIndex(GetPartyLeaderObjectIndex_02039888(leader));
    if (previousLeader != NULL) {
        if (IsControllable_02039820(previousLeader) == 0) {
            hasControl = 0;
        } else {
            hasControl = 1;
        }
        if (IsControlRequested_02039828(previousLeader) != 0) {
            hasControl = 1;
        }
    }

    if (previousLeader != NULL && partyOrder[0] != previousLeader->obj3D_.unknown_4_) {
        GameObject* companion = GetCompanionByIndex_0200ff58(gameState, leaderIndex);
        int memberCount;
        if (leaderIndex == 0 || companion != NULL) {
            memberCount = GetObjectZeroAndCompanionIndices_02010038(gameState, memberIndices);
        } else {
            memberIndices[0] = leaderIndex;
            memberCount = 1;
        }
        for (int i = 0; i < memberCount; i++) {
            GameObject* partyMember = gameState->GetPartyMemberByIndex(memberIndices[i]);
            if (partyMember != NULL && IsPerformingGesture_020535c8((signed char*)partyMember)) {
                StopGesture_020531f0(partyMember);
            }
        }
    }

    Vector3i savedPositions[4];
    int savedAngles[4];
    for (int i = 0; i < *partyCount; i++) {
        GameObject* partyMember = gameState->GetPartyMemberByIndex(partyOrder[i]);
        if (partyMember != NULL) {
            savedPositions[GetFollowLineIndex_02039874(partyMember)] = partyMember->obj3D_.position_;
            savedAngles[GetFollowLineIndex_02039874(partyMember)] = partyMember->obj3D_.rotation_.y;
        }
    }

    isOtherPartyLeader = 0;
    if (partyOrder[0] != GetOwnPartyLeaderObjectIndex_020100b0(gameState)) {
        isOtherPartyLeader = 1;
    }

    int var43;
    if (leader->unknown_c1_0_ & 2) {
        var43 = 1;
    } else {
        var43 = 0;
    }
    short chainLength = 0;
    int i = 0;
    for (; i < *partyCount; i++) {
        Struct_ov017_02190884_2* partyMember = (Struct_ov017_02190884_2*)gameState->GetPartyMemberByIndex(partyOrder[i]);
        part = gameState->GetGameObjectByIndex(partyOrder[i] * 0xc + 0x14);
        if (partyMember == NULL) {
            continue;
        }
        ClearRemoteLeaderFlag_020340f4((unsigned char*)partyMember);
        if (i == 0) {
            SetFollowedObjectIndex_02039858((unsigned char*)partyMember, -1);
            partyMember->moveAcceleration_b6_ = 0x28;
            partyMember->turnSpeed_b0_ = 0x324;
            if (updatePlayerControl != 0) {
                if (hasControl != 0) {
                    EnablePlayerControl_020397c0(partyMember);
                    partyMember->obj3D_0_.DisableFlag(0x1000000);
                } else {
                    DisablePlayerControl_020397cc((Struct_02018300_3*)partyMember, 1);
                }
            }
            ClearFadeInOnMove_02039d58((unsigned char*)partyMember);
            partyMember->obj3D_0_.SetInheritedAlpha(0x1f);
            if (IsLocalWirelessOn_0202b7d8((int*)wireless) && leaderIndex != GetOwnProtagonistObjectIndex_0202c1a4(wireless)) {
                SetRemoteLeaderFlag_020340e4((unsigned char*)partyMember);
            }
        } else {
            SetFollowedObjectIndex_02039858((unsigned char*)partyMember, partyOrder[chainLength - 1]);
            partyMember->moveAcceleration_b6_ = 0x66;
            partyMember->turnSpeed_b0_ = 0x648;
            if (clearFollowTrails != 0) {
                ResetFollowTrail_02039d24((unsigned char*)partyMember);
            }
            if (updatePlayerControl != 0) {
                DisablePlayerControl_020397cc((Struct_02018300_3*)partyMember, 1);
            }
            partyMember->obj3D_0_.EnableFlag(0x80);
        }
        SetFollowLineIndex_0203986c((unsigned char*)partyMember, i);
        partyMember->maxMoveSpeed_b4_ = 0x189;
        SetPartyLeaderObjectIndex_02039880((unsigned char*)partyMember, partyOrder[0]);
        if (resumeFollowing != 0) {
            func_020398a4((unsigned char*)partyMember);
        }
        if (eventTask->isRunning_3_ != 0) {
            if (var43 != 0) {
                partyMember->unknown_c1_0_ |= 2;
            } else {
                partyMember->unknown_c1_0_ &= ~2;
            }
        }
        if (part != NULL) {
            short partId = part->obj3D_.unknown_2_;
            if (partId != 0x2347 && partId != 0x2348 && partId != 0x2349) {
                chainLength++;
            } else if (isQuestersRest != 0) {
                partyMember->obj3D_0_.SetInheritedAlpha(0);
            } else {
                if (partyMember->obj3D_0_.GetInheritedAlpha() == 0) {
                    ClearFadeInOnMove_02039d58((unsigned char*)partyMember);
                    partyMember->obj3D_0_.SetInheritedAlpha(0x1f);
                }
                chainLength++;
            }
        } else {
            chainLength++;
        }
    }

    unsigned char lineIndex = *partyCount;
    unsigned char index = partyOrder[*partyCount - 1];
    if (leaderIndex == 0 && gameState->GetPartyMemberByIndex(0xce) != NULL) {
        Struct_ov017_02190884_2* extraFollower = (Struct_ov017_02190884_2*)gameState->GetPartyMemberByIndex(0xce);
        if (extraFollower != NULL) {
            SetFollowedObjectIndex_02039858((unsigned char*)extraFollower, index);
            extraFollower->moveAcceleration_b6_ = 0x66;
            extraFollower->turnSpeed_b0_ = 0x648;
            ResetFollowTrail_02039d24((unsigned char*)extraFollower);
            if (updatePlayerControl != 0) {
                DisablePlayerControl_020397cc((Struct_02018300_3*)extraFollower, 1);
            }
            SetFollowLineIndex_0203986c((unsigned char*)extraFollower, lineIndex);
            extraFollower->maxMoveSpeed_b4_ = 0x189;
            SetPartyLeaderObjectIndex_02039880((unsigned char*)extraFollower, partyOrder[0]);
            extraFollower->obj3D_0_.EnableFlag(0x80);
            if (resumeFollowing != 0) {
                func_020398a4((unsigned char*)extraFollower);
            }
        }
    }

    if (battleManager->isRunning_3_ != 0 || eventTask->isRunning_3_ != 0 || joinTask->isRunning_3_ != 0) {
        isOtherPartyLeader = 0;
    }
    if (isOtherPartyLeader != 0) {
        for (int i = 0; i < *partyCount; i++) {
            GameObject* partyMember = gameState->GetPartyMemberByIndex(partyOrder[i]);
            if (partyMember != NULL) {
                partyMember->obj3D_.position_ = savedPositions[i];
                SetFacingInstantly_02033874((Struct_02033834*)partyMember, savedAngles[i]);
            }
        }
    }

    if (gameResources->unknown_ptr_36d0 != NULL) {
        SetPartyMemberPanelRedrawMask_0202006c((unsigned char*)gameResources->unknown_ptr_36d0, 1);
    }
}
