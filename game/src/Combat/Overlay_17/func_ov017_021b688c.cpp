#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include <GameState/GameState.h>
#include <Memory/SafeAllocator.h>
#include <NitroSDK/Graphics.h>
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_020a1df8 func_020a3b70
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif


struct Struct_02018300_3;
struct Queue_02038598_5;
struct Struct_ov017_021b688c {
#if defined(jpn)
    char unknown_0_[0x218];
#else
    char unknown1_0_[0x330];
#endif
    unsigned int savedMainScreenLayers_330_;
#if defined(jpn)
    char unknown_21c_[0x2a8 - 0x21c];
#else
    char unknown_334_[0x480 - 0x334];
#endif
    short selectedMemberId_480_;
    char unknown_482_[0x4a1 - 0x482];
    unsigned char entryKind_4a1_;
    char unknown_4a2_[0x22];
};
struct Struct_ov017_021b688c_2 {
    unsigned char unknown_0_;
    unsigned char isFinished_1_;
    char unknown_2_[6];
    SafeAllocator allocator_8_;
    unsigned char isPavo_1c_;
    unsigned char step_1d_;
    unsigned char unknown_1e_;
    unsigned char entryKind_1f_;
    signed char selectedMemberId_20_;
    char unknown_21_[3];
    Struct_ov017_021b688c* pPattyMenu_24_;
};
struct Struct_ov000_02175808_4 { char unknown_0_[0xf78]; signed char memberObjectIndices_f78_[4]; unsigned char memberCount_f7c_; };
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3*, int);
extern "C" int GetResources_0200fb8c(int*);
extern "C" int GetFollowCamera_020100f8(char*);
extern "C" void SetCameraFlags_020a28a0(unsigned char*, unsigned char);
extern "C" void ReleaseFileTablesForSpace_020a0cc4(int);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion*, unsigned int);
extern AllocatorUnion gMainHeap_02114e20;
extern "C" void LoadFileTables_020a0c0c();
extern "C" void func_020a1df8(int);
extern "C" void func_ov003_0215f9c0(Struct_ov017_021b688c*, int);
extern "C" void CreatePattyPavoMenuAllocators_ov003_0215f8cc(Struct_ov017_021b688c*, SafeAllocator*);
extern "C" void DisableCameraTurning_020a27b8(unsigned char*);
extern "C" int UpdatePattyPavoMenu_ov003_0215fce8(Struct_ov017_021b688c*, unsigned int);
extern "C" void ClosePattyPavoMenu_ov003_0215fb94(Struct_ov017_021b688c*);
extern "C" void func_ov017_021b67d8(Struct_ov017_021b688c_2*);
extern "C" int IsTypeInQueue_02046b60(Queue_02038598_5*, int);
extern "C" void EnablePlayerControl_020397c0(void*);
extern "C" int IsLocalWirelessHostDisconnected_ov017_021959b4();
extern "C" void EnableCameraTurning_020a27ac(void*);
extern "C" void ClearCameraFlags_020a28b0(unsigned char*, int);
extern "C" void* func_0205ec34();
extern "C" void* GetParty_02010828(GameState*);
extern "C" void RecordEquippedWardrobeItems_0206e424(void*, int);

// USA: UpdatePattyMenuTask_ov017_021b688c
extern "C" ARM void UpdatePattyMenuTask_ov017_021b688c(Struct_ov017_021b688c_2* task) {
    GameState* gameState = GameState::GetInstance();
    Struct_02018300_3* currentLeader = (Struct_02018300_3*)gameState->GetUnknownGameObject();
    DisablePlayerControl_020397cc(currentLeader, 1);
    GameResources* gameResources = (GameResources*)GetResources_0200fb8c((int*)gameState);
    SetFlags04(gameResources, 0xc0);
    SetCameraFlags_020a28a0((unsigned char*)GetFollowCamera_020100f8((char*)gameState), 1);
    if (task->step_1d_ == 0) {
        ReleaseFileTablesForSpace_020a0cc4(0x1b800);
        void* bufferStart = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x1b800);
        if (!bufferStart) {
            LoadFileTables_020a0c0c();
            task->isFinished_1_ = 1;
            return;
        }
        task->allocator_8_.CreateTypeA(bufferStart, 0x1b800);
        task->allocator_8_.Reset();
        task->pPattyMenu_24_ = (Struct_ov017_021b688c*)task->allocator_8_.Allocate(sizeof(Struct_ov017_021b688c));
        if (!task->pPattyMenu_24_) {
            LoadFileTables_020a0c0c();
            task->isFinished_1_ = 1;
            return;
        }
        func_020a1df8(3);
        func_ov003_0215f9c0(task->pPattyMenu_24_, task->isPavo_1c_);
        task->pPattyMenu_24_->entryKind_4a1_ = task->entryKind_1f_;
        task->pPattyMenu_24_->selectedMemberId_480_ = task->selectedMemberId_20_;
        CreatePattyPavoMenuAllocators_ov003_0215f8cc(task->pPattyMenu_24_, &task->allocator_8_);
        DisableCameraTurning_020a27b8((unsigned char*)GetFollowCamera_020100f8((char*)gameState));
        task->step_1d_++;
    } else if (task->step_1d_ == 1) {
        if (!UpdatePattyPavoMenu_ov003_0215fce8(task->pPattyMenu_24_, gameState->GetTickCount())) return;
        FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
        ClearLoadedFontSets_02094b40(fontLoader);
        CancelFontLoad_02094ab0(fontLoader);
        RequestFontLoad_02094b34(fontLoader, 0x6f, 0x1388, 1, 1);
        task->step_1d_++;
    } else if (task->step_1d_ == 2) {
        if (!UpdateFontLoad_02094b4c(GetFontLoader_02094a00())) return;
        ClosePattyPavoMenu_ov003_0215fb94(task->pPattyMenu_24_);
        task->step_1d_++;
    } else if (task->step_1d_ == 3) {
        DISPCNT = (task->pPattyMenu_24_->savedMainScreenLayers_330_ << 8) | (DISPCNT & ~0x1f00);
        task->step_1d_++;
        func_ov017_021b67d8(task);
        task->isFinished_1_ = 1;
        Queue_02038598_5* taskQueue = (Queue_02038598_5*)gameResources->unknown_ptr_array_36fc[0];
        if (IsTypeInQueue_02046b60(taskQueue, 4) || IsTypeInQueue_02046b60(taskQueue, 0x18)) {
            DisablePlayerControl_020397cc(currentLeader, 1);
            return;
        }
        ClearFlags04(gameResources, 0xc0);
        EnablePlayerControl_020397c0(currentLeader);
        unsigned char* camera = (unsigned char*)GetFollowCamera_020100f8((char*)gameState);
        if (!IsLocalWirelessHostDisconnected_ov017_021959b4()) EnableCameraTurning_020a27ac(camera);
        ClearCameraFlags_020a28b0(camera, 2);
        void* flagManager = func_0205ec34();
        GetParty_02010828(gameState);
        Struct_ov000_02175808_4* party = (Struct_ov000_02175808_4*)GetParty_02010828(gameState);
        for (int i = 0; i < party->memberCount_f7c_; i++) RecordEquippedWardrobeItems_0206e424(flagManager, party->memberObjectIndices_f78_[i]);
    }
}
