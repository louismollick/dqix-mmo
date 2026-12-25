#include <globaldefs.h>
#include "GameState/GameState.h"
#include "World/Object3D.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_ov017_021b8478 func_ov017_021b8988
#endif

#if defined(jpn)
#define func_ov017_021b8468 func_ov017_021b8978
#endif

struct Struct_ov017_021c9954 {
    Object3D obj3D_0_;
    char unknown_ac_[0x17d - 0xac];
    unsigned char unknown_17d_0_ : 7;
    unsigned char isJoinAttempted_17d_7_ : 1;
};

struct Struct_ov017_021c9954_2 {
    char unknown_0_[3];
    unsigned char isRunning_3_;
};

struct Struct_ov017_021c9954_3 {
    char unknown_0_[8];
    unsigned short fieldMonsterId_8_;
};

struct Struct_ov017_021c9954_4 {
    char unknown_0_[4];
    unsigned short battleId_4_;
};

struct Struct_ov017_021c9954_5 {
    char unknown_0_[2];
    unsigned char isQueued_2_;
};

struct Struct_ov017_021c9954_6 {
    unsigned short battleId_0_;
    unsigned short scriptedBattleId_2_;
};

struct Struct_ov017_021c9954_7 {
#if defined(jpn)
    char unknown_0_[0x3508];
#else
    char unknown1_0_[0x3718];
#endif
    Struct_ov017_021c9954_2* pBattleManager_3718_;
#if defined(jpn)
    char unknown_350c_[0x3978 - 0x350c];
#else
    char unknown_371c_[0x3b98 - 0x371c];
#endif
    Struct_ov017_021c9954_5* pBattleRequestTask_3b98_;
#if defined(jpn)
    char unknown_397c_[0x41fe - 0x397c];
#else
    char unknown_3b9c_[0x44ae - 0x3b9c];
#endif
    Struct_ov017_021c9954_6 pendingBattle_44ae_;
};

extern "C" void CancelBattleJoin_ov017_021b86f8(Struct_ov017_021c9954_2* battleManager, int battleId, int isMessageShown, int isFieldMonsterKept);
extern "C" void InitFieldMonster_02076a8c(void* monster);
extern "C" Struct_ov017_021c9954_3* func_ov017_021b8478(Struct_ov017_021c9954_2* arg0);
extern "C" Struct_ov017_021c9954_3* func_ov017_021b8468(Struct_ov017_021c9954_2* arg0);
extern "C" void func_ov000_02163778(void* arg0);
extern "C" void GetLeaderGroupOfMember_020dc548(signed char memberIndex, signed char* outMembers, signed char* outCount);
extern "C" void AttachPartyMemberWeapon_ov017_021917f0(int memberIndex, int isHeld);
extern "C" Struct_ov017_021c9954* FindFieldMonsterById_ov017_021a278c(void* gameResources, int fieldMonsterId);
extern "C" void ClearPartyBattleId_ov017_021c98f4(int battleId, int isForced);
extern "C" void SetFieldMonsterState_02076ccc(void* monster, int state);
extern "C" Struct_ov017_021c9954_4* func_ov017_021a7c8c(void* arg0);
extern "C" void func_ov017_021a7c1c(unsigned char* arg0);

// USA: EndBattle_ov017_021c9954
extern "C" ARM void EndBattle_ov017_021c9954(int battleId, int arg1, int isFieldMonsterKept, int memberIndex) {
    GameState::GetInstance();
    Struct_ov017_021c9954_7* gameResources = (Struct_ov017_021c9954_7*)GetGameResources();
    Struct_ov017_021c9954* monster;
    Struct_ov017_021c9954_2* battleManager = gameResources->pBattleManager_3718_;
    CancelBattleJoin_ov017_021b86f8(battleManager, battleId, 1, isFieldMonsterKept);

    monster = FindFieldMonsterById_ov017_021a278c(gameResources, battleId);
    if (monster != 0 && isFieldMonsterKept == 0) {
        InitFieldMonster_02076a8c(monster);
        monster->obj3D_0_.MakeHidden();
    }
    ClearPartyBattleId_ov017_021c98f4(battleId, 0);

    if (arg1 != 0) {
        Struct_ov017_021c9954_3* battleSetup = func_ov017_021b8478(battleManager);
        Struct_ov017_021c9954_3* battleScene = func_ov017_021b8468(battleManager);
        if (battleScene != 0 && battleSetup != 0 && battleSetup->fieldMonsterId_8_ == battleId) {
            func_ov000_02163778(battleScene);
        }
    }

    Struct_ov017_021c9954_6* pendingBattle = &gameResources->pendingBattle_44ae_;
    if (gameResources->pendingBattle_44ae_.battleId_0_ == battleId) {
        pendingBattle->battleId_0_ = 0;
        pendingBattle->scriptedBattleId_2_ = 0;
    }

    if (monster != 0 && isFieldMonsterKept != 0) {
        SetFieldMonsterState_02076ccc(monster, 1);
        monster->isJoinAttempted_17d_7_ = 0;
    }

    Struct_ov017_021c9954_5* battleRequestTask = gameResources->pBattleRequestTask_3b98_;
    if (battleRequestTask->isQueued_2_ != 0) {
        Struct_ov017_021c9954_4* request = func_ov017_021a7c8c(battleRequestTask);
        if (request->battleId_4_ == battleId) {
            func_ov017_021a7c1c((unsigned char*)battleRequestTask);
        }
    }

    if (memberIndex > -1 && battleManager->isRunning_3_ == 0) {
        signed char memberCount;
        signed char memberIndices[7];
        GetLeaderGroupOfMember_020dc548(memberIndex, memberIndices, &memberCount);
        for (int i = 0; i < memberCount; i++) {
            AttachPartyMemberWeapon_ov017_021917f0(memberIndices[i], 0);
        }
    }
}
