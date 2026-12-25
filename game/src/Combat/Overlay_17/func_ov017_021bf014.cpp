#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "Filesystem/BackgroundLoader.h"
#include "std_library_functions.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct StringListEntry_02072a68 { short id_0_; void* pText_4_; };
struct StringList_02072a68_2 { StringListEntry_02072a68* unknown_0_; short capacity_4_; };
struct Struct_ov017_021bf014 { char unknown_0_[8]; int step_8_; StringList_02072a68_2 stringList_c_; SafeAllocator allocator_14_; int loadTaskId_28_; };
struct Struct_02046574_2;
#if defined(jpn)
enum { Enum_ov017_021bf014_92 = 0x28, Enum_ov017_021bf014_712 = 0x218, Enum_ov017_021bf014_2456 = 0x868,
       Enum_ov017_021bf014_2464 = 0x870, Enum_ov017_021bf014_6578 = 0x17e2, Enum_ov017_021bf014_800 = 0x1f4 };
extern const char gTreasureMapSearchEndStringPath_ov017_jpn_021d86d4[];
#else
enum { Enum_ov017_021bf014_92 = 0x5c, Enum_ov017_021bf014_712 = 0x2c8, Enum_ov017_021bf014_2456 = 0x998,
       Enum_ov017_021bf014_2464 = 0x9a0, Enum_ov017_021bf014_6578 = 0x19b2, Enum_ov017_021bf014_800 = 0x320 };
#endif

struct TimedMessageQueue_020d7aa0_2;
struct Struct_02018300_3;
extern AllocatorUnion gMainHeap_02114e20;
extern char gTreasureMapSearchEndStringPath_ov017_021d7ec0[];
extern char gTreasureMapSearchEndStringFileName_ov017_021d7ed5[];
extern "C" void func_0202ae18();
extern "C" Struct_02046574_2* GetMessageWindow_020421a0();
extern "C" void* GetZone3D_02012fe4();
extern "C" unsigned char* GetFollowCamera_020100f8(char*);
extern "C" TimedMessageQueue_020d7aa0_2* GetTimedMessageQueue_020d7a50();
extern "C" void ClearTimedMessageQueue_020d7aa0(TimedMessageQueue_020d7aa0_2*);
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3*, int);
extern "C" void DisableCameraTurning_020a27b8(unsigned char*);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion*, unsigned int);
extern "C" void LoadStringList_020728ac(StringList_02072a68_2*, SafeAllocator*, void*, unsigned int, int, int, int);
extern "C" void ClearMessageParams_02046380(Struct_02046574_2*);
extern "C" void SetMessageString_02046574(Struct_02046574_2*, int, char*);
extern "C" char* FindStringInList_02072a68(StringList_02072a68_2*, int);
extern "C" void StartMessage_0204500c(Struct_02046574_2*, char*, int
#if !defined(jpn)
    , int
#endif
);
extern "C" int GetMessageChoice_020457e0(Struct_02046574_2*);
extern "C" void StopFollowingTreasureMap_020116c8(void*);
extern "C" void RestartMapDisplay_020dc2d0(int);
extern "C" void ResetMessageWindow_02043204(char*);
extern "C" void EnablePlayerControl_020397c0(void*);
extern "C" void func_ov017_021bf398(char*);

