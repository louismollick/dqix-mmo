#include <globaldefs.h>
#include "GameState/Field3b0.h"
#include "GameState/GameState.h"
#include "Resource/MessageUpdate.h"
#include "Resource/MessageSystem.h"
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_0208a9b4 func_0208b2a8
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

struct LocalWireless_0202c1a4;
struct QueueNode_02015438;
struct Queue_0203d028_4;
struct Struct_0208b088;
struct Struct_0203dd20_2;
struct EffectManager_020579b4;
struct Struct_0214e34c;
struct Struct_ov017_021d82fc_6 { char unknown_0_[0xe]; unsigned char effectKind_e_; };
extern "C" void* func_0202ae18();
extern "C" Zone3D* GetZone3D_02012fe4();
extern "C" EffectManager_020579b4* GetEffectManager_02057924();
extern "C" void* GetBattleNumberPopups_02039e70();
extern "C" void* GetNPCManager_0203cf4c();
extern "C" void* GetZoneAndSavedCamera_02010768(void*);
extern "C" int GetMessageWindow_020421a0();
extern "C" Struct_0214e34c* GetTimedMessageQueue_020d7a50();
extern "C" void* GetWirelessLockTable_020e2ff8();
extern "C" void UpdateInputDirection_ov017_0218d8cc(GameResources*);
extern "C" unsigned char GetGameMode_0200fb9c(char*);
extern "C" int GetTitleState_0201201c(void*);
void Stub(GameResources*);
extern "C" void UpdateLocalWirelessPlayers_ov017_021941fc(GameResources*);
extern "C" void ApplyPlayerControlRequest_02039830(void*);
extern "C" void ResetInteractionPrompt_ov017_0219a674(unsigned char*);
extern "C" void UpdateZone_02015438(void*);
extern "C" void SleepOrCycleCurrentContext_020d9834(int);
extern "C" void UpdateSubScreenDisplay_02022dc8(void*);
extern "C" void UpdatePutMapAwayButton_ov017_021a624c(GameResources*);
extern "C" int GetQueueHeadType_02046b24(QueueNode_02015438**);
extern "C" void UpdateMenuIconTouch_ov017_0219a6b8(GameResources*);
extern "C" void func_020966e0(void*);
extern "C" void UpdateTaskQueue_ov017_021a3498(Queue_0203d028_4*);
extern "C" void UpdateShipAndLanding_020a654c(GameResources*);
extern "C" void func_020ac9ac(GameResources*);
extern "C" void UpdatePalSharedTimes_02011b68(GameState*);
extern "C" int GetCameraClassFlags_0202e09c(int);
extern "C" void UpdateFollowCamera_020a20d8(void*);
extern "C" void UpdateBattleCamera_ov000_0216d464(void*);
extern "C" void UpdateBoneCamera_0204a170(void*);
extern "C" void UpdateDayTimer_ov017_0218d0ec(GameResources*);
extern "C" int IsLocalWirelessOn_0202b7d8(int*);
extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(LocalWireless_0202c1a4*);
extern "C" void UpdateActiveZoneMonsterSpawns_ov017_021a205c(GameResources*);
extern "C" int TryStartFieldBattle_ov017_02196430(GameResources*);
extern "C" int TryStartShipEncounter_ov017_02196c4c(GameResources*);
extern "C" void func_ov017_021c25ac(GameResources*);
extern "C" void UpdateInteractionTarget_ov017_021a476c(GameResources*);
extern "C" void UpdateZoneFeatureInteractions_ov017_0219755c(unsigned char*);
extern "C" void UpdateFieldMenuButtons_ov017_021a51a4(GameResources*);
extern "C" void QueueBattleRecordsTask_ov017_021c05f4(GameResources*, int, int, int);
extern "C" void* GetFieldItemSpotMarkers_0208e9e8();
extern "C" void UpdateFieldItemSpots_0208ec78(void*);
extern "C" void func_0208f4e4(unsigned char*);
extern "C" void* func_0208a9b4();
extern "C" void func_0208b088(Struct_0208b088*);
extern "C" void UpdateNPCs_0203dd20(Struct_0203dd20_2*);
extern "C" void func_ov017_0218d06c(GameResources*);
extern "C" void func_020da2fc(Struct_ov017_021d82fc_6*);
extern "C" void UpdateEffects_020579b4(EffectManager_020579b4*, int);
extern "C" void UpdateMemberContactsAndMonsterCollision_ov017_02192700(GameResources*);
extern "C" void UpdateTimedMessageQueue_020d7b04(Struct_0214e34c*);
extern "C" void func_ov028_021d9734();
extern "C" void UpdateZoneExits_ov017_0219ca88(GameResources*);
extern "C" void func_ov017_02191bdc(unsigned char*, int);
extern "C" void UpdateGestureMenu_ov017_02199f08(GameResources*);
extern "C" void UpdateInteractionPrompt_ov017_0219aa7c(GameResources*);
extern "C" int* GetNoticeQueue_020936f8();
extern "C" void UpdateNoticeQueue_02093b90(int*, unsigned int);
extern "C" void DecrementInputCooldown_ov017_021a4e48(unsigned char*);
void UpdateBrightnessTransitions(GameResources*);
extern "C" void func_020e30f0(void*);
extern "C" void func_ov017_0218d818(unsigned char*);
extern Struct_ov017_021d82fc_6 data_ov017_021d82fc;

