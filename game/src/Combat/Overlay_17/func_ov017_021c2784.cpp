#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"
#include "Resource/TextQueue.h"
#include "Resource/GameStrings.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
extern "C" int sprintf(char* arg0, const char* arg1, ...);
extern "C" void func_020d7e10(void* arg0, void* arg1, int arg2, int arg3, unsigned char arg4);
extern "C" char data_ov017_021d70e0[];
extern "C" char data_ov017_021d7108[];
enum { Enum_ov017_021c2784_17128 = 0x40c8, Enum_ov017_021c2784_10132 = 0x27d4 };
#else
enum { Enum_ov017_021c2784_17128 = 0x42e8, Enum_ov017_021c2784_10132 = 0x2794 };
#endif

struct LocalWireless_0202b2f0;
extern "C" struct LocalWireless_0202b2f0* func_0202ae18(void);
extern "C" int IsNotLocalWirelessGuest_0202c508(struct LocalWireless_0202b2f0* wireless);
extern "C" unsigned short* GetZone3D_02012fe4(void);
extern "C" void func_02046608(void* arg0, int arg1, int arg2, void* arg3, int arg4, int arg5, unsigned char arg6);
extern "C" int IsLocalWirelessHostDisconnected_ov017_021959b4(void);
extern "C" int SummonFieldMonster_ov017_021a23e4(char* gameResources, int memberIndex, unsigned int encounterMask, unsigned int monsterId);

extern "C" void* GetTimedMessageQueue_020d7a50(void);
extern "C" unsigned char GetOwnPartyLeaderObjectIndex_020100b0(GameState* gameState);
extern "C" void* GetMessageWindow_020421a0(void);
extern "C" void InitPartyMemberNoun_020e4bf4(void* noun, int partyMemberIndex);
extern "C" void LoadExtraSoundSet_0205ebc0(void* manager, int soundSetToLoad, int soundSet);
extern "C" void PlayExtraSoundEffect_0205ebfc(void* manager, int soundEffectIndex, int handle);
extern "C" void DisableInputForDuration_020e1154(void* durationMs);
struct Struct_02018300_3;
extern "C" void DisablePlayerControl_020397cc(struct Struct_02018300_3* object, int standStill);
struct TimedMessageQueue_020d7aa0_2;
extern "C" void ClearTimedMessageQueue_020d7aa0(struct TimedMessageQueue_020d7aa0_2* queue);
struct Struct_02059cfc_4;
struct Struct_ov008_021870e4;
extern "C" void UnloadExtraSoundSet_0205ebec(void* manager);
extern "C" void EnablePlayerControl_020397c0(void* object);
extern "C" int func_ov017_021a26e8(GameResources* arg0, int arg1);
extern "C" void func_ov017_021d09cc(int arg0, int arg1, int arg2, int arg3);
extern "C" GameObject* FindFieldMonsterById_0200ffe0(GameState* gameState, int fieldMonsterId);

extern int gSoundEffectManager_02108760;

struct Struct_ov017_021c2784 {
    unsigned char unknown_0_[0x1];
    unsigned char isFinished_1_;
    unsigned char unknown_2_[0x6];
    unsigned short waitTime_8_;
    unsigned char unknown_a_[0x2];
    int monsterObjectIndex_c_;
    unsigned char step_10_;
    unsigned char isWhistleSkipped_11_;
    unsigned short spawnedFieldMonsterId_12_;
    int partyMemberIndex_14_;
    int monsterId_18_;
};

