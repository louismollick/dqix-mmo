#include <globaldefs.h>
#include "Combat/SearchEntry.h"
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct LocalWireless_0202b2f0;
struct LocalWireless_0202c1a4;

struct LocalWireless_0202b2f0 {
    char unknown_0_[0xfc0];
    int unknown_fc0_;
};

struct Struct_ov017_021b11d8 {
    char unknown_0_[6];
    signed char senderId_6_;
    unsigned char isReceivingRecord_7_;
    unsigned char byteOffset_8_;
    signed char recordIndex_9_;
};

struct Struct_ov017_021b11d8_2 {
    unsigned char unknown_0_[1];
    unsigned char isFinished_1_;
    unsigned char unknown_2_[6];
    unsigned char step_8_;
    unsigned char ownProtagonistObjectIndex_9_;
    unsigned char remainingPlayerMask_a_;
    unsigned char unknown_b_;
    unsigned short elapsedTime_c_;
};

extern "C" void* func_0202ae18(void);
extern "C" void EndLocalWirelessSession_ov017_021c37a4(void);
extern "C" void SendBattleRecords_ov017_021d1118(int recipientIndex, int sectionMask, int isForStoredRecords, int arg3);
extern "C" void SendBattleRecordsRequest_ov017_021d1014(int recipientIndex, int isForStoredRecords, int isPlayerIdRequested);
extern "C" void SendJoinLeaveProgress_ov017_021d0b30(int progressCode, int joiningPlayerIndex, int joiningPlayerName);
extern "C" void SendNotice_ov017_021d1810(int, int, signed char);
extern "C" int SetLocalWirelessPlayerOutOfParty_0202c660(LocalWireless_0202b2f0* wireless, int protagonistObjectIndex);
extern "C" int IsLocalWirelessPlayerJoined_0202c1c0(LocalWireless_0202b2f0* wireless, int protagonistObjectIndex);
extern "C" int IsLocalWirelessPlayerConnected_0202bd34(LocalWireless_0202b2f0* wireless, int protagonistObjectIndex);
extern "C" int func_0202c648(int* arg0);
extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(LocalWireless_0202c1a4* wireless);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" int RemoveDepartedPlayer_ov017_02195658(GameResources* gameResources);

// USA: UpdatePlayerLeaveTask_ov017_021b11d8
extern "C" ARM void UpdatePlayerLeaveTask_ov017_021b11d8(void* task, void* queue) {
    Struct_ov017_021b11d8_2* leaveTask = (Struct_ov017_021b11d8_2*)task;
    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetGameResources();
    LocalWireless_0202b2f0* wireless = (LocalWireless_0202b2f0*)func_0202ae18();
    unsigned char step = leaveTask->step_8_;
    if (step == 0) {
        leaveTask->ownProtagonistObjectIndex_9_ = (unsigned char)GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4*)wireless);
        leaveTask->remainingPlayerMask_a_ = 0;
        for (int i = 0; i < 4; i++) {
            if (i != leaveTask->ownProtagonistObjectIndex_9_) {
                if (IsLocalWirelessPlayerJoined_0202c1c0(wireless, i) != 0) {
                    leaveTask->remainingPlayerMask_a_ |= (1 << i);
                }
            }
        }
        SendNotice_ov017_021d1810(2, -1, (signed char)GetProtagonistObjectIndex_020100a8(gameState));
        SendBattleRecords_ov017_021d1118(-1, 1, 1, 2);
        SendBattleRecordsRequest_ov017_021d1014(-1, 1, 0);
        leaveTask->step_8_++;
        return;
    }
    if (step == 1) {
#if defined(jpn)
        Struct_ov017_021b11d8* receiveSlot = (Struct_ov017_021b11d8*)((char*)GameState::GetInstance() + 0x7280);
#else
        Struct_ov017_021b11d8* receiveSlot = (Struct_ov017_021b11d8*)((char*)GameState::GetInstance() + 0x74c0);
#endif
        for (int i = 0; i < 3; i++, receiveSlot++) {
            if (receiveSlot->senderId_6_ < 4) {
                continue;
            }
            if (receiveSlot->isReceivingRecord_7_ != 0 || receiveSlot->byteOffset_8_ != 0) {
                return;
            }
            if (receiveSlot->recordIndex_9_ >= 0) {
                return;
            }
        }
        leaveTask->step_8_++;
        return;
    }
    if (step == 2) {
        SendJoinLeaveProgress_ov017_021d0b30(9, 0, 0);
        SetLocalWirelessPlayerOutOfParty_0202c660(wireless, 0);
        leaveTask->step_8_++;
        return;
    }
    if (step != 3) {
        return;
    }
    if (func_0202c648((int*)wireless) != 0) {
        goto done;
    }
    {
        int departedPlayerIndex = RemoveDepartedPlayer_ov017_02195658(gameResources);
        if (departedPlayerIndex > 0) {
            leaveTask->remainingPlayerMask_a_ &= ~(1 << departedPlayerIndex);
        }
    }
    if (wireless->unknown_fc0_ == 0) {
        for (int i = 1; i < 4; i++) {
            if ((leaveTask->remainingPlayerMask_a_ & (1 << i)) != 0) {
                if (IsLocalWirelessPlayerConnected_0202bd34(wireless, i) == 0) {
                    leaveTask->remainingPlayerMask_a_ &= ~(1 << i);
                }
            }
        }
    }
    for (int i = 0; i < 4; i++) {
        if ((leaveTask->remainingPlayerMask_a_ & (1 << i)) != 0) {
            Struct_0202b2f0_2* playerRecord = GetLocalWirelessPlayerRecord_0202c178(wireless, i);
            if (playerRecord == 0) {
                continue;
            }
            int ownObjectBit = 1 << leaveTask->ownProtagonistObjectIndex_9_;
            unsigned short memberObjectMask = playerRecord->memberObjectMask_2_1_;
            if ((memberObjectMask & ownObjectBit) != 0) {
                return;
            }
        }
    }
    if (leaveTask->elapsedTime_c_ >= 0x3e8) {
        goto done;
    }
    if (wireless->unknown_fc0_ != 0) {
        return;
    }
    leaveTask->elapsedTime_c_ += gameState->GetEffectiveDeltaTime();
    return;
done:
    EndLocalWirelessSession_ov017_021c37a4();
    leaveTask->isFinished_1_ = 1;
}
