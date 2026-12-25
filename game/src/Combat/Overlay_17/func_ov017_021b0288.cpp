#include <globaldefs.h>
#include <std_library_functions.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct LocalWireless_0202c1a4;
struct Struct_0205e854;

struct Struct_ov017_021b0288 {
    unsigned char fromObjectIndex_0_;
    unsigned char toObjectIndex_1_;
};

struct Struct_ov017_021b0288_2 {
    char unknown_0_[0x4];
    signed char* pNext_4_;
    char unknown_8_[0x1];
    unsigned char joinRole_9_;
    unsigned char step_a_;
    char unknown_b_[0x10];
    unsigned char playerStates_1b_[4];
    char unknown_1f_[0x24];
    unsigned char movedObjectIndices_43_[4];
    unsigned char movedObjectCount_47_;
};

extern "C" LocalWireless_0202c1a4* func_0202ae18(void);
extern "C" unsigned char GetOwnProtagonistObjectIndex_0202c1a4(struct LocalWireless_0202c1a4* wireless);
extern "C" GameObject* GetCompanionByIndex_0200ff58(GameState* gameState, int index);
extern "C" void SetLeaderObjectIndex_020546a0(void* companion, int leaderObjectIndex);
extern "C" void func_ov017_021c32b0(Struct_ov017_021b0288* arg0, int arg1);
extern "C" void SetProtagonistObjectIndex_020100a0(GameState* gameState, int protagonistObjectIndex);
extern "C" void RebuildFieldPartyOrder_ov017_02191108(void* gameResources, int resumeFollowing, int updatePlayerControl, int clearFollowTrails, int recomputeCameraOffset);
extern "C" void func_ov017_021b0a7c(Struct_ov017_021b0288_2* arg0);
extern "C" void SendJoinLeaveProgress_ov017_021d0b30(int progressCode, int joiningPlayerIndex, int joiningPlayerName);
extern "C" void* func_0202ae24(void);
extern "C" void* func_0205e854(struct Struct_0205e854* arg0);

// USA: ApplyJoinPlayerStates_ov017_021b0288
extern "C" ARM int ApplyJoinPlayerStates_ov017_021b0288(Struct_ov017_021b0288_2* joinTask) {
    if (joinTask->playerStates_1b_[0] != 0) {
        if (joinTask->joinRole_9_ == 2) {
            GameObject* companion;
            int playerIndex;
            int companionIndex;
            int moveCount;
            GameResources* gameResources;
            LocalWireless_0202c1a4* wireless;
            GameState* gameState;
            unsigned char remainingStates[4];
            Struct_ov017_021b0288 objectMoves[4];
            gameState = GameState::GetInstance();
            wireless = func_0202ae18();
            gameResources = GetGameResources();
            moveCount = 0;
            objectMoves[moveCount].fromObjectIndex_0_ = 0;
            objectMoves[moveCount].toObjectIndex_1_ = GetOwnProtagonistObjectIndex_0202c1a4(wireless);
            moveCount++;
            memcpy(remainingStates, joinTask->playerStates_1b_, 4);
            for (companionIndex = 3; companionIndex >= 1; companionIndex--) {
                companion = GetCompanionByIndex_0200ff58(gameState, companionIndex);
                if (companion == 0) continue;
                for (playerIndex = 3; playerIndex >= 1; playerIndex--) {
                    if (remainingStates[playerIndex] == 3) {
                        objectMoves[moveCount].fromObjectIndex_0_ = companionIndex;
                        objectMoves[moveCount].toObjectIndex_1_ = playerIndex;
                        SetLeaderObjectIndex_020546a0(companion, GetOwnProtagonistObjectIndex_0202c1a4(wireless));
                        remainingStates[playerIndex] = 0;
                        moveCount++;
                        break;
                    }
                }
            }
            func_ov017_021c32b0(objectMoves, moveCount);
            joinTask->movedObjectCount_47_ = moveCount;
            for (int i = 0; i < moveCount; i++) {
                joinTask->movedObjectIndices_43_[i] = objectMoves[i].toObjectIndex_1_;
            }
            SetProtagonistObjectIndex_020100a0(gameState, GetOwnProtagonistObjectIndex_0202c1a4(wireless));
            int isUpdatePlayerControl = 1;
            if (joinTask->pNext_4_ != 0 && *joinTask->pNext_4_ == 10) isUpdatePlayerControl = 0;
            RebuildFieldPartyOrder_ov017_02191108(gameResources, 1, isUpdatePlayerControl, 1, 1);
        }
        func_ov017_021b0a7c(joinTask);
        SendJoinLeaveProgress_ov017_021d0b30(2, 0, 0);
        if (joinTask->joinRole_9_ != 2) return 0xb;
        func_0205e854((Struct_0205e854*)func_0202ae24());
        return 6;
    }
    return joinTask->step_a_;
}
