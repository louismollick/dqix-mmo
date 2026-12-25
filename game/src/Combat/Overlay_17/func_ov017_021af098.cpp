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

struct LocalWireless_0202b2f0;

struct LocalWireless_0202c1a4;
struct GlobalFlags_02038598_4;
struct Struct_0205e854;
struct Struct_0205e870;

extern "C" LocalWireless_0202b2f0* func_0202ae18(void);
extern "C" void* func_0202ae24(void);
extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(LocalWireless_0202c1a4* wireless);
extern "C" void StopLocalWireless_0202b0f4(void* wireless);
extern "C" void ClearJoinRecord_ov017_02195748(unsigned char* gameResources);
extern "C" void func_ov017_02192594(unsigned char* arg0);
extern "C" void* func_0205e854(Struct_0205e854* arg0);
extern "C" int IsLocalWirelessPlayerDisconnected_0202c578(LocalWireless_0202b2f0* wireless, int protagonistObjectIndex);
extern "C" int GetLocalWirelessLinkState_0202d6a8(void);
extern "C" void* func_020d6c00(void);
extern "C" void ClearGlobalFlags_020466f4(GlobalFlags_02038598_4* globalFlags, unsigned int mask);
extern "C" int* GetNoticeQueue_020936f8(void);
extern "C" void StartNoticeQueue_020939dc(void* noticeQueue);
extern "C" void QueueNotice_02094030(int* noticeQueue, short noticeId, short arg2, signed char memberIndex);
extern "C" void SetLocalWirelessPlayerJoined_0202c1e8(LocalWireless_0202b2f0* wireless, int protagonistObjectIndex);
extern "C" void* func_0205e870(Struct_0205e870* arg0);
extern "C" void func_0205e7dc(unsigned char* arg0, int arg1);
extern "C" void func_ov017_021cc0cc(void);

struct Struct_ov017_021af098 {
    unsigned char unknown_0_;
    unsigned char isFinished_1_;
    unsigned char unknown_2_[6];
    unsigned char step_8_;
    unsigned char unknown_9_[6];
    signed char joinResult_f_;
    signed char ownProtagonistObjectIndex_10_;
    unsigned char unknown_11_;
    unsigned short waitTime_12_;
};

// USA: WaitForPlayerIndexFromHost_ov017_021af098
extern "C" ARM unsigned char WaitForPlayerIndexFromHost_ov017_021af098(Struct_ov017_021af098* task) {
    GameState* gameState = GameState::GetInstance();
    unsigned int* gameResources = (unsigned int*)GetGameResources();
    LocalWireless_0202b2f0* wireless = func_0202ae18();
    Struct_0205e854* packetQueue = (Struct_0205e854*)func_0202ae24();

    if (GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4*)wireless) == 0) {
        GetLocalWirelessPlayerRecord_0202c178(wireless, 0);
        if (g_keyManager.TestKeysPressed(2)) {
            task->joinResult_f_ = -1;
            SetFlags00((GameResources*)gameResources, 2);
            StopLocalWireless_0202b0f4(wireless);
            ClearJoinRecord_ov017_02195748((unsigned char*)gameResources);
            func_ov017_02192594((unsigned char*)gameResources);
            func_0205e854(packetQueue);
            ClearFlags00((GameResources*)gameResources, 0x40);
            task->isFinished_1_ = 1;
        } else if (IsLocalWirelessPlayerDisconnected_0202c578(wireless, 0) != 0 || GetLocalWirelessLinkState_0202d6a8() == 8) {
            ClearGlobalFlags_020466f4((GlobalFlags_02038598_4*)func_020d6c00(), 0x8020);
            int* noticeQueue = GetNoticeQueue_020936f8();
            StartNoticeQueue_020939dc(noticeQueue);
            QueueNotice_02094030(noticeQueue, 4, -1, 0);
            return 3;
        } else {
            task->waitTime_12_ = task->waitTime_12_ + gameState->GetEffectiveDeltaTime();
            if (task->waitTime_12_ > 5000) {
                task->joinResult_f_ = 0;
                SetFlags00((GameResources*)gameResources, 2);
                StopLocalWireless_0202b0f4(wireless);
                ClearJoinRecord_ov017_02195748((unsigned char*)gameResources);
                func_ov017_02192594((unsigned char*)gameResources);
                func_0205e854(packetQueue);
                ClearFlags00((GameResources*)gameResources, 0x40);
                task->isFinished_1_ = 1;
                return task->step_8_;
            }
        }
        return task->step_8_;
    }

    if (GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4*)wireless) >= 4) {
        task->joinResult_f_ = 0;
        SetFlags00((GameResources*)gameResources, 2);
        StopLocalWireless_0202b0f4(wireless);
        ClearJoinRecord_ov017_02195748((unsigned char*)gameResources);
        func_ov017_02192594((unsigned char*)gameResources);
        func_0205e854(packetQueue);
        ClearFlags00((GameResources*)gameResources, 0x40);
        task->isFinished_1_ = 1;
        return task->step_8_;
    }

    task->ownProtagonistObjectIndex_10_ = GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4*)wireless);
    SetLocalWirelessPlayerJoined_0202c1e8(wireless, GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4*)wireless));
    ClearFlags00((GameResources*)gameResources, 2);
    func_0205e870((Struct_0205e870*)packetQueue);
    func_0205e7dc((unsigned char*)packetQueue, 0x2c);
    func_0205e7dc((unsigned char*)packetQueue, 0x2a);
    func_0205e7dc((unsigned char*)packetQueue, 0x2e);
    func_0205e7dc((unsigned char*)packetQueue, 0x3d);
    func_0205e7dc((unsigned char*)packetQueue, 0x33);
    func_ov017_021cc0cc();
    task->waitTime_12_ = 0;
    return 2;
}
