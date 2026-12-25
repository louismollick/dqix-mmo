#include <globaldefs.h>
#include "GameState/GameState.h"
#include "World/ZoneResourceTree.h"

#if defined(jpn)
#define func_ov017_021b8478 func_ov017_021b8988
#endif

#if defined(jpn)
#define func_ov017_021b8468 func_ov017_021b8978
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct LocalWireless_0202b2f0;
struct LocalWireless_0202c1a4;
struct Struct_0207da94;
struct Struct_020e3544;
struct Struct_020e3b08;
struct Struct_0207959c;
struct Struct_0207958c;

extern "C" LocalWireless_0202b2f0* func_0202ae18(void);
extern "C" void func_0207dba8(void* arg0);
extern "C" void RemovePartyMember_ov017_02190264(void* gameResources, int memberIndex);
extern "C" void func_ov000_0215fb04(void* arg0, int arg1);
extern "C" void SubmitFieldMonsterDespawnVote_ov017_02192654(int playerIndex, int fieldMonsterId, int isDespawnAllowed);
extern "C" void* func_ov017_021b8468(void* arg0);
extern "C" void VectorizedMemset(void* arg0, int arg1, unsigned int arg2);

extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(LocalWireless_0202c1a4* wireless);
extern "C" unsigned char GetOwnPartyLeaderObjectIndex_020100b0(GameState* gameState);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" void ClearLocalWirelessPlayerDisconnected_0202c600(LocalWireless_0202b2f0* wireless, int protagonistObjectIndex);
extern "C" void func_0202c718(LocalWireless_0202b2f0* arg0, int arg1);
extern "C" void RemoveLocalWirelessPlayer_0202c21c(LocalWireless_0202b2f0* wireless, int protagonistObjectIndex);
extern "C" Struct_0207da94* GetBattleJoinTable_0207d78c(void);
extern "C" void func_ov017_0218d500(void* arg0);
extern "C" void RemoveMemberFromBattleJoinTable_0207da94(Struct_0207da94* record, int memberIndex);
extern "C" Struct_020e3544* GetWirelessLockTable_020e2ff8(void);
extern "C" void func_020e3544(Struct_020e3544* arg0, int arg1);
extern "C" Struct_020e3b08* GetEventSyncTable_020e3808(void);
extern "C" void func_020e3b08(Struct_020e3b08* arg0, int arg1);
extern "C" int func_0207959c(Struct_0207959c* arg0, int arg1);
extern "C" void func_0207958c(Struct_0207958c* arg0);
extern "C" void* GetBattle_ov017_021b8470(void* battleManager);
extern "C" unsigned short GetBattleManagerState_ov017_021b8480(void* battleManager);

struct Struct_ov017_021905b8 {
    char unknown_0_[6];
    signed char senderId_6_;
    unsigned char isReceivingRecord_7_;
    unsigned char byteOffset_8_;
    signed char recordIndex_9_;
};

struct Struct_ov017_021905b8_2 {
    char unknown_0_[0x16a];
    unsigned short id_16a_;
};

struct Struct_ov017_021905b8_3 {
    char unknown_0_[2];
    unsigned char isQueued_2_;
};

struct Struct_ov017_021905b8_4 {
    char unknown_0_[8];
    unsigned short battleId_8_;
};

struct Struct_ov017_021905b8_5 {
#if defined(jpn)
    char unknown_0_[0xe24];
#else
    char unknown1_0_[0xea8];
#endif
    int state_ea8_;
};

// USA: RemovePlayerFromSession_ov017_021905b8
extern "C" ARM void RemovePlayerFromSession_ov017_021905b8(GameResources* gameResources, int playerIndex, int isJoinCleared) {
    GameState* gameState = GameState::GetInstance();
    LocalWireless_0202b2f0* wireless = func_0202ae18();
    if (playerIndex <= 0) {
        return;
    }
    if (playerIndex == GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4*)wireless) || playerIndex == GetOwnPartyLeaderObjectIndex_020100b0(gameState) ||
        playerIndex == GetProtagonistObjectIndex_020100a8(gameState)) {
        ClearLocalWirelessPlayerDisconnected_0202c600(wireless, playerIndex);
        func_0202c718(wireless, playerIndex);
        return;
    }

    Struct_0207da94* battleJoinTable = GetBattleJoinTable_0207d78c();
    func_0207dba8(battleJoinTable);
    func_ov017_0218d500(gameResources);
    ClearLocalWirelessPlayerDisconnected_0202c600(wireless, playerIndex);
    func_0202c718(wireless, playerIndex);
    if (isJoinCleared) {
        RemoveLocalWirelessPlayer_0202c21c(wireless, playerIndex);
    }
    RemovePartyMember_ov017_02190264(gameResources, playerIndex);
    RemoveMemberFromBattleJoinTable_0207da94(battleJoinTable, (unsigned char)playerIndex);

#if defined(jpn)
    Struct_ov017_021905b8* receiveSlot = (Struct_ov017_021905b8*)((char*)gameState + 0x7280);
#else
    Struct_ov017_021905b8* receiveSlot = (Struct_ov017_021905b8*)((char*)gameState + 0x74c0);
#endif
    for (int i = 0; i < 3; i++, receiveSlot++) {
        if (receiveSlot->senderId_6_ == playerIndex) {
            VectorizedMemset(receiveSlot, 0, 6);
            receiveSlot->senderId_6_ = -1;
            receiveSlot->isReceivingRecord_7_ = 0;
            receiveSlot->byteOffset_8_ = 0;
            receiveSlot->recordIndex_9_ = -1;
            break;
        }
    }

    func_020e3544(GetWirelessLockTable_020e2ff8(), playerIndex);

    Struct_ov017_021905b8_3* battleManager = (Struct_ov017_021905b8_3*)gameResources->unknown_ptr_3718;
    if (battleManager->isQueued_2_ != 0) {
        void* battle = GetBattle_ov017_021b8470(battleManager);
        if (battle != NULL) {
            func_ov000_0215fb04(battle, playerIndex);
        }
    }

    for (int i = 0; i < 0x30; i++) {
        Struct_ov017_021905b8_2* fieldMonster = (Struct_ov017_021905b8_2*)gameState->GetMaybeFieldMonsterByIndex(i + 0x70);
        if (fieldMonster != NULL && func_0207959c((Struct_0207959c*)fieldMonster, playerIndex)) {
            int isDespawnAllowed;
            Struct_ov017_021905b8_3* currentBattleManager = (Struct_ov017_021905b8_3*)gameResources->unknown_ptr_3718;
            isDespawnAllowed = 1;
            if (currentBattleManager->isQueued_2_ != 0 && GetBattleManagerState_ov017_021b8480(currentBattleManager) == 0) {
                Struct_ov017_021905b8_4* battleSetup = (Struct_ov017_021905b8_4*)func_ov017_021b8478(currentBattleManager);
                if (battleSetup != NULL && battleSetup->battleId_8_ == fieldMonster->id_16a_) {
                    Struct_ov017_021905b8_5* battleScene = (Struct_ov017_021905b8_5*)func_ov017_021b8468(currentBattleManager);
                    if (battleScene != NULL && battleScene->state_ea8_ == 7) {
                        isDespawnAllowed = 0;
                    }
                }
            }
            SubmitFieldMonsterDespawnVote_ov017_02192654(GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4*)wireless), fieldMonster->id_16a_, isDespawnAllowed);
            func_0207958c((Struct_0207958c*)fieldMonster);
        }
    }

    func_020e3b08(GetEventSyncTable_020e3808(), playerIndex);
}