// USA: UpdateStopFollowingTreasureMapTask_ov017_021bf014
extern "C" ARM void UpdateStopFollowingTreasureMapTask_ov017_021bf014(Struct_ov017_021bf014* task) {
    GameState* gameState = GameState::GetInstance();
    func_0202ae18();
    GetGameResources();
    Struct_02046574_2* messageWindow = GetMessageWindow_020421a0();
    GetZone3D_02012fe4();
    GrottoStruct* grotto = gameState->GetGrottoStruct();
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    unsigned char* camera = GetFollowCamera_020100f8((char*)gameState);
    if (task->step_8_ == 0) {
        ClearTimedMessageQueue_020d7aa0(GetTimedMessageQueue_020d7a50());
        DisablePlayerControl_020397cc((Struct_02018300_3*)currentLeader, 1);
        DisableCameraTurning_020a27b8(camera);
        void* bufferStart = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, Enum_ov017_021bf014_800);
        task->allocator_14_.CreateTypeA(bufferStart, Enum_ov017_021bf014_800);
#if defined(jpn)
        task->loadTaskId_28_ = BackgroundLoader::GetInstance()->QueueLoadFile(gTreasureMapSearchEndStringPath_ov017_jpn_021d86d4, 0);
#else
        task->loadTaskId_28_ = BackgroundLoader::GetInstance()->QueueLoadFileInGP2(gTreasureMapSearchEndStringPath_ov017_021d7ec0, gTreasureMapSearchEndStringFileName_ov017_021d7ed5, 0);
#endif
        task->step_8_ = 1;
    } else if (task->step_8_ == 1) {
        if (!BackgroundLoader::GetInstance()->GetTaskStatus(task->loadTaskId_28_)) return;
        void* scriptData;
        unsigned int scriptSize;
        BackgroundLoader::GetInstance()->GetLoadedFileByID(task->loadTaskId_28_, &scriptData, &scriptSize);
        task->allocator_14_.Reset();
        LoadStringList_020728ac(&task->stringList_c_, &task->allocator_14_, scriptData, scriptSize, 0, 0, 0);
        BackgroundLoader::GetInstance()->RemoveTask(task->loadTaskId_28_);
        task->loadTaskId_28_ = -1;
        ClearMessageParams_02046380(messageWindow);
        SetMessageString_02046574(messageWindow, 0, gameState->GetUnknownGameObject()->baseStats_->unk);
        RequestSingleFontLoad_02094b30(GetFontLoader_02094a00(), 0x203, 0);
        task->step_8_ = 2;
    }
    if (task->step_8_ == 2) {
        if (!UpdateFontLoad_02094b4c(GetFontLoader_02094a00())) return;
        if (grotto->activeMapData.GetDiscoveryState() == DiscoveryState_Undiscovered) task->step_8_ = 3;
        else task->step_8_ = 4;
    } else if (task->step_8_ == 3) {
        char* text = (*reinterpret_cast<char**>(reinterpret_cast<char*>(messageWindow) + Enum_ov017_021bf014_92));
        strcpy(text, FindStringInList_02072a68(&task->stringList_c_, 1));
        StartMessage_0204500c(messageWindow, text, 0
#if !defined(jpn)
            , 0xe3
#endif
        );
        (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(messageWindow) + Enum_ov017_021bf014_6578)) = 0;
        (*reinterpret_cast<int*>(reinterpret_cast<char*>(messageWindow) + Enum_ov017_021bf014_712)) = 0;
        (*reinterpret_cast<int*>(reinterpret_cast<char*>(messageWindow) + Enum_ov017_021bf014_2456)) = 1;
        task->step_8_ = 5;
    } else if (task->step_8_ == 4) {
        char* text = (*reinterpret_cast<char**>(reinterpret_cast<char*>(messageWindow) + Enum_ov017_021bf014_92));
        strcpy(text, FindStringInList_02072a68(&task->stringList_c_, 2));
        StartMessage_0204500c(messageWindow, text, 0
#if !defined(jpn)
            , 0xe3
#endif
        );
        (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(messageWindow) + Enum_ov017_021bf014_6578)) = 0;
        (*reinterpret_cast<int*>(reinterpret_cast<char*>(messageWindow) + Enum_ov017_021bf014_2456)) = 1;
        (*reinterpret_cast<int*>(reinterpret_cast<char*>(messageWindow) + Enum_ov017_021bf014_712)) = 0;
        task->step_8_ = 5;
    } else if (task->step_8_ == 5) {
        DisablePlayerControl_020397cc((Struct_02018300_3*)currentLeader, 1);
        if ((*reinterpret_cast<int*>(reinterpret_cast<char*>(messageWindow) + Enum_ov017_021bf014_2456))) return;
        grotto->unknown_0[2] = 1;
        int choice = GetMessageChoice_020457e0(messageWindow);
        if (choice == 0) task->step_8_ = 6;
        else if (choice == 1) task->step_8_ = 9;
    } else if (task->step_8_ == 6) {
        StopFollowingTreasureMap_020116c8(gameState);
        RestartMapDisplay_020dc2d0(0);
        task->step_8_ = 7;
    } else if (task->step_8_ == 7) {
        task->step_8_ = 8;
    } else if (task->step_8_ == 8) {
        DisablePlayerControl_020397cc((Struct_02018300_3*)currentLeader, 1);
        if (!(*reinterpret_cast<int*>(reinterpret_cast<char*>(messageWindow) + Enum_ov017_021bf014_2464))) task->step_8_ = 9;
    } else if (task->step_8_ == 9) {
        ResetMessageWindow_02043204((char*)messageWindow);
        EnablePlayerControl_020397c0(currentLeader);
        FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
        ClearLoadedFontSet_02094b38(fontLoader, 0x203);
        CancelFontLoad_02094ab0(fontLoader);
        func_ov017_021bf398((char*)task);
    }
}
