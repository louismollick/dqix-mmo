#include <globaldefs.h>
#include "Resource/QuestScript.h"
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "Combat/ScriptElementList.h"

struct Struct_02013fb4;
struct Struct_02095e90;
struct Struct_02095ee0;
struct Struct_0208becc { unsigned char unknown_0_[0x100]; };
struct Struct_ov004_02167068 { unsigned char unknown_0_[0x34]; Struct_0208becc questDisplay_34_; };
struct Struct_ov004_02167068_2 {
    unsigned int unknown_0_;
    unsigned int unknown_4_;
    unsigned int unknown_8_;
    Struct_0208d550 questMessages_c_;
    SafeAllocator allocator_1c_;
    SafeAllocator unknown_30_;
    int loadTaskId_44_;
    short questCount_48_;
    short extraQuestCount_4a_;
    short unknown_4c_;
    short questMessageCount_4e_;
    unsigned char loadStep_50_0_ : 6;
    unsigned char unknown_50_6_ : 1;
    unsigned char unknown_50_7_ : 1;
};
extern void* gQuestList_ov004_0217101c[2];
#if defined(jpn)
enum { Enum_ov004_02167068_0 = 1 };
extern char gQuestMessagePath_ov004_jpn_02170e60[];
extern char gQuestCancelScriptPath_ov004_jpn_02170e7d[];
#else
enum { Enum_ov004_02167068_0 = 0 };
extern char gQuestMessagePath_ov004_021705a5[];
extern char gQuestMessageFileName_ov004_021705c0[];
extern char gQuestCancelScriptPath_ov004_021705d2[];
#endif
extern "C" int* GetQuestManager_02094d6c();
extern "C" int CountQuestMessages_020957f4(void*, Struct_02013fb4*, int);
extern "C" int QueueQuestSummaryLoad_02095e90(Struct_02095e90*, SafeAllocator*);
extern "C" int FinishQuestSummaryLoad_02095ee0(Struct_02095ee0*);
extern "C" void BuildQuestLists_ov004_02166198();
extern "C" void QueueMenuScriptEntry_ov011_021848a0(void*, int);
extern "C" int func_ov004_02166b40(void*);
extern "C" short GetSelectedQuestNumber_ov004_021666bc(void*, char*);
extern "C" void* FindMenuQuestDisplay_ov004_02165e70(void*, int);
extern "C" void func_0208becc(Struct_0208becc*, int, unsigned char);

// USA: UpdateQuestListLoad_ov004_02167068
extern "C" ARM int UpdateQuestListLoad_ov004_02167068(void* menu) {
    Struct_ov004_02167068_2* questList = (Struct_ov004_02167068_2*)gQuestList_ov004_0217101c[Enum_ov004_02167068_0];
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    int* questManager = GetQuestManager_02094d6c();
    int isLoading = 1;
    if (questList->loadStep_50_0_ == 0) {
#if defined(jpn)
        questList->loadTaskId_44_ = loader->QueueLoadFile(gQuestMessagePath_ov004_jpn_02170e60, 0);
#else
        questList->loadTaskId_44_ = loader->QueueLoadFileInGP2(gQuestMessagePath_ov004_021705a5, gQuestMessageFileName_ov004_021705c0, 0);
#endif
        questList->loadStep_50_0_ = 1;
    } else if (questList->loadStep_50_0_ == 1) {
        if (loader->GetTaskStatus(questList->loadTaskId_44_)) {
            void* fileData;
            unsigned int fileSize;
            loader->GetLoadedFileByID(questList->loadTaskId_44_, &fileData, &fileSize);
            if (fileData) {
                questList->questMessageCount_4e_ = CountQuestMessages_020957f4(questManager, (Struct_02013fb4*)fileData, fileSize);
                LoadQuestMessages_0208d860(&questList->questMessages_c_, &questList->allocator_1c_, fileData, fileSize, NULL, 0, 1);
            }
            loader->RemoveTask(questList->loadTaskId_44_);
            questList->loadTaskId_44_ = -1;
            questList->loadStep_50_0_ = 2;
        }
    } else if (questList->loadStep_50_0_ == 2) {
        QueueQuestSummaryLoad_02095e90((Struct_02095e90*)questManager, &questList->allocator_1c_);
        questList->loadStep_50_0_ = 3;
    } else if (questList->loadStep_50_0_ == 3) {
        if (FinishQuestSummaryLoad_02095ee0((Struct_02095ee0*)questManager) != 1) return isLoading;
#if defined(jpn)
        questList->loadTaskId_44_ = loader->QueueLoadFile(gQuestCancelScriptPath_ov004_jpn_02170e7d, 0);
#else
        questList->loadTaskId_44_ = loader->QueueLoadFile(gQuestCancelScriptPath_ov004_021705d2, 0);
#endif
        questList->loadStep_50_0_ = 4;
    } else if (questList->loadStep_50_0_ == 4) {
        if (loader->GetTaskStatus(questList->loadTaskId_44_)) {
            void* cancelScriptData;
            unsigned int cancelScriptSize;
            loader->GetLoadedFileByID(questList->loadTaskId_44_, &cancelScriptData, &cancelScriptSize);
            if (cancelScriptData) RunQuestCancelScript_0209576c((Struct_020956b8*)questManager, &questList->allocator_1c_, cancelScriptData, cancelScriptSize, 0);
            loader->RemoveTask(questList->loadTaskId_44_);
            questList->loadTaskId_44_ = -1;
            questList->loadStep_50_0_ = 5;
        }
    } else if (questList->loadStep_50_0_ == 5) {
        BuildQuestLists_ov004_02166198();
        questList->loadStep_50_0_ = 6;
    } else {
        questList->loadStep_50_0_ = 0;
        isLoading = 0;
        char isExtraQuest = 0;
        if (questList->questCount_48_ == 0 && questList->extraQuestCount_4a_ == 0) {
            QueueMenuScriptEntry_ov011_021848a0(menu, 0x65);
        } else if (questList->extraQuestCount_4a_ == 0) {
            func_ov004_02166b40(menu);
            GetSelectedQuestNumber_ov004_021666bc(menu, &isExtraQuest);
        } else {
            QueueMenuScriptEntry_ov011_021848a0(menu, 0x12c);
        }
        unsigned char isShownQuestExtra = isExtraQuest;
        Struct_ov004_02167068* questDisplayObject = (Struct_ov004_02167068*)FindMenuQuestDisplay_ov004_02165e70(menu, 7);
        if (questDisplayObject) func_0208becc(&questDisplayObject->questDisplay_34_, 0x270f, isShownQuestExtra);
    }
    return isLoading;
}
