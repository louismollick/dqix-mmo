#include <globaldefs.h>
#include "Combat/SearchEntry.h"
#include "GameState/GameState.h"
#include "Input/Input.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct LocalWireless_0202b2f0 {
    char unknown_0_[0xfc0];
    int unknown_fc0_;
};

struct LocalWireless_0202c1a4;
struct GlobalFlags_02038598_4;
struct Struct_0205e854;

extern "C" LocalWireless_0202b2f0* func_0202ae18(void);
extern "C" void* func_0202ae24(void);
extern "C" int IsLocalWirelessPlayerDisconnected_0202c578(LocalWireless_0202b2f0* wireless, int protagonistObjectIndex);
extern "C" int GetLocalWirelessLinkState_0202d6a8(void);
extern "C" void* func_020d6c00(void);
extern "C" void ClearGlobalFlags_020466f4(GlobalFlags_02038598_4* globalFlags, unsigned int mask);
extern "C" int* GetNoticeQueue_020936f8(void);
extern "C" void StartNoticeQueue_020939dc(void* noticeQueue);
extern "C" void QueueNotice_02094030(int*, short, short, signed char);
extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(LocalWireless_0202c1a4* wireless);
extern "C" int IsLocalWirelessPlayerConnected_0202bd34(LocalWireless_0202b2f0* wireless, int protagonistObjectIndex);
extern "C" void StopLocalWireless_0202b0f4(void* wireless);
extern "C" void ClearJoinRecord_ov017_02195748(unsigned char* gameResources);
extern "C" void func_ov017_02192594(unsigned char* arg0);
extern "C" void* func_0205e854(Struct_0205e854* arg0);

struct Struct_ov017_021af2f8 {
    unsigned char unknown_0_;
    unsigned char isFinished_1_;
    unsigned char unknown_2_[6];
    unsigned char step_8_;
    unsigned char unknown_9_[6];
    signed char joinResult_f_;
    signed char ownProtagonistObjectIndex_10_;
};

// USA: WaitForJoinReply_ov017_021af2f8
extern "C" ARM unsigned char WaitForJoinReply_ov017_021af2f8(Struct_ov017_021af2f8* task) {
    GameState::GetInstance();
    unsigned int* gameResources = (unsigned int*)GetGameResources();
    LocalWireless_0202b2f0* wireless = func_0202ae18();
    GetLocalWirelessPlayerRecord_0202c178(wireless, 0);
    Struct_0205e854* packetQueue = (Struct_0205e854*)func_0202ae24();

    if (IsLocalWirelessPlayerDisconnected_0202c578(wireless, 0) != 0 || GetLocalWirelessLinkState_0202d6a8() == 8) {
        ClearGlobalFlags_020466f4((GlobalFlags_02038598_4*)func_020d6c00(), 0x8020);
        int* noticeQueue = GetNoticeQueue_020936f8();
        StartNoticeQueue_020939dc(noticeQueue);
        QueueNotice_02094030(noticeQueue, 4, -1, 0);
        return 3;
    }

    int isWaiting = 0;
    if (GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4*)wireless) == 0) {
        isWaiting = 1;
    } else {
        for (int i = 0; i < 4; i++) {
            if (i == GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4*)wireless)) {
                continue;
            }
            if (IsLocalWirelessPlayerConnected_0202bd34(wireless, i) == 0) {
                continue;
            }
            Struct_0202b2f0_2* playerRecord = GetLocalWirelessPlayerRecord_0202c178(wireless, i);
            if (playerRecord == 0) {
                continue;
            }
            if (playerRecord->unknown_2_0_ == 0) {
                isWaiting = 1;
                break;
            }
        }
        if (task->ownProtagonistObjectIndex_10_ != GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4*)wireless)) {
            task->joinResult_f_ = 0;
        }
    }

    if (task->joinResult_f_ == -1 || isWaiting) {
        if (g_keyManager.TestKeysPressed(2)) {
            task->joinResult_f_ = -1;
            SetFlags00((GameResources*)gameResources, 2);
            StopLocalWireless_0202b0f4(wireless);
            ClearJoinRecord_ov017_02195748((unsigned char*)gameResources);
            func_ov017_02192594((unsigned char*)gameResources);
            func_0205e854(packetQueue);
            ClearFlags00((GameResources*)gameResources, 0x40);
            task->isFinished_1_ = 1;
        }
    } else if (task->joinResult_f_ == 1) {
        if (wireless->unknown_fc0_ == 0) {
            task->isFinished_1_ = 1;
        }
    } else {
        SetFlags00((GameResources*)gameResources, 2);
        StopLocalWireless_0202b0f4(wireless);
        ClearJoinRecord_ov017_02195748((unsigned char*)gameResources);
        func_ov017_02192594((unsigned char*)gameResources);
        func_0205e854(packetQueue);
        ClearFlags00((GameResources*)gameResources, 0x40);
        task->isFinished_1_ = 1;
    }
    return task->step_8_;
}
