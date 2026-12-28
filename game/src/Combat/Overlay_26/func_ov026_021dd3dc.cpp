#include <globaldefs.h>
#include "GameState/GameState.h"


struct Struct_ov000_02161e30;
struct Struct_ov000_0217e870_2;
struct Struct_ov026_021d8ba0_4;
struct LocalWireless_0202b2f0;
struct Struct_02010088;
struct Struct_ov026_021dc8fc_4;

struct Struct_ov026_021d8ba0_6 {
    char unknown_0_[0x1c];
    signed char commandType_1c_;
};

struct Struct_ov026_021dd3dc_2 {
    char unknown_0_[0x14];
    unsigned int statusFlags_14_;
};

struct Struct_ov017_021af66c_5 {
    char unknown_0_[0x138];
    Struct_ov026_021dd3dc_2* pCurrentStats_138_;
};

struct Struct_ov026_021de6cc {
    short combatantIndices_0_[4];
};

struct Struct_ov026_021dd3dc {
    char unknown_0_[0x48];
};

struct Struct_ov000_021643d4_3 {
    char unknown_0_[0x68];
    Struct_ov026_021dd3dc unknown_68_;
};

extern "C" const Struct_ov026_021de6cc gInitialPartyCombatantIndices_ov026_021de6cc;
extern "C" const Struct_ov026_021de6cc data_ov026_021de6d4;

extern "C" LocalWireless_0202b2f0* func_0202ae18();
extern "C" int GetUnwinnableBattleKind_ov000_0215fc60(char*);
extern "C" int IsLocalWirelessOn_0202b7d8(int*);
extern "C" int IsPartyMemberInBattle_020a35e0(unsigned char*, unsigned char);
extern "C" GameObject* GetCompanionByIndex_0200ff58(GameState*, int);
extern "C" Struct_ov026_021d8ba0_6* FindPartyMemberPanel_ov026_021dae60(Struct_ov026_021d8ba0_4*, int);
extern "C" int IsLocalWirelessPlayerJoined_0202c1c0(LocalWireless_0202b2f0*, int);
extern "C" int GetLeaderObjectIndex_020546a8(void*);
extern "C" int IsDead_02010088(Struct_02010088*);
extern "C" int func_ov026_021dce1c(Struct_ov026_021dc8fc_4*);
extern "C" int IsAsleep_020882f8(unsigned char*);
extern "C" int RollFleeSuccess_ov000_0215f7a8(Struct_ov000_02161e30*, short*, unsigned char);
extern "C" int CollectPartyCombatantIndices_ov000_0215e9fc(Struct_ov000_02161e30*, short*, int, int);
extern "C" void GetBattleRecords_020ac4c0(void*);
extern "C" void func_020a0780(struct Struct_020a0780*, unsigned int);
extern "C" void func_020a0068(struct Struct_020a0068*, unsigned int);
extern "C" void func_020a07b0(struct Struct_020a07b0*, unsigned int);
extern "C" void func_020a00a4(struct Struct_020a00a4*, unsigned int);
extern "C" void SetBattleRecords_020ac494(void*);

// Only Heroes skipped by Continue abstain. A submitted vote still counts after disconnect.
extern unsigned int suspendedHeroes;

