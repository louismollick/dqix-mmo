#include <globaldefs.h>
#include "Resource/QuestScript.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/HPXEAllocator.h"
#include "Filesystem/BackgroundLoader.h"

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif
struct Struct_020da034 { char unknown_0_[8]; unsigned short unknown_8_; char unknown_a_[2]; int loadTaskIds_c_[1]; int questId_10_; };
struct AllocatorTypeB_02114e20 { void* unknown_0_; HPXEAllocator* pHPXEAllocator_4_; };
extern "C" int* GetQuestManager_02094d6c();
extern "C" unsigned int GetMaxPossibleAllocation_02012dd0(AllocatorTypeB_02114e20*);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion*, unsigned int);
extern "C" void func_02012da4(AllocatorUnion*, void*);
extern "C" void func_020da034(Struct_020da034*, int);
extern "C" void CancelQuest_02095d30(int*, int, int);
extern AllocatorUnion gMainHeap_02114e20;

// USA: CancelQuestFromLoadedFile_020da074
extern "C" ARM void CancelQuestFromLoadedFile_020da074(Struct_020da034* task) {
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    int* questManager = GetQuestManager_02094d6c();
    void* fileData;
    unsigned int fileSize;
    loader->GetLoadedFileByID(task->loadTaskIds_c_[0], &fileData, &fileSize);
    if (GetMaxPossibleAllocation_02012dd0((AllocatorTypeB_02114e20*)&gMainHeap_02114e20) > 0x400) {
        SafeAllocator allocator;
        allocator.ResetAllocatorPointer();
        void* allocatorBlock = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x400);
        allocator.CreateTypeA(allocatorBlock, 0x400);
        allocator.Reset();
        RunQuestCancelScript_0209576c((Struct_020956b8*)questManager, &allocator, fileData, fileSize, 0);
        CancelQuest_02095d30(questManager, task->questId_10_, 0);
        SignedAllocatorHeader* signedAllocator = allocator.GetSignedAllocator();
        if (signedAllocator) {
            allocator.Destroy();
            func_02012da4(&gMainHeap_02114e20, signedAllocator);
        }
    }
    func_020da034(task, 0);
}