// USA: UpdateGameFrame_ov017_0218cbd4
extern "C" ARM void UpdateGameFrame_ov017_0218cbd4(GameResources* gameResources) {
    GameState* gameState = GameState::GetInstance();
    void* wireless = func_0202ae18();
    Zone3D* zone = GetZone3D_02012fe4();
    EffectManager_020579b4* effectManager = GetEffectManager_02057924();
    GetBattleNumberPopups_02039e70();
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    unsigned int ticks = gameState->GetTickCount();
    Struct_0203dd20_2* npcManager = (Struct_0203dd20_2*)GetNPCManager_0203cf4c();
    void** zoneAndSavedCamera = (void**)GetZoneAndSavedCamera_02010768(gameState);
    MessageWindow_02021b84* messageWindow = (MessageWindow_02021b84*)GetMessageWindow_020421a0();
    Struct_0214e34c* timedMessageQueue = GetTimedMessageQueue_020d7a50();
    void* lockTable = GetWirelessLockTable_020e2ff8();
    UpdateInputDirection_ov017_0218d8cc(gameResources);
    int isTitleScreen = 0;
    if (GetGameMode_0200fb9c((char*)gameState) == 6 || GetTitleState_0201201c(gameState) == 5) isTitleScreen = 1;
    int hasExtraSleeps = 0;
    if (TestFlags00(gameResources, 0x4000)) hasExtraSleeps = 1;
    Stub(gameResources);
    UpdateLocalWirelessPlayers_ov017_021941fc(gameResources);
    if (!isTitleScreen) {
        ApplyPlayerControlRequest_02039830(currentLeader);
        (*(Vector3i*)(gameResources->unknown_432c + 0x1c)) = currentLeader->obj3D_.position_;
    }
    ResetInteractionPrompt_ov017_0219a674(gameResources->unknown_36b4_);
    if (!TestFlags00(gameResources, 4)) {
        UpdateZone_02015438(zone);
        if (hasExtraSleeps) SleepOrCycleCurrentContext_020d9834(1);
    }
    if (!isTitleScreen && *zoneAndSavedCamera) UpdateZone_02015438(*zoneAndSavedCamera);
    UpdateSubScreenDisplay_02022dc8(gameResources->unknown_ptr_36d0);
    UpdatePutMapAwayButton_ov017_021a624c(gameResources);
    if (GetQueueHeadType_02046b24((QueueNode_02015438**)gameResources->unknown_ptr_array_36fc[0]) != 3)
        UpdateMenuIconTouch_ov017_0219a6b8(gameResources);
    if (messageWindow->isOpen_998_ && !((unsigned char*)gameResources->unknown_ptr_array_3afc[13])[2]) {
        messageWindow->func_020444d4(ticks);
    }
    func_020966e0(gameResources->unknown_ptr_4328);
    UpdateTaskQueue_ov017_021a3498((Queue_0203d028_4*)gameResources->unknown_ptr_array_36fc[0]);
    UpdateShipAndLanding_020a654c(gameResources);
    func_020ac9ac(gameResources);
    UpdatePalSharedTimes_02011b68(gameState);
    void* camera = func_020100bc(gameState);
    if (camera) {
        if (GetCameraClassFlags_0202e09c((int)camera) & 4) UpdateFollowCamera_020a20d8(camera);
        else if (GetCameraClassFlags_0202e09c((int)camera) & 8) UpdateBattleCamera_ov000_0216d464(camera);
        else if (GetCameraClassFlags_0202e09c((int)camera) & 16) UpdateBoneCamera_0204a170(camera);
    }
    UpdateDayTimer_ov017_0218d0ec(gameResources);
    if (GetQueueHeadType_02046b24((QueueNode_02015438**)gameResources->unknown_ptr_array_36fc[0]) != 3) {
        if (!IsLocalWirelessOn_0202b7d8((int*)wireless) || GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4*)wireless) == 0)
            UpdateActiveZoneMonsterSpawns_ov017_021a205c(gameResources);
    }
    int fieldBattleResult = TryStartFieldBattle_ov017_02196430(gameResources);
    int countdownBattleResult = TryStartShipEncounter_ov017_02196c4c(gameResources);
    if (fieldBattleResult == 2 || countdownBattleResult == 2) gameResources->unknown_42e3_[5] = 0;
    if (!isTitleScreen) {
        func_ov017_021c25ac(gameResources);
        if (GetQueueHeadType_02046b24((QueueNode_02015438**)gameResources->unknown_ptr_array_36fc[0]) != 3 &&
            GetQueueHeadType_02046b24((QueueNode_02015438**)gameResources->unknown_ptr_array_36fc[0]) != 2 && !gameResources->unknown_3658_[0]) {
            UpdateInteractionTarget_ov017_021a476c(gameResources);
            UpdateZoneFeatureInteractions_ov017_0219755c((unsigned char*)gameResources);
            UpdateFieldMenuButtons_ov017_021a51a4(gameResources);
            QueueBattleRecordsTask_ov017_021c05f4(gameResources, 1, 0, 1);
        }
        if (GetQueueHeadType_02046b24((QueueNode_02015438**)gameResources->unknown_ptr_array_36fc[0]) != 3) {
            UpdateFieldItemSpots_0208ec78(GetFieldItemSpotMarkers_0208e9e8());
            func_0208f4e4((unsigned char*)zone->unk_2664);
        }
        if (!((unsigned char*)gameResources->unknown_ptr_array_3afc[13])[2]) func_0208b088((Struct_0208b088*)func_0208a9b4());
        UpdateNPCs_0203dd20(npcManager);
        if (hasExtraSleeps) SleepOrCycleCurrentContext_020d9834(0);
        func_ov017_0218d06c(gameResources);
        if (hasExtraSleeps) SleepOrCycleCurrentContext_020d9834(0);
        if (data_ov017_021d82fc.effectKind_e_) func_020da2fc(&data_ov017_021d82fc);
        UpdateEffects_020579b4(effectManager, ticks);
        if (!zone->unknown_424_) UpdateMemberContactsAndMonsterCollision_ov017_02192700(gameResources);
        if (!TestFlags00(gameResources, 16))
            UpdateTaskQueue_ov017_021a3498((Queue_0203d028_4*)gameResources->unknown_ptr_array_36fc[1]);
        if (!TestFlags00(gameResources, 128))
            UpdateTaskQueue_ov017_021a3498((Queue_0203d028_4*)gameResources->unknown_ptr_array_36fc[2]);
        UpdateTimedMessageQueue_020d7b04(timedMessageQueue);
        if (TestFlags00(gameResources, 0x1000)) func_ov028_021d9734();
        if (hasExtraSleeps) SleepOrCycleCurrentContext_020d9834(1);
    }
    UpdateZoneExits_ov017_0219ca88(gameResources);
    func_ov017_02191bdc((unsigned char*)gameResources, 0);
    if (!isTitleScreen) {
        UpdateGestureMenu_ov017_02199f08(gameResources);
        UpdateInteractionPrompt_ov017_0219aa7c(gameResources);
    }
    int* noticeQueue = GetNoticeQueue_020936f8();
    UpdateNoticeQueue_02093b90(noticeQueue, gameState->GetTickCount());
    DecrementInputCooldown_ov017_021a4e48((unsigned char*)gameResources);
    UpdateBrightnessTransitions(gameResources);
    if (hasExtraSleeps) SleepOrCycleCurrentContext_020d9834(0);
    func_020e30f0(lockTable);
    func_ov017_0218d818((unsigned char*)gameResources);
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
