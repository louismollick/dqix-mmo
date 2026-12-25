#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif


struct GameState_02010834;
struct WirelessLockTable_0208ab34;
struct WirelessLock_0208ab34_2;
struct Struct_02048228;
struct Struct_02048284;
extern "C" void* func_0205ec34();
extern "C" void* func_0202ae18();
extern "C" void* GetZone3D_02012fe4();
extern "C" void* __clear(void*, int);
extern "C" void RunDeferredTriggerActions_0206f81c(void*);
extern "C" void QueuePartyMemberStatusPacket_ov017_021c9e00(int, int, int, int);
extern "C" void GetOwnPartyMemberObjectIndices_02010834(GameState_02010834*, int, int*, int*);
extern "C" int IsQueueEmpty_02046b08(void**);
extern "C" int RunTrigger_020649b0(void*, int, void*);
extern "C" void* GetWirelessLockTable_020e2ff8();
extern "C" int GetWirelessLockStatus_020e34bc(WirelessLockTable_0208ab34*, int);
extern "C" int IsLocalWirelessOn_0202b7d8(int*);
extern "C" unsigned char IsOnLadder_02039d7c(char*);
extern "C" int CountWalkingHPRecoveryEquipment_020852a4(unsigned char*);
extern "C" int CountWalkingMPRecoveryEquipment_02085318(unsigned char*);
extern "C" void QueueWirelessLockRequest_020e3368(unsigned char*, unsigned char);
extern "C" void SetPanelShownOnStatsChange_02026f08(unsigned char*, int, int);
extern "C" int func_02048228(Struct_02048228*, int);
extern "C" int RestoreMP_02048284(Struct_02048284*, int);
extern "C" void ReleaseWirelessLock_020e3428(void*, int);
extern "C" void func_020e3468(WirelessLock_0208ab34_2*, int);

struct Struct_0208b0f8 {
    char unknown_0_[4];
    short objectIndex_4_;
    char unknown_6_[0xb2 - 6];
    short moveSpeed_b2_;
    char unknown_b4_[0x130 - 0xb4];
    unsigned int* pStatus_130_;
#if defined(jpn)
    char unknown_134_[0x144 - 0x134];
#else
    char unknown1_134_[0x150 - 0x134];
#endif
    unsigned char* pPartyMemberData_150_;
};
struct Struct_0208b0f8_2 {
    char unknown_0_[0x94];
    unsigned char hpCountdowns_94_[4];
    unsigned char mpCountdowns_98_[4];
    unsigned char isWalkingRecoveryAndPoisonEnabled_9c_;
    char unknown_9d_[0xa8 - 0x9d];
    unsigned char triggerCountdown_a8_;
};
struct Struct_0208b0f8_3 {
    char unknown_0_[0xc];
    unsigned int zoneId_c_;
    char unknown_10_[0x30 - 0x10];
    void* unknown_30_;
};

