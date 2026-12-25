#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_020c9be0 func_020cb6ac
#endif


struct Struct_02018300_3;
struct GlobalFlags_02038598_4;

struct Struct_ov017_021b848c {
    unsigned char unknown_0_[0x8e49];
    unsigned char surpriseSide_8e49_;
};

struct Struct_ov017_021b848c_2 {
    unsigned char unknown_0_[0x1c];
    unsigned char battleSetup_1c_[2];
    unsigned short battleZoneId_1e_;
    unsigned char unknown_20_[4];
    unsigned short battleId_24_;
    unsigned char unknown_26_[2];
    int scriptedBattleId_28_;
    unsigned char unknown_2c_[0x46 - 0x2c];
    unsigned char ownerObjectIndex_46_;
    unsigned char unknown_47_;
    int isJoiningLate_48_;
    unsigned char unknown_4c_[0x51 - 0x4c];
    unsigned char surpriseSide_51_;
    unsigned char unknown_52_[0x6b0 - 0x52];
    Struct_ov017_021b848c* pBattle_6b0_;
    unsigned short state_6b4_;
    unsigned char unknown_6b6_[2];
    int unknown_6b8_;
    unsigned char unknown_6bc_[0x6c6 - 0x6bc];
    unsigned char unknown_6c6_;
};

extern "C" int GetMessageWindow_020421a0();
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" void EndBattleAndNotifyPlayers_ov017_021c9c64(unsigned short battleId, unsigned char isFieldMonsterKept);
extern "C" void func_ov017_021c8b78(unsigned short arg0);
extern "C" void* func_020d6c00(void);
extern "C" void ClearGlobalFlags_020466f4(GlobalFlags_02038598_4* globalFlags, unsigned int mask);
extern "C" void SetGlobalFlags_020466e4(unsigned int* globalFlags, unsigned int mask);
extern "C" void DisablePlayerControl_020397cc(struct Struct_02018300_3* object, int standStill);
extern "C" void AddPartyMemberToBattle_020a35cc(unsigned char* battleSetup, unsigned char partyMemberIndex);
extern "C" int IsPartyMemberInBattle_020a35e0(unsigned char* battleSetup, unsigned char partyMemberIndex);
extern "C" void func_020c9be0(void);
extern "C" void func_ov017_021c3f70(unsigned short arg0);

// USA: StartBattleWithMembers_ov017_021b848c
extern "C" ARM void StartBattleWithMembers_ov017_021b848c(Struct_ov017_021b848c_2* battleManager, signed char* joinedMembers, int ownerObjectIndex, int isJoiningLate,
                                         unsigned short battleZoneId, signed char surpriseSide, int isStartMessageShown, int scriptedBattleId) {
    GameState* gameState = GameState::GetInstance();
    GetMessageWindow_020421a0();
    unsigned short state = battleManager->state_6b4_;
    if (state == 4 || state == 6 || state == 0) return;
    if (joinedMembers[GetProtagonistObjectIndex_020100a8(gameState)] == 0) return;

    int isValidOwnerIndex = ownerObjectIndex >= 0 && ownerObjectIndex <= 3;
    if (!isValidOwnerIndex || joinedMembers[ownerObjectIndex] == 0 || gameState->GetGameObjectByIndex(ownerObjectIndex) == NULL) {
        EndBattleAndNotifyPlayers_ov017_021c9c64(battleManager->battleId_24_, 0);
        func_ov017_021c8b78(battleManager->battleId_24_);
        battleManager->state_6b4_ = 5;
        return;
    }

    void* globalFlags = func_020d6c00();
    ClearGlobalFlags_020466f4((GlobalFlags_02038598_4*)globalFlags, 0x200);
    SetGlobalFlags_020466e4((unsigned int*)globalFlags, 0x40000);
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    if (currentLeader != NULL) {
        DisablePlayerControl_020397cc((struct Struct_02018300_3*)currentLeader, 1);
        *(unsigned short*)((char*)currentLeader + 0xb2) = 0;
    }
    if (joinedMembers[0] != 0 && gameState->GetGameObjectByIndex(0) != NULL) {
        AddPartyMemberToBattle_020a35cc(battleManager->battleSetup_1c_, 0);
    }
    if (joinedMembers[1] != 0 && gameState->GetGameObjectByIndex(1) != NULL) {
        AddPartyMemberToBattle_020a35cc(battleManager->battleSetup_1c_, 1);
    }
    if (joinedMembers[2] != 0 && gameState->GetGameObjectByIndex(2) != NULL) {
        AddPartyMemberToBattle_020a35cc(battleManager->battleSetup_1c_, 2);
    }
    if (joinedMembers[3] != 0 && gameState->GetGameObjectByIndex(3) != NULL) {
        AddPartyMemberToBattle_020a35cc(battleManager->battleSetup_1c_, 3);
    }
    battleManager->ownerObjectIndex_46_ = ownerObjectIndex;
    if (IsPartyMemberInBattle_020a35e0(battleManager->battleSetup_1c_, battleManager->ownerObjectIndex_46_) == 0) func_020c9be0();
    if (isJoiningLate == 0) GetProtagonistObjectIndex_020100a8(gameState);
    battleManager->isJoiningLate_48_ = isJoiningLate;
    battleManager->battleZoneId_1e_ = battleZoneId;
    if (scriptedBattleId >= 0) battleManager->scriptedBattleId_28_ = scriptedBattleId;
    if (surpriseSide > -1) {
        battleManager->surpriseSide_51_ = surpriseSide;
        if (battleManager->pBattle_6b0_ != NULL) battleManager->pBattle_6b0_->surpriseSide_8e49_ = surpriseSide;
    }
    func_ov017_021c3f70(battleManager->battleId_24_);
    if (ownerObjectIndex != GetProtagonistObjectIndex_020100a8(gameState)) {
        if (isStartMessageShown != 0) battleManager->unknown_6c6_ = 1;
        battleManager->unknown_6b8_ = 0;
        battleManager->state_6b4_ = 4;
    } else {
        battleManager->state_6b4_ = 6;
    }
}
