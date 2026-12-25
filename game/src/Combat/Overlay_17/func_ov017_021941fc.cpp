#include <globaldefs.h>
#include "Combat/SearchEntry.h"

#if defined(jpn)
enum {
    Enum_ov017_021941fc_371 = 0x16f,
    Enum_ov017_021941fc_1788 = 0x4ec,
    Enum_ov017_021941fc_1844 = 0x524,
    Enum_ov017_021941fc_17408 = 0x4100,
    Enum_ov017_021941fc_172 = 0xfc,
    Enum_ov017_021941fc_739 = 0xc3,
    Enum_ov017_021941fc_207 = 0xcb,
    Enum_ov017_021941fc_738 = 0xc2,
    Enum_ov017_021941fc_969 = 0x139,
    Enum_ov017_021941fc_737 = 0xc1,
    Enum_ov017_021941fc_1052 = 0x16c,
    Enum_ov017_021941fc_741 = 0xc5,
    Enum_ov017_021941fc_752 = 0xd0,
    Enum_ov017_021941fc_798 = 0xfe,
    Enum_ov017_021941fc_2816 = 0x8e0,
    Enum_ov017_021941fc_2864 = 0x910,
    Enum_ov017_021941fc_348 = 0x150,
    Enum_ov017_021941fc_352 = 0x154,
    Enum_ov017_021941fc_364 = 0x160,
    Enum_ov017_021941fc_2860 = 0x90c,
    Enum_ov017_021941fc_1816 = 0x508,
    Enum_ov017_021941fc_2908 = 0x93c,
    Enum_ov017_021941fc_2812 = 0x8dc,
    Enum_ov017_021941fc_2828 = 0x8ec,
    Enum_ov017_021941fc_2832 = 0x8f0,
    Enum_ov017_021941fc_2852 = 0x904,
    Enum_ov017_021941fc_2856 = 0x908,
    Enum_ov017_021941fc_2952 = 0x968,
    Enum_ov017_021941fc_3004 = 0x99c,
    Enum_ov017_021941fc_1804 = 0x4fc,
    Enum_ov017_021941fc_85 = 0x35,
    Enum_ov017_021941fc_17152 = 0x4100,
    Enum_ov017_021941fc_178 = 0xa6,
    Enum_ov017_021941fc_853 = 0x135,
};
#else
enum {
    Enum_ov017_021941fc_371 = 0x173,
    Enum_ov017_021941fc_1788 = 0x6fc,
    Enum_ov017_021941fc_1844 = 0x734,
    Enum_ov017_021941fc_17408 = 0x4400,
    Enum_ov017_021941fc_172 = 0xac,
    Enum_ov017_021941fc_739 = 0x2e3,
    Enum_ov017_021941fc_207 = 0xcf,
    Enum_ov017_021941fc_738 = 0x2e2,
    Enum_ov017_021941fc_969 = 0x3c9,
    Enum_ov017_021941fc_737 = 0x2e1,
    Enum_ov017_021941fc_1052 = 0x41c,
    Enum_ov017_021941fc_741 = 0x2e5,
    Enum_ov017_021941fc_752 = 0x2f0,
    Enum_ov017_021941fc_798 = 0x31e,
    Enum_ov017_021941fc_2816 = 0xb00,
    Enum_ov017_021941fc_2864 = 0xb30,
    Enum_ov017_021941fc_348 = 0x15c,
    Enum_ov017_021941fc_352 = 0x160,
    Enum_ov017_021941fc_364 = 0x16c,
    Enum_ov017_021941fc_2860 = 0xb2c,
    Enum_ov017_021941fc_1816 = 0x718,
    Enum_ov017_021941fc_2908 = 0xb5c,
    Enum_ov017_021941fc_2812 = 0xafc,
    Enum_ov017_021941fc_2828 = 0xb0c,
    Enum_ov017_021941fc_2832 = 0xb10,
    Enum_ov017_021941fc_2852 = 0xb24,
    Enum_ov017_021941fc_2856 = 0xb28,
    Enum_ov017_021941fc_2952 = 0xb88,
    Enum_ov017_021941fc_3004 = 0xbbc,
    Enum_ov017_021941fc_1804 = 0x70c,
    Enum_ov017_021941fc_85 = 0x55,
    Enum_ov017_021941fc_17152 = 0x4300,
    Enum_ov017_021941fc_178 = 0xb2,
    Enum_ov017_021941fc_853 = 0x355,
};
#endif
#include "Combat/NameEntryQueue.h"
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Resource/Brightness.h"
#include "Input/Input.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_02046708 func_02047528
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif


