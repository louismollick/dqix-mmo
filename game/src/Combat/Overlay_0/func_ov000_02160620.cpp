#include <globaldefs.h>
#include <GameState/GameState.h>
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define RG(usa, jpn) (jpn)
#else
#define RG(usa, jpn) (usa)
#endif

struct LocalWireless_0202b2f0;
struct Struct_02039fec_2;
struct GlobalFlags_02038598_4;
struct Struct_ov000_02160620_2 {
    unsigned char unknown_0_[RG(0x29c, 0x218)];
    void* pBattle_29c_;
    unsigned int unknown_2a0_;
    unsigned int unknown_2a4_;
    unsigned char bactResources_2a8_[0xc00];
    int state_ea8_;
    int step_eac_;
    unsigned char unknown_eb0_[0x18];
    unsigned char zone_ec8_[RG(0x2898, 0x28d8)];
    unsigned char battleUI_3760_[RG(0x1e14, 0x204c)];
    int pAllocationWindows_5574_;
    unsigned char unknown_5578_[RG(0x54, 0x50)];
    void* pAccoladeDisplay_55cc_;
    unsigned char unknown_55d0_[0x24];
    unsigned int flags_55f4_;
    unsigned char unknown_55f8_[0x4b8];
    unsigned char targetArrows_5ab0_[0x1394];
    short slowMotionSpeed_6e44_;
    unsigned short slowMotionTimeLeft_6e46_;
    unsigned short slowMotionDelayLeft_6e48_;
    unsigned char unknown_6e4a_[0x1b2];
    unsigned char hitsBanner_6ffc_[0x714];
    signed char extraSoundSetTimer_7710_;
    unsigned char isExtraSoundSetLoaded_7711_;
    unsigned char unknown_7712_[0xbe];
    unsigned char isHostDisconnected_77d0_;
};
struct Struct_ov000_02160620 {
    unsigned char unknown_0_[RG(0x998, 0x868)];
    int isOpen_998_;
};

extern "C" LocalWireless_0202b2f0* func_0202ae18();
extern "C" void UpdateZone_02015438(void*);
extern "C" void UpdateAccoladeDisplay_ov023_021eb43c(void*);
extern "C" int GetMessageWindow_020421a0();
extern "C" void UpdateBattleUI_ov000_021735d0(void*, unsigned int);
extern "C" Struct_02039fec_2* GetBattleNumberPopups_02039e70();
extern "C" void func_02039fec(Struct_02039fec_2*);
extern "C" void func_ov000_021824d8(void*);
extern "C" int GetCurrentSubOverlay_020a1fa8();
extern "C" void func_ov025_021df794(void*);
extern "C" int IsLocalWirelessGuest_0202c540(LocalWireless_0202b2f0*);
extern "C" int IsLocalWirelessPlayerDisconnected_0202c578(LocalWireless_0202b2f0*, int);
extern "C" GlobalFlags_02038598_4* func_020d6c00();
extern "C" void ClearGlobalFlags_020466f4(GlobalFlags_02038598_4*, unsigned int);
extern "C" void* GetNoticeQueue_020936f8();
extern "C" void StartNoticeQueue_020939dc(void*);
extern "C" void ClearNoticeQueue_02093a14(char*);
extern "C" void QueueNotice_02094030(void*, int, int, int);
extern "C" void func_ov000_0215fb04(void*, int);
extern "C" int func_ov017_02195550(unsigned char*);
extern "C" void UpdatePartyMemberAnimationLoads_ov000_021682ec(Struct_ov000_02160620_2*);
extern "C" void SetUpBattleScene_ov000_02163db4(Struct_ov000_02160620_2*);
extern "C" void FinishBattleSetup_ov000_021640dc(Struct_ov000_02160620_2*);
extern "C" void UnloadBattleResources_ov000_0216873c(Struct_ov000_02160620_2*);
extern "C" void RestoreFieldAfterBattle_ov000_021688dc(Struct_ov000_02160620_2*);
extern "C" void UpdateBattleCommandState_ov026_021d8ba0(Struct_ov000_02160620_2*);
extern "C" void ProcessBattleTurn_ov000_02169770(unsigned char*);
extern "C" void UpdateBattleActionState_ov025_021db038(Struct_ov000_02160620_2*);
extern "C" void UpdateBattleEndSequence_ov023_021ed9f8(Struct_ov000_02160620_2*);
extern "C" void UpdatePartyWipeout_ov023_021f4c04(Struct_ov000_02160620_2*);
extern "C" void UpdateFleeAttempt_ov026_021db090(Struct_ov000_02160620_2*);
extern "C" void UpdateTurnProcessingLoad_ov000_02160de4(void*);
extern "C" void UpdateActionDisplayLoad_ov000_02160e94(void*);
extern "C" void UpdateBattleEnemies_ov000_02160fe4(void*);
extern "C" void ReleaseBACTResources_ov025_021e9558(void*);
extern "C" void ClearSubOverlayStack_020a1edc();
extern "C" void PushSubOverlay_020a1ef0(int);
extern "C" void UnloadExtraSoundSet_0205eb80(void*);
extern int data_ov000_02184220;
extern unsigned char gSoundEffectManager_02108760[0xd0];

