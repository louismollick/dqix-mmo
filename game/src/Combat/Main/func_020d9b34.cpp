#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "Memory/SafeAllocator.h"
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define REGION_VALUE(jpnValue, usaValue) jpnValue
extern const char data_020f2a18[];
extern "C" void LoadStringList_020728ac(int, int, void*, int, int, unsigned short, unsigned char);
struct StringList_02072a68_2;
extern "C" void* FindStringInList_02072a68(StringList_02072a68_2*, int);
extern "C" void StartMessage_0204500c(void*, void*, int);
#else
#define REGION_VALUE(jpnValue, usaValue) usaValue
#endif

extern AllocatorUnion gMainHeap_02114e20;
extern const char gQuestMessageStringPath_020f2810[];
extern const char gQuestMessageStringFileName_020f2826[];

struct AllocatorTypeB_02114e20;
extern "C" unsigned int GetMaxPossibleAllocation_02012dd0(AllocatorTypeB_02114e20* allocator);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern "C" void* func_020d6c00(void);
extern "C" void SetGlobalFlags_020466e4(unsigned int* globalFlags, unsigned int mask);
struct Struct_02018300_3;
extern "C" void DisablePlayerControl_020397cc(struct Struct_02018300_3* object, int standStill);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void ClearMessageParams_02046380(void* window);
#if !defined(jpn)
extern "C" void StartMessage_0204500c(void* window, void* text, int arg2, int arg3);
#endif
struct Struct_02046574_2;
extern "C" void SetMessageString_02046574(struct Struct_02046574_2* window, int index, char* text);
struct Struct_0201099c_3;

struct Struct_020d9b34 {
    char unknown_0_[REGION_VALUE(0x24, 0x58)];
    SafeAllocator unknown_58_;
};
extern "C" void func_020d9d60(struct Struct_020d9b34* arg0);

struct Struct_020d9b34_2 {
    unsigned char unknown_0_[0x1];
    unsigned char isFinished_1_;
    unsigned char unknown_2_[0x8 - 0x2];
    signed char stringIndex_8_;
    unsigned char step_9_;
    unsigned char unknown_a_[0xc - 0xa];
    int loadTaskId_c_;
    char worldOwnerName_10_[REGION_VALUE(0x1c, 0x40) - 0x10];
    char stringList_40_[REGION_VALUE(0x24 - 0x1c, 0x58 - 0x40)];
    SafeAllocator allocator_58_;
};

// USA: UpdateQuestMessageTask_020d9b34
extern "C" ARM void UpdateQuestMessageTask_020d9b34(struct Struct_020d9b34_2* task) {
    if (task->step_9_ == 0) {
        if (GetMaxPossibleAllocation_02012dd0((AllocatorTypeB_02114e20*)&gMainHeap_02114e20) < 0x400) {
            task->isFinished_1_ = 1;
            return;
        }
        DisablePlayerControl_020397cc((struct Struct_02018300_3*)GameState::GetInstance()->GetUnknownGameObject(), 1);
        SetGlobalFlags_020466e4((unsigned int*)func_020d6c00(), 0xe);
        task->allocator_58_.ResetAllocatorPointer();
        task->allocator_58_.CreateTypeA(AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x400), 0x400);
        task->allocator_58_.Reset();
#if defined(jpn)
        task->loadTaskId_c_ = BackgroundLoader::GetInstance()->QueueLoadFile(data_020f2a18, NULL);
#else
        task->loadTaskId_c_ = BackgroundLoader::GetInstance()->QueueLoadFileInGP2(gQuestMessageStringPath_020f2810, gQuestMessageStringFileName_020f2826, NULL);
#endif
        task->step_9_++;
    } else if (task->step_9_ == 1) {
        BackgroundLoader* loader = BackgroundLoader::GetInstance();
        if (loader->GetTaskStatus(task->loadTaskId_c_) == 0) return;
        if (loader->GetDetailedTaskStatus(task->loadTaskId_c_) != 2) {
            loader->RemoveTask(task->loadTaskId_c_);
            task->loadTaskId_c_ = -1;
            func_020d9d60((struct Struct_020d9b34*)task);
            task->isFinished_1_ = 1;
        } else {
            void* fileData;
            unsigned int fileSize;
            loader->GetLoadedFileByID(task->loadTaskId_c_, &fileData, &fileSize);
#if defined(jpn)
            LoadStringList_020728ac((int)&task->stringList_40_, (int)&task->allocator_58_, fileData, fileSize, 0, 0, 0);
#else
            ((StringList*)(&task->stringList_40_))->LoadFromMemory((SafeAllocator*)(&task->allocator_58_), (const void*)(fileData), fileSize);
#endif
            loader->RemoveTask(task->loadTaskId_c_);
            task->loadTaskId_c_ = -1;
            task->step_9_++;
        }
    } else if (task->step_9_ == 2) {
        FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
        ClearLoadedFontSets_02094b40(fontLoader);
        CancelFontLoad_02094ab0(fontLoader);
        RequestSingleFontLoad_02094b30(fontLoader, 0x207, 0);
        task->step_9_++;
    } else if (task->step_9_ == 3) {
        if (UpdateFontLoad_02094b4c(GetFontLoader_02094a00()) == 0) return;
        void* messageWindow = (void*)GetMessageWindow_020421a0();
        ClearMessageParams_02046380(messageWindow);
        SetMessageString_02046574((struct Struct_02046574_2*)messageWindow, 0, task->worldOwnerName_10_);
#if defined(jpn)
        StartMessage_0204500c(messageWindow, FindStringInList_02072a68((StringList_02072a68_2*)&task->stringList_40_, task->stringIndex_8_), 0);
#else
        StartMessage_0204500c(messageWindow, (void*)((int)((StringList*)((struct Struct_0201099c_3*)&task->stringList_40_))->GetString(task->stringIndex_8_)), 0, 0xe3);
#endif
        *(int*)((char*)messageWindow + REGION_VALUE(0x868, 0x998)) = 1;
        task->step_9_++;
    } else if (task->step_9_ == 4) {
        if (*(int*)((char*)GetMessageWindow_020421a0() + REGION_VALUE(0x868, 0x998)) == 0) {
            func_020d9d60((struct Struct_020d9b34*)task);
            task->isFinished_1_ = 1;
        }
    }
}