// USA: UpdateMonsterSummonTask_ov017_021c2784
extern "C" ARM void UpdateMonsterSummonTask_ov017_021c2784(Struct_ov017_021c2784* task) {
    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetGameResources();
    struct LocalWireless_0202b2f0* wireless = func_0202ae18();
    void* timedMessageQueue = GetTimedMessageQueue_020d7a50();

    GameObject* summoner = gameState->GetPartyMemberByIndex(task->partyMemberIndex_14_);
    int leaderIndex = GetOwnPartyLeaderObjectIndex_020100b0(gameState);
    GameObject* leader = gameState->GetPartyMemberByIndex(leaderIndex);
    if (!summoner || !leader) {
        task->isFinished_1_ = 1;
    }
    if (IsLocalWirelessHostDisconnected_ov017_021959b4()) {
        task->isFinished_1_ = 1;
        return;
    }

    if (task->step_10_ == 0) {
        *(unsigned char*)((char*)gameResources + Enum_ov017_021c2784_17128) = 1;
        DisablePlayerControl_020397cc((struct Struct_02018300_3*)leader, 1);
        *(unsigned short*)((char*)leader + 0xb2) = 0;
        if (task->isWhistleSkipped_11_ != 0) {
            task->waitTime_8_ = 0;
        } else {
#if defined(jpn)
            char messageText[0x50];
            sprintf(messageText, data_ov017_021d70e0, *(char**)((char*)summoner + 0x134));
            func_020d7e10(timedMessageQueue, messageText, 0, 0, 1);
#else
            void* messageWindow = GetMessageWindow_020421a0();
            char noun[0xc];
            char messageText[0x50];
            InitPartyMemberNoun_020e4bf4(noun, task->partyMemberIndex_14_);
            *(void**)messageWindow = noun;
            int messageFormat = ((int)GetGameString((eGameString)(0x26)));
            func_02046608(messageWindow, 0xc, messageFormat, messageText, 0xe3, 0, 1);
            func_020d7e10(timedMessageQueue, messageText, 0, 0, 1, 1);
#endif
            LoadExtraSoundSet_0205ebc0(&gSoundEffectManager_02108760, 0x79, 0x79);
            PlayExtraSoundEffect_0205ebfc(&gSoundEffectManager_02108760, 0, 0);
            task->waitTime_8_ = 0x3e8;
        }
        task->step_10_ = 1;
        return;
    } else if (task->step_10_ == 1) {
        unsigned int deltaTime = (unsigned int)gameState->GetEffectiveDeltaTime();
        if (deltaTime < task->waitTime_8_) {
            task->waitTime_8_ -= deltaTime;
            return;
        }
        task->waitTime_8_ = (task->isWhistleSkipped_11_ != 0) ? 0x64 : 0x384;

        unsigned short* zone = GetZone3D_02012fe4();
        if (*zone == 0x2710) {
            *(int*)((char*)zone + Enum_ov017_021c2784_10132) = 0;
            DisableInputForDuration_020e1154((void*)0x7d0);
            task->step_10_ = 5;
            return;
        }
        if (IsNotLocalWirelessGuest_0202c508(wireless)) {
            int targetMemberIndex = GetOwnPartyLeaderObjectIndex_020100b0(gameState);
            int spawnedFieldMonsterId = SummonFieldMonster_ov017_021a23e4((char*)gameResources, targetMemberIndex, 0, task->monsterId_18_);
            task->spawnedFieldMonsterId_12_ = (unsigned short)spawnedFieldMonsterId;
            if (task->spawnedFieldMonsterId_12_ != 0) {
                task->step_10_ = 5;
                return;
            }
            task->step_10_ = 2;
            return;
        }
        int ownLeaderIndex = GetOwnPartyLeaderObjectIndex_020100b0(gameState);
        int encounterMask = func_ov017_021a26e8(gameResources, ownLeaderIndex);
        func_ov017_021d09cc(0, 0, encounterMask, task->monsterId_18_);
        task->step_10_ = 4;
        return;
    } else if (task->step_10_ == 2) {
        int waitTime;
        if (task->isWhistleSkipped_11_ != 0) {
            waitTime = 0;
        } else {
            ClearTimedMessageQueue_020d7aa0((struct TimedMessageQueue_020d7aa0_2*)timedMessageQueue);
#if defined(jpn)
            func_020d7e10(timedMessageQueue, data_ov017_021d7108, 0, 0, 1);
#else
            int text = ((int)GetGameString((eGameString)(0x27)));
            func_020d7e10(timedMessageQueue, (void*)text, 0, 0, 1, 1);
#endif
            waitTime = 0xbb8;
        }
        task->waitTime_8_ = waitTime;
        task->step_10_ = 3;
        return;
    } else if (task->step_10_ == 3) {
        unsigned int deltaTime = (unsigned int)gameState->GetEffectiveDeltaTime();
        if (deltaTime < task->waitTime_8_) {
            task->waitTime_8_ -= deltaTime;
            return;
        }
        GameObject* monster = gameState->GetMaybeFieldMonsterByIndex(task->monsterObjectIndex_c_);
        if (task->monsterObjectIndex_c_ > 0 && monster != NULL) {
            if (((Object3D*)((struct Struct_02059cfc_4*)monster))->HasAnimationStopped() == 0) {
                if (((Object3D*)((struct Struct_ov008_021870e4*)monster))->HasAnimationReachedEnd() == 0) {
                    return;
                }
            }
        }
        UnloadExtraSoundSet_0205ebec(&gSoundEffectManager_02108760);
        EnablePlayerControl_020397c0(leader);
        task->isFinished_1_ = 1;
        return;
    } else if (task->step_10_ == 4) {
        unsigned int deltaTime = (unsigned int)gameState->GetEffectiveDeltaTime();
        if (deltaTime < task->waitTime_8_) {
            task->waitTime_8_ -= deltaTime;
            return;
        }
        task->waitTime_8_ = 0;
        return;
    } else if (task->step_10_ == 5) {
        GameObject* monster = FindFieldMonsterById_0200ffe0(gameState, task->spawnedFieldMonsterId_12_);
        if (task->spawnedFieldMonsterId_12_ != 0) {
            if (monster == NULL) {
                return;
            }
            task->monsterObjectIndex_c_ = monster->obj3D_.unknown_4_;
        }
        *(unsigned char*)((char*)leader + 0xc3) = 0;
        task->step_10_ = 3;
    }
}
