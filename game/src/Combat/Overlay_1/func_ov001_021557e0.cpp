#include <globaldefs.h>
#include "Combat/ActorAction.h"
#include "GameState/GameState.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

// USA: UpdateEventSetupScriptState_ov001_021557e0

extern "C" int UpdateEventScript_ov001_02153994(void);
extern "C" void* func_0202ae18(void);
extern "C" int IsLocalWirelessGuest_0202c540(void* wireless);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
extern "C" void* GetWirelessLockTable_020e2ff8(void);
struct Struct_02033fcc;
extern "C" void PauseMovementUpdate_02033fcc(struct Struct_02033fcc* object);
extern "C" unsigned char IsOnLadder_02039d7c(char* object);
extern "C" void ResetFollowTrail_02039d24(unsigned char* object);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
struct GameState_02010834;
extern "C" void GetOwnPartyMemberObjectIndices_02010834(struct GameState_02010834* gameState, int protagonistObjectIndex, int* outMemberObjectIndices, int* outMemberCount);
extern "C" void ClearFadeInOnMove_02039d58(unsigned char* object);
extern "C" void* func_020d6c00(void);
extern "C" void* GetParty_02010828(GameState* gameState);
struct Party_02048150;
extern "C" int IsInParty_02086ef0(struct Party_02048150* party, int objectIndex);
struct Struct_0205420c;
extern "C" void func_0205420c(struct Struct_0205420c* arg0, int arg1, int arg2);
extern "C" void RefreshCombatantTint_ov017_02191f4c(int gameResources, int combatantIndex);
extern "C" void RestorePartyMemberPolygonIDs_ov017_02192400(int gameResources, int memberIndex);
extern "C" void SetGlobalFlags_020466e4(unsigned int* globalFlags, unsigned int mask);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" unsigned char GetOwnPartyLeaderObjectIndex_020100b0(GameState* gameState);
extern "C" void AttachPartyMemberWeapon_ov017_021917f0(int memberIndex, int isHeld);
extern "C" void QueueWirelessLockRequest_020e3368(unsigned char* lockTable, unsigned char lockId);
struct Struct_ov001_02154de4;
extern "C" int StartEventScriptOrQueueLoads_ov001_02154de4(struct Struct_ov001_02154de4* eventTask);

extern const char gStandAnimationName_ov001_02164bd1[];

#if defined(jpn)
#define COMBATANT_FLAGS_021557e0 0x180
#else
#define COMBATANT_FLAGS_021557e0 0x18c
#endif

struct Struct_ov001_021557e0 {
    char unknown_0_[0xc1];
    unsigned char unknown_c1_0_ : 2;
    char unknown_c2_[0x130 - 0xc2];
    unsigned int* pStatus_130_;
    char unknown_134_[COMBATANT_FLAGS_021557e0 - 0x134];
    unsigned int memberFlags_18c_;
};

struct Struct_ov001_021557e0_2 {
    char unknown_0_[0xa];
    unsigned short state_a_;
    char unknown_c_[0x12 - 0xc];
    unsigned char isSentToGuests_12_;
    char unknown_13_[0x50 - 0x13];
    unsigned short flags_50_;
#if defined(jpn)
    char unknown_52_[0xf4 - 0x52];
#else
    char unknown1_52_[0xf8 - 0x52];
#endif
    unsigned int unknown_f8_0_ : 27;
    unsigned int unknown_fb_3_ : 5;
    char unknown_fc_[0x101 - 0xfc];
    unsigned char isMainScreenFaded_101_;
    char unknown_102_[0x103 - 0x102];
    unsigned char isMemberPositionSyncBlocked_103_;
    char unknown_104_[0x116 - 0x104];
    signed char starterMemberIndex_116_;
};

