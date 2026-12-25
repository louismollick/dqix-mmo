#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_020a1df8 func_020a3b70
#endif

struct Struct_02018300_3;
struct Struct_0206f7f4;
struct Struct_ov017_021ba998 { char unknown_0_[0x5a0]; signed char stringFileIndex_5a0_; char unknown_5a1_[0x5c0 - 0x5a1]; };
struct Struct_ov017_021ba998_2 {
    unsigned char unknown_0_; unsigned char isFinished_1_; char unknown_2_[6];
    SafeAllocator allocator_8_;
    Struct_ov017_021ba998* pChurch_1c_;
    unsigned char visitType_20_; signed char stringFileIndex_21_; unsigned char step_22_;
};
extern "C" unsigned int* GetResources_0200fb8c(int*);
extern "C" unsigned char* GetFollowCamera_020100f8(char*);
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3*, int);
extern "C" void SetCameraFlags_020a28a0(unsigned char*, unsigned char);
extern "C" void ClearCameraFlags_020a28b0(unsigned char*, int);
extern "C" void ReleaseFileTablesForSpace_020a0cc4(unsigned int);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion*, unsigned int);
extern "C" void LoadFileTables_020a0c0c();
extern "C" void func_020a1df8(int);
extern "C" Struct_0206f7f4* GetFacilityTags_0206f504();
extern "C" short func_0206f7f4(Struct_0206f7f4*, int);
extern "C" void func_ov003_02158bb8(Struct_ov017_021ba998*);
extern "C" void SetChurchVisitType_ov003_02159174(void*, unsigned char);
extern "C" void func_ov003_02158a84(Struct_ov017_021ba998*, SafeAllocator*);
extern "C" int IsLocalWirelessHostDisconnected_ov017_021959b4();
extern "C" void func_ov003_02159240(void*);
extern "C" int UpdateChurch_ov003_02158e94(Struct_ov017_021ba998*, int);
extern "C" void RebuildFieldPartyOrder_ov017_02191108(void*, int, int, int, int);
extern "C" void CloseChurch_ov003_02158d4c(Struct_ov017_021ba998*);
extern "C" int GetChurchSavedScreenLayers_ov003_0215916c(void*);
extern "C" void EnablePlayerControl_020397c0(void*);
extern "C" void FreeChurchTaskMemory_ov017_021ba94c(Struct_ov017_021ba998_2*);
extern AllocatorUnion gMainHeap_02114e20;
#define REG_DISPCNT (*(volatile unsigned int*)0x04000000)

// USA: UpdateChurchTask_ov017_021ba998
extern "C" ARM void UpdateChurchTask_ov017_021ba998(Struct_ov017_021ba998_2* churchTask) {
    GameState* gameState = GameState::GetInstance();
    unsigned int* gameResources = GetResources_0200fb8c((int*)gameState);
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    unsigned char* camera = GetFollowCamera_020100f8((char*)gameState);
    SetFlags04((GameResources*)gameResources, 0xc0);
    DisablePlayerControl_020397cc((Struct_02018300_3*)currentLeader, 1);
    SetCameraFlags_020a28a0(camera, 3);
    int tickCount = gameState->GetTickCount();
    if (tickCount < 0) tickCount = 1;
    if (churchTask->step_22_ == 0) {
        ReleaseFileTablesForSpace_020a0cc4(0x16e00);
        void* bufferStart = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x16e00);
        if (!bufferStart) {
            LoadFileTables_020a0c0c(); churchTask->isFinished_1_ = 1;
            return;
        }
        churchTask->allocator_8_.CreateTypeA(bufferStart, 0x16e00);
        churchTask->allocator_8_.Reset();
        churchTask->pChurch_1c_ = (Struct_ov017_021ba998*)churchTask->allocator_8_.Allocate(0x5c0);
        if (!churchTask->pChurch_1c_) {
            LoadFileTables_020a0c0c(); churchTask->isFinished_1_ = 1;
            return;
        }
        func_020a1df8(3);
        short stringFileIndex;
        if (churchTask->visitType_20_) stringFileIndex = churchTask->stringFileIndex_21_ - 1;
        else stringFileIndex = func_0206f7f4(GetFacilityTags_0206f504(), 0) - 1;
        if (stringFileIndex < 0) stringFileIndex = 0;
        churchTask->stringFileIndex_21_ = stringFileIndex;
        func_ov003_02158bb8(churchTask->pChurch_1c_);
        SetChurchVisitType_ov003_02159174(churchTask->pChurch_1c_, churchTask->visitType_20_);
        churchTask->pChurch_1c_->stringFileIndex_5a0_ = churchTask->stringFileIndex_21_;
        func_ov003_02158a84(churchTask->pChurch_1c_, &churchTask->allocator_8_);
        ++churchTask->step_22_;
    } else if (churchTask->step_22_ == 1) {
        if (IsLocalWirelessHostDisconnected_ov017_021959b4()) func_ov003_02159240(churchTask->pChurch_1c_);
        if (UpdateChurch_ov003_02158e94(churchTask->pChurch_1c_, tickCount)) ++churchTask->step_22_;
    } else if (churchTask->step_22_ == 2) {
        RebuildFieldPartyOrder_ov017_02191108(GetGameResources(), 1, 1, 1, 1);
        CloseChurch_ov003_02158d4c(churchTask->pChurch_1c_);
        ++churchTask->step_22_;
    } else if (churchTask->step_22_ == 3) {
        int savedMainScreenLayers = GetChurchSavedScreenLayers_ov003_0215916c(churchTask->pChurch_1c_);
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | savedMainScreenLayers << 8;
        ClearFlags04((GameResources*)gameResources, 0xc0);
        EnablePlayerControl_020397c0(currentLeader);
        ClearCameraFlags_020a28b0(camera, 3);
        FreeChurchTaskMemory_ov017_021ba94c(churchTask);
        LoadFileTables_020a0c0c();
        churchTask->isFinished_1_ = 1;
    }
}