// USA: UpdateWalkingRecovery_0208b0f8
extern "C" ARM void UpdateWalkingRecovery_0208b0f8(void* walkingEffects) {
    Struct_0208b0f8_2* recoveryState = (Struct_0208b0f8_2*)walkingEffects;
    GameState* gameState;
    void* flagManager;
    GameResources* gameResources;
    int* wireless;
    unsigned char* subScreenDisplay;
    unsigned int isRecoveryPaused;
    int isLockReleaseNeeded;
    void** queue;
    void* lockTable;
    unsigned char* mpCountdowns;
    unsigned char* hpCountdowns;
    Struct_0208b0f8* currentLeader;
    int i;
    int lockStatus;
    Struct_0208b0f8* partyMember;
    int hpRecovery;
    int mpRecovery;
    gameState = GameState::GetInstance();
    gameResources = GetGameResources();
    currentLeader = (Struct_0208b0f8*)gameState->GetUnknownGameObject();
    flagManager = func_0205ec34();
    GetParty_02010828(gameState);
    wireless = (int*)func_0202ae18();
    subScreenDisplay = (unsigned char*)gameResources->unknown_ptr_36d0;
    queue = (void**)gameResources->unknown_ptr_array_36fc[0];
    if (currentLeader == NULL) return;
    isRecoveryPaused = TestFlags04(gameResources, 0x10);
    int memberObjectIndices[4];
    int memberCount;
    __clear(memberObjectIndices, sizeof(memberObjectIndices));
    GetOwnPartyMemberObjectIndices_02010834((GameState_02010834*)gameState, currentLeader->objectIndex_4_, memberObjectIndices, &memberCount);
    if (IsQueueEmpty_02046b08(queue) && currentLeader->moveSpeed_b2_ != 0 && recoveryState->triggerCountdown_a8_ != 0) {
        recoveryState->triggerCountdown_a8_--;
        if (recoveryState->triggerCountdown_a8_ == 0) {
            Struct_0208b0f8_3 triggerResult;
            triggerResult.zoneId_c_ = *(unsigned short*)GetZone3D_02012fe4();
            if (RunTrigger_020649b0(flagManager, 0x19, &triggerResult)) {
                RunDeferredTriggerActions_0206f81c(&triggerResult);
            }
        }
    }
    lockTable = GetWirelessLockTable_020e2ff8();
    isLockReleaseNeeded = 0;
    hpCountdowns = recoveryState->hpCountdowns_94_;
    mpCountdowns = recoveryState->mpCountdowns_98_;
    for (i = 0; i < memberCount; i++) {
        lockStatus = GetWirelessLockStatus_020e34bc((WirelessLockTable_0208ab34*)lockTable, 1);
        partyMember = (Struct_0208b0f8*)gameState->GetPartyMemberByIndex(memberObjectIndices[i]);
        if (!IsLocalWirelessOn_0202b7d8(wireless) || (IsLocalWirelessOn_0202b7d8(wireless) && lockStatus != 1)) {
            if (partyMember == NULL || currentLeader->moveSpeed_b2_ == 0 || IsOnLadder_02039d7c((char*)currentLeader) != 0 ||
                (partyMember->pStatus_130_[0] & 1) || !IsQueueEmpty_02046b08(queue)) {
                isLockReleaseNeeded = 1;
                continue;
            }
        }
        hpRecovery = CountWalkingHPRecoveryEquipment_020852a4(partyMember->pPartyMemberData_150_);
        if (hpRecovery > 0 && recoveryState->isWalkingRecoveryAndPoisonEnabled_9c_ && !isRecoveryPaused) {
            if (hpCountdowns[i] == 0) {
                if (lockStatus != 2 && lockStatus != 1) QueueWirelessLockRequest_020e3368((unsigned char*)lockTable, 1);
                if (lockStatus == 1) {
                    SetPanelShownOnStatsChange_02026f08(subScreenDisplay, (unsigned char)memberObjectIndices[i], 0);
                    if (!(partyMember->pStatus_130_[0] & 1)) func_02048228((Struct_02048228*)partyMember, hpRecovery);
                    hpCountdowns[i] = 0x28;
                    if (IsLocalWirelessOn_0202b7d8(wireless)) QueuePartyMemberStatusPacket_ov017_021c9e00(memberObjectIndices[i], 1, 0, 0);
                    isLockReleaseNeeded = 1;
                }
            } else hpCountdowns[i]--;
        }
        mpRecovery = CountWalkingMPRecoveryEquipment_02085318(partyMember->pPartyMemberData_150_);
        if (mpRecovery > 0 && recoveryState->isWalkingRecoveryAndPoisonEnabled_9c_ && !isRecoveryPaused) {
            if (mpCountdowns[i] == 0) {
                if (lockStatus != 2 && lockStatus != 1) QueueWirelessLockRequest_020e3368((unsigned char*)lockTable, 1);
                if (lockStatus == 1) {
                    SetPanelShownOnStatsChange_02026f08(subScreenDisplay, (unsigned char)memberObjectIndices[i], 0);
                    if (!(partyMember->pStatus_130_[0] & 1)) RestoreMP_02048284((Struct_02048284*)partyMember, mpRecovery);
                    mpCountdowns[i] = 0x28;
                    if (IsLocalWirelessOn_0202b7d8(wireless)) QueuePartyMemberStatusPacket_ov017_021c9e00(memberObjectIndices[i], 1, 1, 0);
                    isLockReleaseNeeded = 1;
                }
            } else mpCountdowns[i]--;
        }
    }
    if (isLockReleaseNeeded) {
        int finalLockStatus = GetWirelessLockStatus_020e34bc((WirelessLockTable_0208ab34*)lockTable, 1);
        if (finalLockStatus == 1) ReleaseWirelessLock_020e3428(lockTable, 1);
        else if ((unsigned int)(finalLockStatus - 3) <= 2) func_020e3468((WirelessLock_0208ab34_2*)lockTable, 1);
    }
}