extern "C" ARM int UpdateEventSetupScriptState_ov001_021557e0(struct Struct_ov001_021557e0_2* eventTask) {
    GameResources* gameResources = GetGameResources();
    if (IsBrightnessOutsideValidRange((GameResources*)gameResources, false) != 0) {
        eventTask->isMainScreenFaded_101_ = 1;
    }
    if (UpdateEventScript_ov001_02153994() != 1) {
        return eventTask->state_a_;
    }

    void* wireless = func_0202ae18();
    GameState* gameState = GameState::GetInstance();

    if (eventTask->isSentToGuests_12_ != 0 && IsLocalWirelessGuest_0202c540(wireless) != 0) {
        eventTask->isMemberPositionSyncBlocked_103_ = 1;
        if (eventTask->unknown_f8_0_ & 0x10) {
            GameObject* firstPartyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, 0);
            ((unsigned int*)((char*)firstPartyMember + COMBATANT_FLAGS_021557e0))[0] |= 2;
        }
    }

    if (eventTask->isMainScreenFaded_101_ != 0) {
        for (int i = 0; i < 4; i++) {
            GameObject* partyMember = gameState->GetPartyMemberByIndex(i);
            if (partyMember == 0) {
                continue;
            }
            PauseMovementUpdate_02033fcc((struct Struct_02033fcc*)partyMember);
            if (IsOnLadder_02039d7c((char*)partyMember) == 0 || GetLadderAction_020399a8(partyMember)->phase_1_ != 2) {
                partyMember->obj3D_.MaybeSetRegularAnimation(gStandAnimationName_ov001_02164bd1, 0x10);
            }
            ResetFollowTrail_02039d24((unsigned char*)partyMember);
            partyMember->obj3D_.EnableFlag(0x800000);
        }

        int memberObjectIndices[4];
        int memberCount;
        GetOwnPartyMemberObjectIndices_02010834((struct GameState_02010834*)gameState, GetProtagonistObjectIndex_020100a8(gameState), memberObjectIndices, &memberCount);
        for (int i = 0; i < memberCount; i++) {
            GameObject* ownPartyMember = gameState->GetPartyMemberByIndex(memberObjectIndices[i]);
            if (ownPartyMember == 0) {
                continue;
            }
            ownPartyMember->obj3D_.SetInheritedAlpha(0x1f);
            ClearFadeInOnMove_02039d58((unsigned char*)ownPartyMember);
        }

        unsigned int* globalFlags = (unsigned int*)func_020d6c00();
        void* party = GetParty_02010828(gameState);
        for (int i = 0; i < 4; i++) {
            struct Struct_ov001_021557e0* partyMemberBase = (struct Struct_ov001_021557e0*)GetPartyMemberBaseByIndex_0200ff1c(gameState, i);
            if (partyMemberBase == 0) {
                continue;
            }
            if (IsInParty_02086ef0((struct Party_02048150*)party, i) != 0) {
                func_0205420c((struct Struct_0205420c*)partyMemberBase, 1, 0);
            }
            RefreshCombatantTint_ov017_02191f4c((int)gameResources, i);
            RestorePartyMemberPolygonIDs_ov017_02192400((int)gameResources, i);
        }
        SetGlobalFlags_020466e4(globalFlags, 0x20000);
    }

    if (IsLocalWirelessOn_0202b7d8((int*)wireless) != 0 && eventTask->isSentToGuests_12_ != 0 && eventTask->starterMemberIndex_116_ < 0) {
        if (eventTask->isMainScreenFaded_101_ != 0) {
            int ownPartyLeaderObjectIndex = GetOwnPartyLeaderObjectIndex_020100b0(gameState);
            for (int i = 0; i < 4; i++) {
                if (i == ownPartyLeaderObjectIndex) {
                    continue;
                }
                struct Struct_ov001_021557e0* otherMemberBase = (struct Struct_ov001_021557e0*)GetPartyMemberBaseByIndex_0200ff1c(gameState, i);
                if (otherMemberBase == 0) {
                    continue;
                }
                otherMemberBase->unknown_c1_0_ |= 1;
                otherMemberBase->unknown_c1_0_ |= 2;
                AttachPartyMemberWeapon_ov017_021917f0(i, 0);
                if (!(*otherMemberBase->pStatus_130_ & 1)) {
                    otherMemberBase->memberFlags_18c_ |= 2;
                }
            }
        }
    } else if (eventTask->starterMemberIndex_116_ >= 0) {
        struct Struct_ov001_021557e0* starterMemberBase = (struct Struct_ov001_021557e0*)GetPartyMemberBaseByIndex_0200ff1c(gameState, eventTask->starterMemberIndex_116_);
        if (starterMemberBase != 0) {
            starterMemberBase->unknown_c1_0_ |= 1;
            starterMemberBase->unknown_c1_0_ |= 2;
            starterMemberBase->memberFlags_18c_ |= 2;
            AttachPartyMemberWeapon_ov017_021917f0(eventTask->starterMemberIndex_116_, 0);
        }
    }

    SetFlags04(gameResources, 0x1000);

    if (eventTask->flags_50_ & 0x200) {
        volatile unsigned int* mainDisplayControl = (volatile unsigned int*)0x4000000;
        *mainDisplayControl = (*mainDisplayControl & ~0x1f00) | 0x1100;
    }

    if ((eventTask->unknown_f8_0_ & 0x10) && IsNotLocalWirelessGuest_0202c508(wireless) != 0) {
        QueueWirelessLockRequest_020e3368((unsigned char*)GetWirelessLockTable_020e2ff8(), 1);
        return 0x12;
    }
    return StartEventScriptOrQueueLoads_ov001_02154de4((struct Struct_ov001_02154de4*)eventTask);
}
