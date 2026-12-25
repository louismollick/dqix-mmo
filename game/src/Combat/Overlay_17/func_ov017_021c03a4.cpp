#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/OverlayId.h"

struct AllocatorUnion;
struct VRAMBankSwitch_020979c0;

extern "C" void ReleaseFileTablesForSpace_020a0cc4(unsigned int neededSize);
extern "C" void LoadFileTables_020a0c0c(void);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern "C" void InitVRAMBankSwitch_020979c0(VRAMBankSwitch_020979c0* bankSwitch, unsigned char layoutId);
extern "C" void LoadOverlay_020a1940(unsigned int overlayId);
extern "C" void PushSubOverlay_020a1ef0(int subOverlayEntry);
extern "C" void PopSubOverlay_020a1f4c(int isPreviousReloaded);
extern "C" void ResetDefeatedMonsterListMenu_ov014_02186a70(void* defeatedMonsterList);
extern "C" void func_ov014_021868b8(void* arg0, SafeAllocator* arg1);
extern "C" int func_ov014_02186bc8(void* arg0, unsigned int arg1);
extern "C" void func_ov014_02186b30(void* arg0);
extern "C" int UpdateVRAMBankSwitchLoad_02097a04(void* bankSwitch);
extern "C" void RestoreVRAMBanks_02097b34(void* bankSwitch);
extern char gMainHeap_02114e20;

struct Struct_ov017_021c03a4 {
    char unknown_0_;
    unsigned char isFinished_1_;
    char unknown_2_[8 - 2];
    SafeAllocator allocator_8_;
    void* pBankSwitch_1c_;
    void* pDefeatedMonsterList_20_;
    unsigned char step_24_;
};

extern "C" void FreeDefeatedMonsterListTaskMemory_ov017_021c0364(Struct_ov017_021c03a4* task);

// USA: UpdateDefeatedMonsterListTask_ov017_021c03a4
extern "C" ARM void UpdateDefeatedMonsterListTask_ov017_021c03a4(Struct_ov017_021c03a4* task) {
    if (task->step_24_ == 0) {
        *(unsigned short*)0x4000304 |= 0x8000;
        ReleaseFileTablesForSpace_020a0cc4(0x3f000);
        void* bufferStart = AllocateRoundedSize_02012d88((AllocatorUnion*)&gMainHeap_02114e20, 0x3f000);
        if (bufferStart == NULL) {
            LoadFileTables_020a0c0c();
            task->isFinished_1_ = 1;
            return;
        }
        task->allocator_8_.CreateTypeA(bufferStart, 0x3f000);
        task->allocator_8_.Reset();
        task->pBankSwitch_1c_ = task->allocator_8_.Allocate(0x20);
        task->pDefeatedMonsterList_20_ = task->allocator_8_.Allocate(0x194);
        if (task->pBankSwitch_1c_ == NULL || task->pDefeatedMonsterList_20_ == NULL) {
            LoadFileTables_020a0c0c();
            task->isFinished_1_ = 1;
            return;
        }
        InitVRAMBankSwitch_020979c0((VRAMBankSwitch_020979c0*)task->pBankSwitch_1c_, 1);
        LoadOverlay_020a1940(OVERLAY_ID(14));
        PushSubOverlay_020a1ef0(1);
        ResetDefeatedMonsterListMenu_ov014_02186a70(task->pDefeatedMonsterList_20_);
        func_ov014_021868b8(task->pDefeatedMonsterList_20_, &task->allocator_8_);
        task->step_24_++;
        return;
    }
    if (task->step_24_ == 1) {
        if (UpdateVRAMBankSwitchLoad_02097a04(task->pBankSwitch_1c_)) {
            task->step_24_++;
        }
        return;
    }
    if (task->step_24_ == 2) {
        if (func_ov014_02186bc8(task->pDefeatedMonsterList_20_, GameState::GetInstance()->GetTickCount())) {
            task->step_24_++;
        }
        return;
    }
    if (task->step_24_ != 3) {
        return;
    }
    func_ov014_02186b30(task->pDefeatedMonsterList_20_);
    RestoreVRAMBanks_02097b34(task->pBankSwitch_1c_);
    FreeDefeatedMonsterListTaskMemory_ov017_021c0364(task);
    LoadFileTables_020a0c0c();
    PopSubOverlay_020a1f4c(1);
    task->isFinished_1_ = 1;
}