// USA: ResolveFleeAttempt_ov026_021dd3dc
extern "C" ARM int ResolveFleeAttempt_ov026_021dd3dc(Struct_ov000_02161e30* battle, Struct_ov000_0217e870_2* battleSetup, Struct_ov026_021d8ba0_4* battleUI) {
    Struct_ov026_021de6cc joinedMemberIndices;
    Struct_ov026_021de6cc ableMemberIndices;
    short battleMemberIndices[4];
    int playerChoices[4];
    Struct_ov000_021643d4_3 battleRecords;
    GameState* gameState = GameState::GetInstance();
    LocalWireless_0202b2f0* wireless = func_0202ae18();
    int memberIndex;
    int result;
    int choiceCount = 0;
    if (GetUnwinnableBattleKind_ov000_0215fc60((char*)battle) != 0) {
        return 1;
    }
    if (IsLocalWirelessOn_0202b7d8((int*)wireless) == 0 ||
        (!(suspendedHeroes & 1) && IsPartyMemberInBattle_020a35e0((unsigned char*)battleSetup, 0))) {
        result = 0;
        for (memberIndex = 0; memberIndex < 4; memberIndex++) {
            if (!IsPartyMemberInBattle_020a35e0((unsigned char*)battleSetup, memberIndex)) continue;
            if (memberIndex != 0 && !GetCompanionByIndex_0200ff58(gameState, memberIndex)) continue;
            Struct_ov026_021d8ba0_6* panel = FindPartyMemberPanel_ov026_021dae60(battleUI, memberIndex);
            if (!panel) continue;
            if (panel->commandType_1c_ == 6) {
                result = 1;
                break;
            }
        }
        if (result == 0) {
            for (memberIndex = 0; memberIndex < 4; memberIndex++) {
                if (!IsPartyMemberInBattle_020a35e0((unsigned char*)battleSetup, memberIndex)) continue;
                if (memberIndex != 0 && !GetCompanionByIndex_0200ff58(gameState, memberIndex)) continue;
                GameObject* combatant = gameState->GetCombatantByIndex(memberIndex);
                if (!combatant) continue;
                if ((((Struct_ov017_021af66c_5*)combatant)->pCurrentStats_138_->statusFlags_14_ & 0x80019) == 0) {
                    result = 2;
                    break;
                }
            }
        }
        playerChoices[choiceCount] = result;
        choiceCount++;
    }
    if (IsLocalWirelessOn_0202b7d8((int*)wireless)) {
        for (memberIndex = 1; memberIndex < 4; memberIndex++) {
            if (suspendedHeroes & (1u << memberIndex)) continue;
            if (!IsPartyMemberInBattle_020a35e0((unsigned char*)battleSetup, memberIndex)) continue;
            if (GetCompanionByIndex_0200ff58(gameState, memberIndex)) continue;
            GameObject* playerMember = gameState->GetCombatantByIndex(memberIndex);
            if (!playerMember) continue;
            Struct_ov026_021d8ba0_6* playerPanel = FindPartyMemberPanel_ov026_021dae60(battleUI, memberIndex);
            if (!playerPanel) continue;
            int playerChoice = 0;
            if (playerPanel->commandType_1c_ == 6) {
                playerChoice = 1;
            } else if ((((Struct_ov017_021af66c_5*)playerMember)->pCurrentStats_138_->statusFlags_14_ & 0x80019) == 0) {
                playerChoice = 2;
            }
            playerChoices[choiceCount] = playerChoice;
            choiceCount++;
        }
    }
    int isAnyoneFleeing = 0;
    for (int i = 0; i < choiceCount; i++) {
        if (playerChoices[i] == 1) isAnyoneFleeing = 1;
    }
    if (isAnyoneFleeing) {
        for (int i = 0; i < choiceCount; i++) {
            if (playerChoices[i] == 2) return 4;
        }
    }
    result = 1;
    for (int i = 0; i < choiceCount; i++) {
        if (playerChoices[i] == 1) {
            joinedMemberIndices = gInitialPartyCombatantIndices_ov026_021de6cc;
            int joinedMemberCount = 0;
            int joinedMemberIndex;
            for (joinedMemberIndex = 0; joinedMemberIndex < 4; joinedMemberIndex++) {
                if (!IsPartyMemberInBattle_020a35e0((unsigned char*)battleSetup, joinedMemberIndex)) continue;
                if (IsLocalWirelessPlayerJoined_0202c1c0(wireless, joinedMemberIndex)) {
                    joinedMemberIndices.combatantIndices_0_[joinedMemberCount] = joinedMemberIndex;
                    joinedMemberCount++;
                }
            }
            for (joinedMemberIndex = 0; joinedMemberIndex < 4; joinedMemberIndex++) {
                if (!IsPartyMemberInBattle_020a35e0((unsigned char*)battleSetup, joinedMemberIndex)) continue;
                GameObject* companion = GetCompanionByIndex_0200ff58(gameState, joinedMemberIndex);
                if (!companion) continue;
                if (IsLocalWirelessPlayerJoined_0202c1c0(wireless, GetLeaderObjectIndex_020546a8(companion))) {
                    joinedMemberIndices.combatantIndices_0_[joinedMemberCount] = joinedMemberIndex;
                    joinedMemberCount++;
                }
            }
            ableMemberIndices = data_ov026_021de6d4;
            int j;
            int ableMemberCount = 0;
            for (j = 0; j < joinedMemberCount; j++) {
                short joinedIndex = joinedMemberIndices.combatantIndices_0_[j];
                GameObject* joinedMember = gameState->GetCombatantByIndex(joinedIndex);
                if (!joinedMember) continue;
                if (IsDead_02010088((Struct_02010088*)joinedMember)) continue;
                if (func_ov026_021dce1c((Struct_ov026_021dc8fc_4*)joinedMember)) continue;
                if (IsAsleep_020882f8((unsigned char*)((Struct_ov017_021af66c_5*)joinedMember)->pCurrentStats_138_)) continue;
                if ((((Struct_ov017_021af66c_5*)joinedMember)->pCurrentStats_138_->statusFlags_14_ & 0x80000) == 0) {
                    ableMemberIndices.combatantIndices_0_[ableMemberCount] = joinedIndex;
                    ableMemberCount++;
                }
            }
            if (RollFleeSuccess_ov000_0215f7a8(battle, ableMemberIndices.combatantIndices_0_, ableMemberCount)) {
                result = 2;
            } else {
                result = 3;
            }
            break;
        }
    }
    if (result != 1) {
        GetBattleRecords_020ac4c0(&battleRecords);
        Struct_ov026_021dd3dc* var26 = &battleRecords.unknown_68_;
        func_020a0780((Struct_020a0780*)&battleRecords, 1);
        func_020a0068((Struct_020a0068*)var26, 1);
        if (result == 2) {
            int battleMemberCount = CollectPartyCombatantIndices_ov000_0215e9fc(battle, battleMemberIndices, 4, 0);
            int hasDeadMember = 0;
            for (int i = 0; i < battleMemberCount; i++) {
                GameObject* battleMember = gameState->GetCombatantByIndex(battleMemberIndices[i]);
                if (!battleMember) continue;
                if (IsDead_02010088((Struct_02010088*)battleMember)) {
                    hasDeadMember = 1;
                    break;
                }
            }
            if (!hasDeadMember) {
                func_020a07b0((Struct_020a07b0*)&battleRecords, 1);
                func_020a00a4((Struct_020a00a4*)var26, 1);
            }
        }
        SetBattleRecords_020ac494(&battleRecords);
    }
    return result;
}