// USA: UpdateBattleScene_ov000_02160620
extern "C" ARM void UpdateBattleScene_ov000_02160620(Struct_ov000_02160620_2* battleScene) {
    GameState* gameState = GameState::GetInstance();
    LocalWireless_0202b2f0* wireless = func_0202ae18();
    unsigned char* gameResources = (unsigned char*)GetGameResources();
    if (battleScene->flags_55f4_ & 0x200) {
        UpdateZone_02015438(battleScene->zone_ec8_);
        if (battleScene->pAccoladeDisplay_55cc_)
            UpdateAccoladeDisplay_ov023_021eb43c(battleScene->pAccoladeDisplay_55cc_);
        if (battleScene->pAllocationWindows_5574_ == 0 && (battleScene->flags_55f4_ & 0x40000) == 0 && (battleScene->flags_55f4_ & 0x80000) != 0 &&
                ((Struct_ov000_02160620*)GetMessageWindow_020421a0())->isOpen_998_ == 0)
            UpdateBattleUI_ov000_021735d0(battleScene->battleUI_3760_, gameState->GetTickCount());
        func_02039fec(GetBattleNumberPopups_02039e70());
        func_ov000_021824d8(battleScene->hitsBanner_6ffc_);
        if (battleScene->state_ea8_ == 8 && GetCurrentSubOverlay_020a1fa8() == 4)
            func_ov025_021df794(battleScene->targetArrows_5ab0_);
        GameObject* gameObject = gameState->GetGameObjectByIndex(0xc8);
        if (gameObject)
            gameObject->obj3D_.AdvanceEffects();
        if (IsLocalWirelessGuest_0202c540(wireless) && IsLocalWirelessPlayerDisconnected_0202c578(wireless, 0) && battleScene->isHostDisconnected_77d0_ == 0) {
            ClearGlobalFlags_020466f4(func_020d6c00(), 0x8020);
            void* noticeQueue = GetNoticeQueue_020936f8();
            StartNoticeQueue_020939dc(noticeQueue);
            ClearNoticeQueue_02093a14((char*)noticeQueue);
            QueueNotice_02094030(noticeQueue, 4, -1, 0);
            battleScene->isHostDisconnected_77d0_ = 1;
        }
    }
    for (int i = 1; i < 4; ++i) {
        if (IsLocalWirelessPlayerDisconnected_0202c578(wireless, i))
            func_ov000_0215fb04(battleScene->pBattle_29c_, i);
    }
    if (func_ov017_02195550(gameResources) == 0)
        UpdatePartyMemberAnimationLoads_ov000_021682ec(battleScene);
    switch (battleScene->state_ea8_) {
    case 0: SetUpBattleScene_ov000_02163db4(battleScene); break;
    case 1: FinishBattleSetup_ov000_021640dc(battleScene); break;
    case 4: UnloadBattleResources_ov000_0216873c(battleScene); break;
    case 6: RestoreFieldAfterBattle_ov000_021688dc(battleScene); break;
    case 7:
        if (GetCurrentSubOverlay_020a1fa8() == 3)
            UpdateBattleCommandState_ov026_021d8ba0(battleScene);
        break;
    case 17: ProcessBattleTurn_ov000_02169770((unsigned char*)battleScene); break;
    case 8: UpdateBattleActionState_ov025_021db038(battleScene); break;
    case 9:
        if (GetCurrentSubOverlay_020a1fa8() == 1) {
            UpdateBattleEndSequence_ov023_021ed9f8(battleScene);
            break;
        }
    case 10:
        if (GetCurrentSubOverlay_020a1fa8() == 1) {
            UpdatePartyWipeout_ov023_021f4c04(battleScene);
            break;
        }
    case 11:
        if (GetCurrentSubOverlay_020a1fa8() == 3)
            UpdateFleeAttempt_ov026_021db090(battleScene);
        break;
    case 18: UpdateTurnProcessingLoad_ov000_02160de4(battleScene); break;
    case 19: UpdateActionDisplayLoad_ov000_02160e94(battleScene); break;
    }
    if (battleScene->flags_55f4_ & 0x200)
        UpdateBattleEnemies_ov000_02160fe4(battleScene);
    if ((battleScene->flags_55f4_ & 0x2000000) &&
            (battleScene->state_ea8_ == 8 || battleScene->state_ea8_ == 7 || battleScene->state_ea8_ == 1 || battleScene->state_ea8_ == 0 || battleScene->state_ea8_ == 9)) {
        if (battleScene->state_ea8_ == 8)
            ReleaseBACTResources_ov025_021e9558(battleScene->bactResources_2a8_);
        battleScene->flags_55f4_ &= ~0x2000000;
        battleScene->state_ea8_ = 4;
        battleScene->step_eac_ = 0;
        data_ov000_02184220 = 1;
    }
    if (data_ov000_02184220) {
        if (battleScene->state_ea8_ == 7 || battleScene->state_ea8_ == 11) {
            ClearSubOverlayStack_020a1edc();
            PushSubOverlay_020a1ef0(3);
        } else if (battleScene->state_ea8_ == 9 || battleScene->state_ea8_ == 10) {
            ClearSubOverlayStack_020a1edc();
            PushSubOverlay_020a1ef0(1);
        }
        data_ov000_02184220 = 0;
    }
    if (battleScene->slowMotionTimeLeft_6e46_) {
        unsigned int deltaTime = gameState->GetEffectiveDeltaTime();
        int gameSpeed = gameState->GetGameSpeed();
        unsigned int trueDeltaTime = (unsigned int)((float)deltaTime / ((float)gameSpeed / 4096.0f));
        if (trueDeltaTime < battleScene->slowMotionDelayLeft_6e48_) {
            battleScene->slowMotionDelayLeft_6e48_ -= trueDeltaTime;
        } else if (trueDeltaTime < battleScene->slowMotionTimeLeft_6e46_) {
            battleScene->slowMotionTimeLeft_6e46_ -= trueDeltaTime;
            gameState->SetGameSpeed(battleScene->slowMotionSpeed_6e44_);
        } else {
            battleScene->slowMotionDelayLeft_6e48_ = 0;
            battleScene->slowMotionTimeLeft_6e46_ = 0;
            gameState->SetGameSpeed(0x1000);
        }
    }
    if (battleScene->extraSoundSetTimer_7710_ == 0)
        return;
    battleScene->extraSoundSetTimer_7710_ -= (signed char)gameState->GetTickCount();
    if (battleScene->extraSoundSetTimer_7710_ < 0) {
        battleScene->extraSoundSetTimer_7710_ = 0;
        UnloadExtraSoundSet_0205eb80(gSoundEffectManager_02108760);
        battleScene->isExtraSoundSetLoaded_7711_ = 0;
    }
}
