#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/Vector.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_ov017_021b8478 func_ov017_021b8988
#endif

struct Queue_02038598_5;

struct Struct_ov017_021c5c5c {
    char unknown_0_[8];
    unsigned short fieldMonsterId_8_;
};

struct Struct_ov017_021c5c5c_2 {
    char unknown_0_[2];
    unsigned char isQueued_2_;
};

struct Struct_ov017_021c5c5c_3 {
    char unknown_0_;
    unsigned char isFinished_1_;
    char unknown_2_;
    unsigned char isRunning_3_;
    char unknown_4_[0x64 - 4];
    int isReturningToChurch_64_;
};

struct Struct_ov017_021c5c5c_4 {
#if defined(jpn)
    char unknown_0_[0x34ec];
#else
    char unknown1_0_[0x36fc];
#endif
    Queue_02038598_5* pTaskQueue_36fc_;
    char unknown_3700_[0x3718 - 0x3700];
    Struct_ov017_021c5c5c_2* pBattleManager_3718_;
#if defined(jpn)
    char unknown_350c_[0x38ec - 0x350c];
#else
    char unknown_371c_[0x3b0c - 0x371c];
#endif
    Struct_ov017_021c5c5c_3* pDeadPartyMenuTask_3b0c_;
    char unknown_3b10_[0x42e7 - 0x3b10];
    unsigned char unknown_42e7_;
};

struct Struct_ov017_021c5c5c_5 {
    unsigned int statusFlags_0_;
};

struct Struct_ov017_021c5c5c_6 {
    Object3D obj3D_0_;
    char unknown_ac_[0xc3 - 0xac];
    unsigned char battleCooldown_c3_;
    char unknown_c4_[0x130 - 0xc4];
    Struct_ov017_021c5c5c_5* pStatus_130_;
    char unknown_134_[0x17d - 0x134];
    unsigned char monsterFlags_17d_;
#if defined(jpn)
    char unknown_17e_[0x180 - 0x17e];
#else
    char unknown1_17e_[0x18c - 0x17e];
#endif
    unsigned int memberFlags_18c_;
};

extern "C" Struct_ov017_021c5c5c* func_ov017_021b8478(Struct_ov017_021c5c5c_2* arg0);
extern "C" Struct_ov017_021c5c5c_6* FindFieldMonsterById_ov017_021a278c(void* gameResources, int fieldMonsterId);
extern "C" unsigned char IsOnLadder_02039d7c(char* object);
extern "C" int IsTypeInQueue_02046b60(Queue_02038598_5* queue, int type);
extern "C" void func_ov017_021ab010(void* arg0, int arg1);
extern "C" int IsQueueEmpty_02046b08(void** queue);

// USA: TryJoinFieldBattle_ov017_021c5c5c
extern "C" ARM int TryJoinFieldBattle_ov017_021c5c5c(int protagonistObjectIndex, int battleId) {
    GameState* gameState = GameState::GetInstance();
    Struct_ov017_021c5c5c_4* gameResources = (Struct_ov017_021c5c5c_4*)GetGameResources();
    Struct_ov017_021c5c5c_6* currentLeader;
    Queue_02038598_5* queue = gameResources->pTaskQueue_36fc_;
    currentLeader = (Struct_ov017_021c5c5c_6*)gameState->GetUnknownGameObject();
    if (currentLeader == NULL) {
        return 0;
    }
    if (gameResources->unknown_42e7_ != 0) {
        return 0;
    }
    if (gameResources->pBattleManager_3718_->isQueued_2_ != 0) {
        Struct_ov017_021c5c5c* battleSetup = func_ov017_021b8478(gameResources->pBattleManager_3718_);
        if (battleSetup->fieldMonsterId_8_ == battleId) {
            return 1;
        }
    }
    if (!(currentLeader->pStatus_130_->statusFlags_0_ & 1) && !(currentLeader->memberFlags_18c_ & 1) && (int)currentLeader->battleCooldown_c3_ > 0) {
        return 0;
    }

    Struct_ov017_021c5c5c_6* monster = FindFieldMonsterById_ov017_021a278c(gameResources, battleId);
    if (monster == NULL) {
        return 0;
    }
    unsigned char isJoinAttempted = monster->monsterFlags_17d_ & 0x80;
    if (isJoinAttempted) {
        return 0;
    }
    monster->monsterFlags_17d_ |= 0x80;

    if (currentLeader->obj3D_0_.GetField06() != monster->obj3D_0_.GetField06()) {
        return 0;
    }
    if (IsOnLadder_02039d7c((char*)currentLeader) != 0) {
        return 0;
    }

    Vector3fix leaderPosition = currentLeader->obj3D_0_.position_;
    Vector3fix monsterPosition = monster->obj3D_0_.position_;
    if (fix32abs(leaderPosition.y - monsterPosition.y) > 0x1800) {
        return 0;
    }
    if (Vector3fix_Distance(&monsterPosition, &leaderPosition) > 0xf000) {
        return 0;
    }

    Struct_ov017_021c5c5c_3* deadPartyMenuTask = gameResources->pDeadPartyMenuTask_3b0c_;
    if (IsTypeInQueue_02046b60(queue, 0x1a) && deadPartyMenuTask->isReturningToChurch_64_ != 0) {
        return 0;
    }
    if (deadPartyMenuTask->isRunning_3_ != 0 && deadPartyMenuTask->isFinished_1_ == 0) {
        func_ov017_021ab010(deadPartyMenuTask, 0);
    } else if (!IsQueueEmpty_02046b08((void**)queue)) {
        return 0;
    }
    return 1;
}