struct LocalWireless_0202b2f0;
struct LocalWireless_0202c1a4;
struct Struct_0209494c {
    char unknown_0_[Enum_ov017_021941fc_969];
    unsigned char isRunning_3c9_0_ : 1;
    unsigned char unknown_3c9_1_ : 7;
    unsigned char unknown_3ca_;
    signed char unknown_3cb_;
};
struct GlobalFlags_02012de8;
struct GlobalFlags_02038598_4;
struct Queue_020469f8;
struct QueueNode_020469f8_2;
struct QueueNode_02015438;
struct Queue_02038598_5;
struct Struct_0203402c;
struct Struct_02039df4;
struct Struct_ov017_0218e674;
struct Struct_02033834_2;
struct Struct_02033834;
struct Struct_02033b68;
struct Position_02028460_3 {
    int x_0_;
    int y_4_;
    int z_8_;
};

struct Struct_02061c04_10 {
    unsigned short zoneId_0_;
    unsigned short eventId_2_;
    unsigned short syncEventId_4_;
    short doneFlagOffset_6_;
    unsigned char unknown_8_;
    unsigned short alternateZoneId_a_;
    signed char targetPlayerIndex_c_;
    unsigned char unknown_d_;
    float dayTimer_10_;
};

struct Struct_ov017_021941fc_2 {
    unsigned short unknown_0_0_ : 8;
    unsigned short motion_1_0_ : 8;
    unsigned short unknown_2_0_ : 1;
    unsigned short memberObjectMask_2_1_ : 4;
    unsigned short unknown_2_5_ : 6;
    unsigned short isBattleRunning_3_3_ : 1;
    unsigned short hasPosition_3_4_ : 1;
    unsigned short unknown_3_5_ : 1;
    unsigned short isZoneLoading_3_6_ : 1;
    unsigned short isLeaderPosition_3_7_ : 1;
    unsigned short connectedConsoleMask_4_0_ : 16;
    unsigned short currentKeys_6_0_ : 16;
    short positionX_8_;
    short positionY_a_;
    short positionZ_c_;
    short facing_e_;
};
struct Struct_ov017_021941fc_3 {
    unsigned char unknown_0_0_ : 2;
    unsigned char unknown_0_2_ : 6;
};
extern "C" struct LocalWireless_0202b2f0* func_0202ae18(void);
extern "C" void* func_0205ec34(void);
extern "C" void* func_020d6c00(void);
extern "C" int* GetNoticeQueue_020936f8(void);
extern "C" void* GetJoinLock_020e3580(void);
extern "C" int IsQueueEmpty_02046b08(void** queue);
extern "C" void func_ov017_021cd6d8(struct Struct_02061c04_10* arg0);
extern "C" void QueueReturnHomeTask_ov017_0219577c(int isWatchersWingsUsed, int isZoneEntryImmediate, int isErrorWindowImmediate);
extern "C" void func_ov017_0219593c(void);
extern "C" void StartNoticeQueue_020939dc(void* noticeQueue);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" void RestartMapDisplay_020dc2d0(int modeOverride);
extern "C" void ClearNoticeQueue_02093a14(char* noticeQueue);
extern "C" void QueueNotice_02094030(int* noticeQueue, int noticeId, int arg2, signed char memberIndex);
extern "C" int func_0209494c(struct Struct_0209494c* arg0);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" unsigned int func_02046708(struct GlobalFlags_02012de8* arg0, unsigned int arg1);
extern "C" void StopNoticeQueue_020939fc(unsigned char* noticeQueue);
extern "C" void EndLocalWirelessSession_ov017_021c37a4(void);
extern "C" int IsNotLocalWirelessGuest_0202c508(struct LocalWireless_0202b2f0* wireless);
extern "C" int IsLocalWirelessPlayerDisconnected_0202c578(struct LocalWireless_0202b2f0* wireless, int protagonistObjectIndex);
extern "C" int func_0202c758(struct LocalWireless_0202b2f0* arg0, int arg1);
extern "C" void SendNotice_ov017_021d1810(int, int, signed char);
extern "C" void func_ov017_021cea34(int arg0);
extern "C" void func_0202c6dc(struct LocalWireless_0202b2f0* arg0, int arg1);
extern "C" int RemoveDepartedPlayer_ov017_02195658(unsigned char* gameResources);
extern "C" int IsLocalWirelessGuest_0202c540(struct LocalWireless_0202b2f0* wireless);
extern "C" void func_ov017_02195618(unsigned char* arg0);
extern "C" void func_020e35a0(unsigned char* arg0);
extern "C" void ClearGlobalFlags_020466f4(struct GlobalFlags_02038598_4* globalFlags, unsigned int mask);
extern "C" int func_ov017_0219531c(void* arg0, void* arg1);
extern "C" int GetOwnPartyOrder_02011494(char* gameState, void* outOwnPartyOrder);
extern "C" int func_0206dfb0(int arg0, unsigned char* arg1, int arg2);
extern "C" void func_ov017_02195250(void* arg0, void* arg1);
extern "C" int IsLocalWirelessPlayerConnected_0202bd34(struct LocalWireless_0202b2f0* wireless, int protagonistObjectIndex);
extern "C" void SetGlobalFlags_020466e4(unsigned int* globalFlags, unsigned int mask);
extern "C" void func_ov017_021cc198(unsigned char arg0, int arg1);
extern "C" void SendJoinLeaveProgress_ov017_021d0b30(int progressCode, int joiningPlayerIndex, void* joiningPlayerName);
extern "C" void func_0202c69c(struct LocalWireless_0202b2f0* arg0, int arg1);
extern "C" void func_0202c718(struct LocalWireless_0202b2f0* arg0, int arg1);
extern "C" void SetLocalWirelessPlayerOutOfParty_0202c660(struct LocalWireless_0202b2f0* wireless, int protagonistObjectIndex);
extern "C" int GetOwnProtagonistObjectIndex_0202c1a4(struct LocalWireless_0202c1a4* wireless);
extern "C" GameObject* GetPlayerByIndex_0200fee0(GameState* gameState, int index);
extern "C" void func_ov017_02195494(void* arg0, int arg1, int arg2);
extern "C" int func_0202bd68(struct LocalWireless_0202b2f0* arg0, int arg1);
extern "C" void func_ov003_02167240(void* arg0);
extern "C" int abs(int arg0);
extern "C" void ResetPlayerJoinTask_ov017_021af59c(void* task);
extern "C" void PrependToQueue_020469f8(struct Queue_020469f8* queue, struct QueueNode_020469f8_2* node);
extern "C" int IsLocalWirelessPlayerJoined_0202c1c0(struct LocalWireless_0202b2f0* wireless, int protagonistObjectIndex);
extern "C" void RemovePlayerFromSession_ov017_021905b8(unsigned char* gameResources, int playerIndex, int isJoinCleared);
extern "C" int IsTypeInQueue_02046b60(struct Queue_02038598_5* queue, int type);
extern "C" void* GetOwnLocalWirelessPlayerRecord_0202c19c(void* wireless);
extern "C" int func_02053ed0(void* arg0);
extern "C" int IsInPitfall_0203402c(struct Struct_0203402c* gameObject);
extern "C" int fix32_Divide(int arg0, int arg1);
extern "C" int GetQueueHeadType_02046b24(struct QueueNode_02015438** queue);
extern "C" unsigned short GetConnectedConsoleMask_0202bc8c(struct LocalWireless_0202b2f0* wireless);
extern "C" int IsEventTaskActive_ov017_021bd3a4(struct Struct_ov017_0218e674* eventTask);
extern "C" int GetPartyLeaderObjectIndex_02039888(void* object);
struct Vector3i;
extern "C" void SetFacing_02033834(struct Struct_02033834_2* object, int angle);
extern "C" void SetFacingInstantly_02033874(struct Struct_02033834* object, int angle);
extern "C" int IsPerformingGesture_020535c8(signed char* gameObject);
extern "C" void StopGesture_020531f0(void* gameObject);
extern "C" GameObject* FindFieldMonsterById_0200ffe0(GameState* gameState, int fieldMonsterId);
extern "C" void SetFieldMonsterState_02076ccc(void* monster, int state);
extern "C" void AttachPartyMemberWeapon_ov017_021917f0(int memberIndex, int isHeld);
extern "C" void SetMotionIfDifferent_02033b68(struct Struct_02033b68* object, int motion);
extern "C" void func_ov017_021bd4d0(void* arg0, unsigned char arg1, int arg2, int arg3);
extern "C" void func_ov017_021d48f0(void);
extern "C" void* GetBattleJoinTable_0207d78c(void);
extern "C" void func_0207dba8(void* arg0);
extern int data_ov017_021d63f0;
extern int data_ov017_021d63d8;
extern int data_ov017_021d63e4;
extern int data_ov017_021d63fc;
// USA: UpdateLocalWirelessPlayers_ov017_021941fc
extern "C" ARM void UpdateLocalWirelessPlayers_ov017_021941fc(unsigned char* gameResources, unsigned char* eventTask, void** queue) {
    struct Struct_02061c04_10 eventRequest;
    unsigned char joinRequest[15];
    int position[3];
    int rotation[3];
    struct Position_02028460_3 targetPosition;
    unsigned char ownPartyOrder[4];

    GameState* gameState;
    struct LocalWireless_0202b2f0* wireless;
    GameObject* currentLeader;
    void* globalFlags;
    int resources;
    void* backgroundLoader;
    void* flagManager;
    int* noticeQueue;
    unsigned char* var14;
    gameState = GameState::GetInstance();
    resources = ((int)GetGameResources());
    wireless = func_0202ae18();
    currentLeader = gameState->GetUnknownGameObject();
    backgroundLoader = (void*)(int)BackgroundLoader::GetInstance();
    queue = *(void***)(gameResources + 0x3000 + Enum_ov017_021941fc_1788);
    flagManager = func_0205ec34();
    globalFlags = func_020d6c00();
    noticeQueue = GetNoticeQueue_020936f8();
    eventTask = *(unsigned char**)(gameResources + 0x3000 + Enum_ov017_021941fc_1844);
    var14 = (unsigned char*)GetJoinLock_020e3580();
    if (IsQueueEmpty_02046b08(queue) != 0 && *(unsigned short*)(gameResources + Enum_ov017_021941fc_17408 + Enum_ov017_021941fc_172) != 0) {
        eventRequest.zoneId_0_ = 0;
        eventRequest.eventId_2_ = 0;
        eventRequest.syncEventId_4_ = 0;
        eventRequest.doneFlagOffset_6_ = 0;
        eventRequest.unknown_8_ = 0;
        eventRequest.alternateZoneId_a_ = 0;
        eventRequest.dayTimer_10_ = 0.0f;
        eventRequest.targetPlayerIndex_c_ = -1;
        eventRequest.eventId_2_ = *(unsigned short*)(gameResources + Enum_ov017_021941fc_17408 + Enum_ov017_021941fc_172);
        func_ov017_021cd6d8(&eventRequest);
        *(unsigned short*)(gameResources + Enum_ov017_021941fc_17408 + Enum_ov017_021941fc_172) = 0;
    }
    if (IsBrightnessZero((GameResources*)gameResources, false) != 0) {
        int isReturnStarted = 0;
        if (*(unsigned char*)(gameResources + 0x4000 + Enum_ov017_021941fc_739) != 0) {
            unsigned char* currentEventTask = *(unsigned char**)((unsigned char*)resources + 0x3000 + Enum_ov017_021941fc_1844);
            if (currentEventTask[3] != 0 && *(unsigned short*)(currentEventTask + 8) == 0 && currentEventTask[Enum_ov017_021941fc_207] == 2) {
                QueueReturnHomeTask_ov017_0219577c(0, 0, 0);
            } else {
                func_ov017_0219593c();
                StartNoticeQueue_020939dc(GetNoticeQueue_020936f8());
            }
            isReturnStarted = 1;
        } else if (IsQueueEmpty_02046b08(queue) != 0 && *(unsigned char*)(gameResources + 0x4000 + Enum_ov017_021941fc_738) != 0) {
            if (GetProtagonistObjectIndex_020100a8(gameState) != 0) {
                QueueReturnHomeTask_ov017_0219577c(0, 1, 1);
            }
            isReturnStarted = 1;
        }
        if (isReturnStarted != 0) {
            RestartMapDisplay_020dc2d0(0);
            ClearNoticeQueue_02093a14((char*)noticeQueue);
            QueueNotice_02094030(noticeQueue, 4, -1, 0);
            *(unsigned char*)(gameResources + 0x4000 + Enum_ov017_021941fc_738) = 0;
            *(unsigned char*)(gameResources + 0x4000 + Enum_ov017_021941fc_739) = 0;
        }
    }
    if (((struct Struct_0209494c*)noticeQueue)->isRunning_3c9_0_ &&
        func_0209494c((struct Struct_0209494c*)noticeQueue) != 0 &&
        IsLocalWirelessOn_0202b7d8((int*)wireless) == 0 &&
        func_02046708((struct GlobalFlags_02012de8*)globalFlags, 0x1000) == 0) {
        StopNoticeQueue_020939fc((unsigned char*)noticeQueue);
    }
    if (TestFlags00((GameResources*)gameResources, 2) != 0) return;
    if (IsLocalWirelessOn_0202b7d8((int*)wireless) == 0) return;
    if (*(unsigned char*)(gameResources + 0x4000 + Enum_ov017_021941fc_737) != 0 &&
        ((BackgroundLoader*)backgroundLoader)->GetNumQueuedTasks() == 0) {
        EndLocalWirelessSession_ov017_021c37a4();
        *(unsigned char*)(gameResources + 0x4000 + Enum_ov017_021941fc_737) = 0;
    }
    if (IsNotLocalWirelessGuest_0202c508(wireless) != 0) {
        int var17 = -1;
        for (int i = 1; i < 4; i++) {
            if (IsLocalWirelessPlayerDisconnected_0202c578(wireless, i) == 0) continue;
            if (func_0202c758(wireless, i) != 0) continue;
            QueueNotice_02094030(GetNoticeQueue_020936f8(), 3, var17, i);
            SendNotice_ov017_021d1810(3, var17, i);
            func_ov017_021cea34(i);
            func_0202c6dc(wireless, i);
        }
    }
    if (func_02046708((struct GlobalFlags_02012de8*)globalFlags, 0x40000) == 0) {
        RemoveDepartedPlayer_ov017_02195658(gameResources);
    }
    if (IsLocalWirelessGuest_0202c540(wireless) != 0) {
        if (IsLocalWirelessPlayerDisconnected_0202c578(wireless, 0) != 0) {
            func_ov017_02195618(gameResources);
        }
    } else {
        for (int i = 1; i < 4; i++) {
            if (IsLocalWirelessPlayerDisconnected_0202c578(wireless, i) == 0) continue;
            if (func_0202c758(wireless, i) != 0) continue;
            func_ov017_021cea34(i);
            func_0202c6dc(wireless, i);
        }
    }
    func_020e35a0(var14);
    if ((*(unsigned char**)(gameResources + 0x4000 + Enum_ov017_021941fc_1052))[0] == 0) {
        if (IsNotLocalWirelessGuest_0202c508(wireless) != 0) {
            if (var14[1] != 0) goto dispatched;
            ClearGlobalFlags_020466f4((struct GlobalFlags_02038598_4*)globalFlags, 0x800);
            if (func_ov017_0219531c(gameResources, joinRequest) == 0) goto dispatched;
            int isJoinAccepted = 1;
            int ownPartyCount = GetOwnPartyOrder_02011494((char*)gameState, ownPartyOrder);
            if (ownPartyCount + joinRequest[1] > 4) isJoinAccepted = 0;
            if (func_0206dfb0((int)flagManager, (unsigned char*)flagManager + 0x8c, 3) != 0) {
                func_ov017_02195250(gameResources, joinRequest);
                isJoinAccepted = 0;
            }
            if (IsLocalWirelessPlayerConnected_0202bd34(wireless, joinRequest[0]) == 0) isJoinAccepted = 0;
            if (joinRequest[0xe] != 0) isJoinAccepted = 0;
            if (isJoinAccepted != 0) {
                SetGlobalFlags_020466e4((unsigned int*)globalFlags, 0x800);
                func_ov017_021cc198(joinRequest[0], 1);
                SendJoinLeaveProgress_ov017_021d0b30(0, joinRequest[0], joinRequest + 2);
                func_0202c69c(wireless, joinRequest[0]);
                func_0202c718(wireless, joinRequest[0]);
                (*(unsigned char**)(gameResources + 0x4000 + Enum_ov017_021941fc_1052))[0] = 1;
                (*(unsigned char**)(gameResources + 0x4000 + Enum_ov017_021941fc_1052))[1] = 0;
                CopyJoinRequest_ov017_02195214((Struct_ov017_021941fc *) (*(unsigned char**)(gameResources + 0x4000 + Enum_ov017_021941fc_1052) + 2),
                    (Struct_ov017_021941fc *) joinRequest);
                *(unsigned char*)(gameResources + 0x4000 + Enum_ov017_021941fc_741) = 1;
            } else {
                func_ov017_021cc198(joinRequest[0], 0);
                SetLocalWirelessPlayerOutOfParty_0202c660(wireless, joinRequest[0]);
                if (*(unsigned char*)(gameResources + 0x4000 + Enum_ov017_021941fc_752) == 0) {
                    ClearGlobalFlags_020466f4((struct GlobalFlags_02038598_4*)globalFlags, 0x800);
                }
            }
        } else if (*(unsigned char*)(gameResources + 0x4000 + Enum_ov017_021941fc_798) != 0 &&
                   GetOwnProtagonistObjectIndex_0202c1a4((struct LocalWireless_0202c1a4*)wireless) > 0) {
            int joiningPlayerIndex = 0;
            for (int i = 1; i < 4; i++) {
                if ((*(unsigned char*)(gameResources + 0x4000 + Enum_ov017_021941fc_798) & (1 << i)) != 0) {
                    *(unsigned char*)(gameResources + 0x4000 + Enum_ov017_021941fc_798) &= ~(1 << i);
                    joiningPlayerIndex = i;
                    break;
                }
            }
            int joinMode;
            if (GetPlayerByIndex_0200fee0(gameState,
                    GetOwnProtagonistObjectIndex_0202c1a4((struct LocalWireless_0202c1a4*)wireless)) != NULL) {
                joinMode = 1;
            } else {
                joinMode = 2;
            }
            (*(unsigned char**)(gameResources + 0x4000 + Enum_ov017_021941fc_1052))[0] = 1;
            (*(unsigned char**)(gameResources + 0x4000 + Enum_ov017_021941fc_1052))[1] = (unsigned char)joinMode;
            func_ov017_02195494(gameResources, joiningPlayerIndex,
                (int)(*(unsigned char**)(gameResources + 0x4000 + Enum_ov017_021941fc_1052) + 2));
            (*(unsigned char**)(gameResources + 0x4000 + Enum_ov017_021941fc_1052))[2] = (unsigned char)joiningPlayerIndex;
            (*(unsigned char**)(gameResources + 0x4000 + Enum_ov017_021941fc_1052))[3] = 1;
            if (joinMode == 1) *(unsigned char*)(gameResources + 0x4000 + Enum_ov017_021941fc_741) = 1;
        }
    } else if ((*(unsigned char**)(gameResources + 0x4000 + Enum_ov017_021941fc_1052))[0] == 1) {
        if (func_0202bd68(wireless, (*(unsigned char**)(gameResources + 0x4000 + Enum_ov017_021941fc_1052))[2]) != 0) {
            if ((*(unsigned char**)(gameResources + 0x4000 + Enum_ov017_021941fc_1052))[1] == 2) {
                void* pattyMenu = *(void**)(*(unsigned char**)(gameResources + 0x3000 + Enum_ov017_021941fc_2816) + 0x24);
                if (pattyMenu != NULL) func_ov003_02167240(pattyMenu);
                (*(unsigned char**)(gameResources + 0x4000 + Enum_ov017_021941fc_1052))[0] = 2;
            } else {
                if (IsNotLocalWirelessGuest_0202c508(wireless) != 0 && *(int*)((char*)wireless + 0xfc0) == 0) {
                    if (IsLocalWirelessPlayerConnected_0202bd34(wireless,
                            (*(unsigned char**)(gameResources + 0x4000 + Enum_ov017_021941fc_1052))[2]) == 0) {
                        unsigned char* joinRecord = *(unsigned char**)(gameResources + 0x4000 + Enum_ov017_021941fc_1052);
                        joinRecord[0] = 0;
                        joinRecord[1] = 0;
                    }
                }
                int isJoinTaskReady = 1;
                if (IsQueueEmpty_02046b08(queue) == 0) isJoinTaskReady = 0;
                if (eventTask[3] != 0 && eventTask[Enum_ov017_021941fc_207] == 2) isJoinTaskReady = 1;
                int mainBrightness = abs(GetBrightness((GameResources*)gameResources, false));
                if (mainBrightness + abs(GetBrightness((GameResources*)gameResources, true)) > 0) isJoinTaskReady = 0;
                if (*(short*)((char*)currentLeader + 0xac) != 0) isJoinTaskReady = 0;
                if (func_02046708((struct GlobalFlags_02012de8*)globalFlags, 0x200) != 0) isJoinTaskReady = 1;
                if (func_02046708((struct GlobalFlags_02012de8*)globalFlags, 0x400) != 0) isJoinTaskReady = 0;
                if (((BackgroundLoader*)backgroundLoader)->GetNumQueuedTasks() > 0) isJoinTaskReady = 0;
                if (isJoinTaskReady != 0) {
                    unsigned char* joinTask = *(unsigned char**)(gameResources + 0x3000 + Enum_ov017_021941fc_2864);
                    ResetPlayerJoinTask_ov017_021af59c(joinTask);
                    joinTask[9] = (*(unsigned char**)(gameResources + 0x4000 + Enum_ov017_021941fc_1052))[1];
                    CopyJoinRequest_ov017_02195214((Struct_ov017_021941fc *) (joinTask + 0xc),
                        (Struct_ov017_021941fc *) (*(unsigned char**)(gameResources + 0x4000 + Enum_ov017_021941fc_1052) + 2));
                    PrependToQueue_020469f8((struct Queue_020469f8*)queue,
                        (struct QueueNode_020469f8_2*)joinTask);
                    (*(unsigned char**)(gameResources + 0x4000 + Enum_ov017_021941fc_1052))[0] = 2;
                } else if (*(unsigned char*)(gameResources + 0x4000 + Enum_ov017_021941fc_741) != 0) {
                    QueueNotice_02094030(noticeQueue, 5, -1, 0);
                    *(unsigned char*)(gameResources + 0x4000 + Enum_ov017_021941fc_741) = 0;
                }
            }
        } else if (IsLocalWirelessPlayerJoined_0202c1c0(wireless,
                       (*(unsigned char**)(gameResources + 0x4000 + Enum_ov017_021941fc_1052))[2]) != 0) {
            if (func_02046708((struct GlobalFlags_02012de8*)globalFlags, 0x40000) == 0) {
                RemovePlayerFromSession_ov017_021905b8(gameResources,
                    (*(unsigned char**)(gameResources + 0x4000 + Enum_ov017_021941fc_1052))[2], 0);
            }
        } else if ((*(unsigned char**)(gameResources + 0x4000 + Enum_ov017_021941fc_1052))[1] != 2) {
            (*(unsigned char**)(gameResources + 0x4000 + Enum_ov017_021941fc_1052))[0] = 2;
        }
    } else if ((*(unsigned char**)(gameResources + 0x4000 + Enum_ov017_021941fc_1052))[0] == 2) {
        if (IsTypeInQueue_02046b60((struct Queue_02038598_5*)queue, 0x26) != 0) goto dispatched;
        if (*(unsigned char*)(gameResources + 0x4000 + Enum_ov017_021941fc_752) == 0) {
            ClearGlobalFlags_020466f4((struct GlobalFlags_02038598_4*)globalFlags, 0x800);
        }
        (*(unsigned char**)(gameResources + 0x4000 + Enum_ov017_021941fc_1052))[0] = 0;
    }
dispatched:
    if (TestFlags00((GameResources*)gameResources, 2) != 0) return;
    if (IsLocalWirelessOn_0202b7d8((int*)wireless) == 0) return;
    struct Struct_ov017_021941fc_2* ownRecord = (struct Struct_ov017_021941fc_2*)GetOwnLocalWirelessPlayerRecord_0202c19c(wireless);
    if (TestFlags00((GameResources*)gameResources, 0x40) == 0) {
        int motion = 0;
        unsigned char isLeaderPosition = 0;
        if (((Object3D*)((struct Struct_02039df4*)currentLeader))->GetField06() == 10000 ||
            *(int*)((char*)currentLeader + Enum_ov017_021941fc_348) == 10000) {
            *(Vector3i*)position = *(Vector3i const*)&data_ov017_021d63f0;
            *(Vector3i*)rotation = *(Vector3i const*)&data_ov017_021d63d8;
            motion = 0;
        } else if (((Object3D*)((struct Struct_02039df4*)currentLeader))->GetField06() == 10100 ||
                   *(int*)((char*)currentLeader + Enum_ov017_021941fc_348) == 10100) {
            *(Vector3i*)position = *(Vector3i const*)&data_ov017_021d63e4;
            *(Vector3i*)rotation = *(Vector3i const*)&data_ov017_021d63fc;
            motion = 0;
        } else if (func_02053ed0(currentLeader) == 0) {
            *(Vector3i*)position = *(Vector3i const*)(&currentLeader->obj3D_.position_.x);
            *(Vector3i*)rotation = *(Vector3i const*)(&currentLeader->obj3D_.rotation_.x);
            if (IsInPitfall_0203402c((struct Struct_0203402c*)currentLeader) != 0) {
                position[1] = position[1] - fix32_Divide(currentLeader->obj3D_.GetHeight(), 0x1800);
            }
            motion = *(unsigned char*)((char*)currentLeader + 0xbe);
            if (GetQueueHeadType_02046b24((struct QueueNode_02015438**)queue) == 0x26) motion = 0;
            isLeaderPosition = 1;
        } else {
            *(Vector3i*)position = *(Vector3i const*)((int*)((char*)currentLeader + Enum_ov017_021941fc_352));
            *(Vector3i*)rotation = *(Vector3i const*)((int*)((char*)currentLeader + Enum_ov017_021941fc_364));
            if (func_02053ed0(currentLeader) == 1) {
                motion = 2;
            } else {
                motion = isLeaderPosition;
            }
        }
        ownRecord->positionX_8_ = (short)(position[0] >> 7);
        ownRecord->positionY_a_ = (short)(position[1] >> 7);
        ownRecord->positionZ_c_ = (short)(position[2] >> 7);
        ownRecord->facing_e_ = (short)rotation[1];
        ownRecord->motion_1_0_ = (unsigned short)motion;
        ownRecord->connectedConsoleMask_4_0_ = GetConnectedConsoleMask_0202bc8c(wireless);
        ownRecord->currentKeys_6_0_ = g_keyManager.currentKeys_;
        ownRecord->hasPosition_3_4_ = 1;
        ownRecord->isLeaderPosition_3_7_ = isLeaderPosition;
        ownRecord->memberObjectMask_2_1_ = 0;
        for (int i = 0; i < 4; i++) {
            if (gameState->GetGameObjectByIndex(i) != NULL) {
                ownRecord->memberObjectMask_2_1_ |= (1 << i);
            }
        }
        if (IsEventTaskActive_ov017_021bd3a4(
                *(struct Struct_ov017_0218e674**)(gameResources + 0x3000 + Enum_ov017_021941fc_1844)) != 0) {
            unsigned char* eventTaskBytes = *(unsigned char**)(gameResources + 0x3000 + Enum_ov017_021941fc_1844);
            eventTaskBytes++;
            ownRecord->memberObjectMask_2_1_ &= ~eventTaskBytes[Enum_ov017_021941fc_371];
        }
    } else {
        ownRecord->motion_1_0_ = 0;
    }
    unsigned char* joinTask = *(unsigned char**)(gameResources + 0x3000 + Enum_ov017_021941fc_2864);
    unsigned char* hostConnectTask = *(unsigned char**)(gameResources + 0x3000 + Enum_ov017_021941fc_2860);
    unsigned char* battleManager = *(unsigned char**)(gameResources + 0x3000 + Enum_ov017_021941fc_1816);
    unsigned char* battleTransitionTask = *(unsigned char**)(gameResources + 0x3000 + Enum_ov017_021941fc_2908);
    ownRecord->unknown_2_0_ = 0;
    ownRecord->unknown_2_0_ |= joinTask[3];
    ownRecord->unknown_2_0_ |= hostConnectTask[3];
    ownRecord->isBattleRunning_3_3_ = 0;
    ownRecord->isBattleRunning_3_3_ |= battleManager[3];
    ownRecord->isBattleRunning_3_3_ |= battleTransitionTask[3];
    ownRecord->unknown_3_5_ = 1;
    if (IsQueueEmpty_02046b08(queue) == 0) {
        ownRecord->unknown_3_5_ = 0;
        ownRecord->unknown_3_5_ |= (*(unsigned char**)(gameResources + 0x3000 + Enum_ov017_021941fc_2812))[3];
        ownRecord->unknown_3_5_ |= (*(unsigned char**)(gameResources + 0x3000 + Enum_ov017_021941fc_2828))[3];
        ownRecord->unknown_3_5_ |= (*(unsigned char**)(gameResources + 0x3000 + Enum_ov017_021941fc_2832))[3];
        ownRecord->unknown_3_5_ |= (*(unsigned char**)(gameResources + 0x3000 + Enum_ov017_021941fc_2852))[3];
        ownRecord->unknown_3_5_ |= (*(unsigned char**)(gameResources + 0x3000 + Enum_ov017_021941fc_2856))[3];
        ownRecord->unknown_3_5_ |= (*(unsigned char**)(gameResources + 0x3000 + Enum_ov017_021941fc_2952))[3];
        ownRecord->unknown_3_5_ |= (*(unsigned char**)(gameResources + 0x3000 + Enum_ov017_021941fc_3004))[3];
    }
    ownRecord->isZoneLoading_3_6_ = (*(unsigned char**)(gameResources + 0x3000 + Enum_ov017_021941fc_1804))[3];
    if (eventTask[Enum_ov017_021941fc_207] == 2) {
        ownRecord->unknown_2_0_ |= eventTask[3];
    }
    if (TestFlags00((GameResources*)gameResources, 0x40) == 0) {
    unsigned char* pendingShowMask = gameResources + Enum_ov017_021941fc_17152 + Enum_ov017_021941fc_85;
    for (int i = 0; i < 4; i++) {
        if (i == 0 && TestFlags00((GameResources*)gameResources, 0x200) != 0) continue;
        if (IsLocalWirelessPlayerJoined_0202c1c0(wireless, i) == 0) continue;
        if (i == GetOwnProtagonistObjectIndex_0202c1a4((struct LocalWireless_0202c1a4*)wireless)) continue;
        Struct_0202b2f0_2* playerRecord = GetLocalWirelessPlayerRecord_0202c178(wireless, i);
        if (playerRecord == NULL) continue;
        GameObject* member = gameState->GetPartyMemberByIndex(i);
        if (member == NULL) continue;
        member = gameState->GetPartyMemberByIndex(GetPartyLeaderObjectIndex_02039888(member));
        if (member == NULL) continue;
        if ((((struct Struct_ov017_021941fc_3*)((char*)member + 0xc1))->unknown_0_0_ & 1) == 0 && playerRecord->hasPosition_3_4_) {
            targetPosition.x_0_ = playerRecord->positionX_8_ << 7;
            targetPosition.y_4_ = playerRecord->positionY_a_ << 7;
            targetPosition.z_8_ = playerRecord->positionZ_c_ << 7;
            int facing = playerRecord->facing_e_;
            *(Vector3i*)((int*)((char*)member + 0xd4)) = *(Vector3i const*)((int*)&targetPosition);
            *(unsigned char*)((char*)member + 0xe0) |= 0x10;
            SetFacing_02033834((struct Struct_02033834_2*)member, facing);
            struct Position_02028460_3 currentPosition = *(struct Position_02028460_3*)((char*)member + 0x44);
            if (Vector3fix_Distance((const Vector3fix*)&targetPosition, (const Vector3fix*)&currentPosition) > 0x1000) {
                *(Vector3i*)(&member->obj3D_.position_.x) = *(Vector3i const*)((int*)&targetPosition);
                SetFacingInstantly_02033874((struct Struct_02033834*)member, facing);
            }
        }
        if (playerRecord->unknown_0_.unknown_1_0_ == 2) {
            if (IsPerformingGesture_020535c8((signed char*)member) != 0) {
                StopGesture_020531f0(member);
            }
            GameObject* fieldMonster = FindFieldMonsterById_0200ffe0(gameState,
                *(unsigned short*)((char*)member + 0x100 + Enum_ov017_021941fc_178));
            if (fieldMonster != NULL && *(int*)((char*)fieldMonster + 0x130) != 9) {
                if ((**(int**)((char*)member + 0x130) & 1) == 0) {
                    SetFieldMonsterState_02076ccc(fieldMonster, 9);
                }
            }
        }
        if ((((struct Struct_ov017_021941fc_3*)((char*)member + 0xc1))->unknown_0_0_ & 2) == 0) {
            int currentMotion = *(unsigned char*)((char*)member + 0xbe);
            if (currentMotion == 2 && playerRecord->unknown_0_.unknown_1_0_ != 2) {
                AttachPartyMemberWeapon_ov017_021917f0(i, 0);
            } else if (playerRecord->unknown_0_.unknown_1_0_ == 2 && currentMotion != 2) {
                AttachPartyMemberWeapon_ov017_021917f0(i, 1);
            }
            SetMotionIfDifferent_02033b68((struct Struct_02033b68*)member, playerRecord->unknown_0_.unknown_1_0_);
        }
        if ((*(unsigned char*)(gameResources + 0x4000 + Enum_ov017_021941fc_853) & (1 << i)) == 0) continue;
        if (playerRecord->isLeaderPosition_3_7_ != 1) continue;
        func_ov017_021bd4d0(*(void**)(gameResources + 0x3000 + Enum_ov017_021941fc_1844), i, 1, 1);
        *pendingShowMask = *pendingShowMask & ~(1 << i);
    }
    }
    func_ov017_021d48f0();
    func_0207dba8(GetBattleJoinTable_0207d78c());
}
