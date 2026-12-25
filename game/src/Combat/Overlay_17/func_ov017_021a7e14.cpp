#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include "Resource/MessageSystem.h"
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "Resource/GameResources.h"
#include "Filesystem/FileIO.h"
#include "Resource/GameStrings.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_020de848 func_020e01c4
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_02018300_3 {
    char unknown_0_[0xb2];
    short moveSpeed_b2_;
};

struct LocalWireless_0202b2f0;
struct ItemTable_0201099c_10;
struct Struct_0201099c_3;
struct StringTable_0201099c_14;

struct MessageWindow_020465c0 {
#if defined(jpn)
    char unknown_0_[0x28];
    char* pTextBuffer_5c_;
    char unknown_2c_[0x868 - 0x2c];
#else
    void* unknown1_0_;
    char unknown_4_[0x14];
    void* pItemNoun_18_;
    char unknown_1c_[0xc];
    void* pVocationNoun_28_;
    char unknown1_2c_[0x30];
    char* pTextBuffer_5c_;
    char unknown_60_[0x998 - 0x60];
#endif
    int isOpen_998_;
    char unknown_99c_[4];
    int messageState_9a0_;
#if defined(jpn)
    char unknown_874_[0x17de - 0x874];
#else
    char unknown_9a4_[0x19ae - 0x9a4];
#endif
    unsigned char nextPageMarkerCounter_19ae_;
};

struct Struct_ov017_021a7e14_6 {
    char unknown_0_[0x950];
    int vocation_950_;
};

struct Struct_ov017_021a7e14 {
    char unknown_0_[0x150];
    Struct_ov017_021a7e14_6* pPartyMemberData_150_;
};

struct Struct_ov017_021a7e14_2 {
    char* pSingularText_0_;
    char* pPluralText_4_;
    int unknown_8_;
};

struct Struct_ov017_021a7e14_3 {
    char unknown_0_[8];
    unsigned int category_8_0_ : 4;
};

struct Struct_ov017_021a7e14_4 {
    SafeAllocator unknown_0_;
    char itemTable_14_[0x18];
    ItemTable_0201099c_10* pItemTable_2c_;
    int unknown_30_;
    int unknown_34_;
};

struct Struct_ov017_021a7e14_5 {
    unsigned char unknown_0_;
    unsigned char isFinished_1_;
    unsigned char unknown_2_[6];
    SafeAllocator allocator_8_;
    Struct_0201099c_3* pStringList_1c_;
    char* pTextBuffer_20_;
    int state_24_;
    int loadTaskId_28_;
    ItemTable_0201099c_10* pItemTable_2c_;
    short itemId_30_;
    short unknown_32_;
    int partyMemberIndex_34_;
    short waitTime_38_;
    unsigned short unknown_3a_;
#if !defined(jpn)
    Struct_ov017_021a7e14_2* pItemNoun_3c_;
    void* pMemberNoun_40_;
    void* pVocationNoun_44_;
    char* pItemSingularText_48_;
    char* pItemPluralText_4c_;
#endif
};

extern "C" MessageWindow_020465c0* GetMessageWindow_020421a0();
extern "C" LocalWireless_0202b2f0* func_0202ae18();
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3* object, int standStill);
extern "C" void ReleaseFileTablesForSpace_020a0cc4(unsigned int neededSize);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern "C" void LoadFileTables_020a0c0c();
extern "C" void DestroyItemTransferReceiveTask_ov017_021a7dd8(Struct_ov017_021a7e14_5* task);
extern "C" void func_020de848(void* arg0);
extern "C" void LoadItemTableById_020de980(void* itemTable, void* allocator, void* fileData, int fileSize, int itemId);
extern "C" void InitNoun_020e46c4(void* noun);
extern "C" void* memset(void* arg0, int arg1, unsigned int arg2);
extern "C" void func_020dcf7c(int arg0, void* arg1);
extern "C" Struct_ov017_021a7e14_3* FindItemData_020dedd0(ItemTable_0201099c_10* itemTable, int itemId);
extern "C" void SendItemTransferMessage_ov017_021d0198(int messageKind, int giverMemberIndex, int receiverMemberIndex, int itemId);
extern "C" void InitPartyMemberNoun_020e4bf4(void* noun, int partyMemberIndex);
extern "C" void SetNoun_020e4b34(void* noun, char* singularText, int pluralText, int singularIndefiniteArticle, int pluralIndefiniteArticle, int singularDefiniteArticle, int pluralDefiniteArticle, int gender, int isPluralOnly, int isProperName, int hasInitialVowelSound, int isInitialVowelFromText);
extern "C" void ClearMessageParams_02046380(MessageWindow_020465c0* window);
extern "C" void SetMessageNumber_020465c0(MessageWindow_020465c0* window, int index, int number);
extern "C" void SetMessageNumberWidth_020465f0(unsigned char* window, int index, unsigned char width);
extern "C" void AppendText_02042058(char* buffer, const char* text);
extern "C" int CountItemInBags_02086bf4(char* party, int itemId);
extern "C" int GetMessageChoice_020457e0(MessageWindow_020465c0* window);
extern "C" int IsLocalWirelessPlayerDisconnected_0202c578(LocalWireless_0202b2f0* wireless, int protagonistObjectIndex);
extern "C" int CountDownWaitTime_ov017_021a85e8(unsigned char* task, int tickCount);
extern "C" void* InitItemTable_020de824(void* itemTable);
extern "C" void ResetItemContext_0207cbe8(char* itemContext);
extern "C" void AddItemToBagThenHeldItems_0207cf30(void* itemContext, int itemId, int count, int isOverflowToHeldItems);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void EnablePlayerControl_020397c0(void* object);

extern AllocatorUnion gMainHeap_02114e20;
#if defined(jpn)
extern const char data_ov017_021d7bf0[];
extern "C" void func_020de968(int, char*);
extern "C" void* func_020e08f0(int, unsigned int*);
extern "C" void __clear(void*, int);
struct Struct_02046574_2;
extern "C" void SetMessageString_02046574(Struct_02046574_2*, int, char*);
#else
extern const char data_ov017_021d77c4[];
extern const char data_ov017_021d77de[];
extern const char* data_020f2a18;
extern const char* data_020f2a0c;
#endif

// USA: UpdateItemTransferReceiveTask_ov017_021a7e14
// JPN: func_ov017_021a8790
extern "C" ARM void UpdateItemTransferReceiveTask_ov017_021a7e14(Struct_ov017_021a7e14_5* task) {
    GameState* gameState = GameState::GetInstance();
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    MessageWindow_020465c0* messageWindow = GetMessageWindow_020421a0();
    FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
    GetGameResources();
    LocalWireless_0202b2f0* wireless = func_0202ae18();
    Struct_02018300_3* currentLeader = (Struct_02018300_3*)gameState->GetUnknownGameObject();
    int protagonistObjectIndex = GetProtagonistObjectIndex_020100a8(gameState);
    DisablePlayerControl_020397cc(currentLeader, 1);
    int isDone = 0;
    currentLeader->moveSpeed_b2_ = 0;

    if (task->state_24_ == 0) {
        ReleaseFileTablesForSpace_020a0cc4(0x2000);
        void* bufferStart = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x2000);
        if (bufferStart == NULL) {
            LoadFileTables_020a0c0c();
            task->isFinished_1_ = 1;
            return;
        }
        task->allocator_8_.CreateTypeA(bufferStart, 0x2000);
        task->allocator_8_.Reset();
        task->pStringList_1c_ = (Struct_0201099c_3*)task->allocator_8_.Allocate(0x18);
        if (task->pStringList_1c_ == NULL) {
            DestroyItemTransferReceiveTask_ov017_021a7dd8(task);
            LoadFileTables_020a0c0c();
            task->isFinished_1_ = 1;
            return;
        }
#if defined(jpn)
        task->loadTaskId_28_ = backgroundLoader->QueueLoadFile(data_ov017_021d7bf0, NULL);
#else
        task->loadTaskId_28_ = backgroundLoader->QueueLoadFileInGP2(data_ov017_021d77c4, data_ov017_021d77de, NULL);
#endif
        task->state_24_ = 1;
    } else if (task->state_24_ == 1) {
        if (backgroundLoader->GetTaskStatus(task->loadTaskId_28_) != 0) {
            void* fileData;
            unsigned int fileSize;
            backgroundLoader->GetLoadedFileByID(task->loadTaskId_28_, &fileData, &fileSize);
            task->pStringList_1c_ = (Struct_0201099c_3*)task->allocator_8_.Allocate(0x18);
            ((StringList*)((StringTable_0201099c_14*)task->pStringList_1c_))->Reset();
            ((StringList*)(task->pStringList_1c_))->LoadFromMemory((SafeAllocator*)(&task->allocator_8_), (const void*)(fileData), fileSize);
            backgroundLoader->RemoveTask(task->loadTaskId_28_);
            task->loadTaskId_28_ = -1;
            task->pTextBuffer_20_ = messageWindow->pTextBuffer_5c_;
#if defined(jpn)
            ClearLoadedFontSets_02094b40(fontLoader);
            RequestSingleFontLoad_02094b30(fontLoader, 0x208, 0);
#endif
            task->state_24_ = 2;
        }
    } else if (task->state_24_ == 2) {
#if defined(jpn)
        if (!UpdateFontLoad_02094b4c(fontLoader)) return;
        char itemName[0x40];
#endif
        BackgroundLoader::AddLockGlobal();
        unsigned int fileSize;
#if defined(jpn)
        void* fileData = func_020e08f0(8, &fileSize);
#else
        void* fileData = ExtractFileFromGP2((const char*)(data_020f2a18), (const char*)(data_020f2a0c), (unsigned int*)(&fileSize));
#endif
        task->pItemTable_2c_ = (ItemTable_0201099c_10*)task->allocator_8_.Allocate(0x18);
        func_020de848(task->pItemTable_2c_);
        if (fileData != NULL) {
            LoadItemTableById_020de980(task->pItemTable_2c_, &task->allocator_8_, fileData, fileSize, task->itemId_30_);
        }
#if defined(jpn)
        __clear(itemName, sizeof(itemName));
        func_020de968(task->itemId_30_, itemName);
#else
        task->pItemNoun_3c_ = (Struct_ov017_021a7e14_2*)task->allocator_8_.Allocate(0xc);
        task->pItemSingularText_48_ = (char*)task->allocator_8_.Allocate(0x40);
        task->pItemPluralText_4c_ = (char*)task->allocator_8_.Allocate(0x40);
        if (task->pItemNoun_3c_ != NULL && task->pItemSingularText_48_ != NULL && task->pItemPluralText_4c_ != NULL) {
            InitNoun_020e46c4(task->pItemNoun_3c_);
            memset(task->pItemSingularText_48_, 0, 0x40);
            memset(task->pItemPluralText_4c_, 0, 0x40);
            task->pItemNoun_3c_->pSingularText_0_ = task->pItemSingularText_48_;
            task->pItemNoun_3c_->pPluralText_4_ = task->pItemPluralText_4c_;
            func_020dcf7c(task->itemId_30_, task->pItemNoun_3c_);
        }
#endif
        BackgroundLoader::RemoveLockGlobal();
#if !defined(jpn)
        task->pMemberNoun_40_ = task->allocator_8_.Allocate(0xc);
        task->pVocationNoun_44_ = task->allocator_8_.Allocate(0xc);
#endif
        Struct_ov017_021a7e14* partyMemberBase = (Struct_ov017_021a7e14*)GetPartyMemberBaseByIndex_0200ff1c(gameState, task->partyMemberIndex_34_);
        if (FindItemData_020dedd0(task->pItemTable_2c_, task->itemId_30_) == NULL || partyMemberBase == NULL
#if !defined(jpn)
            || task->pItemNoun_3c_ == NULL || task->pItemSingularText_48_ == NULL || task->pItemPluralText_4c_ == NULL ||
            task->pMemberNoun_40_ == NULL || task->pVocationNoun_44_ == NULL
#endif
        ) {
            SendItemTransferMessage_ov017_021d0198(5, task->partyMemberIndex_34_, protagonistObjectIndex, task->itemId_30_);
            task->state_24_ = 7;
            return;
        }
#if defined(jpn)
        ClearMessageParams_02046380(messageWindow);
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 0, ((GameObject*)partyMemberBase)->baseStats_->unk);
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 1, itemName);
#else
        InitNoun_020e46c4(task->pMemberNoun_40_);
        InitPartyMemberNoun_020e4bf4(task->pMemberNoun_40_, task->partyMemberIndex_34_);
        InitNoun_020e46c4(task->pVocationNoun_44_);
        char* singularText = ((char*)GetGameString((eGameString)((short)partyMemberBase->pPartyMemberData_150_->vocation_950_)));
        SetNoun_020e4b34(task->pVocationNoun_44_, singularText, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        ClearMessageParams_02046380(messageWindow);
        SetMessageNumber_020465c0(messageWindow, 0, 1);
        SetMessageNumberWidth_020465f0((unsigned char*)messageWindow, 0, 1);
        messageWindow->unknown1_0_ = task->pMemberNoun_40_;
        messageWindow->pItemNoun_18_ = task->pItemNoun_3c_;
        messageWindow->pVocationNoun_28_ = task->pVocationNoun_44_;
#endif
        char* textBuffer = messageWindow->pTextBuffer_5c_;
#if defined(jpn)
        memset(textBuffer, 0, 0x800);
#else
        memset(textBuffer, 0, 0x960);
#endif
        AppendText_02042058(textBuffer, (char*)((char*)((StringList*)(task->pStringList_1c_))->GetString(0x64)));
        AppendText_02042058(textBuffer, (char*)((char*)((StringList*)(task->pStringList_1c_))->GetString(0x78)));
        if (CountItemInBags_02086bf4((char*)GetParty_02010828(gameState), task->itemId_30_) == 0x63) {
            AppendText_02042058(textBuffer, (char*)((char*)((StringList*)(task->pStringList_1c_))->GetString(0x70)));
            task->unknown_3a_ |= 1;
        } else {
            AppendText_02042058(textBuffer, (char*)((char*)((StringList*)(task->pStringList_1c_))->GetString(0x6e)));
        }
        messageWindow->isOpen_998_ = 1;
#if defined(jpn)
        StartMessage_0204500c((MessageWindow_02021b84*)messageWindow, textBuffer, 0);
#else
        StartMessage_0204500c((MessageWindow_02021b84*)messageWindow, textBuffer, 0, 0xe3);
#endif
        task->state_24_ = 3;
    } else if (task->state_24_ == 3) {
        if (messageWindow->messageState_9a0_ == 3 || messageWindow->messageState_9a0_ == 0) {
            messageWindow->nextPageMarkerCounter_19ae_ = 0;
            int choice = GetMessageChoice_020457e0(messageWindow);
            if (choice == 0) {
                if (task->unknown_3a_ & 1) {
                    SendItemTransferMessage_ov017_021d0198(8, task->partyMemberIndex_34_, protagonistObjectIndex, task->itemId_30_);
                    task->unknown_3a_ &= ~1;
                    task->state_24_ = 7;
                } else {
                    SendItemTransferMessage_ov017_021d0198(6, task->partyMemberIndex_34_, protagonistObjectIndex, task->itemId_30_);
                    task->state_24_ = 4;
                    task->waitTime_38_ = 0xe10;
                }
            } else if (choice == 1) {
                SendItemTransferMessage_ov017_021d0198(7, task->partyMemberIndex_34_, protagonistObjectIndex, task->itemId_30_);
                task->state_24_ = 7;
            }
        }
    } else if (task->state_24_ == 4) {
        messageWindow->nextPageMarkerCounter_19ae_ = 0;
        if (IsLocalWirelessPlayerDisconnected_0202c578(wireless, 0) || IsLocalWirelessPlayerDisconnected_0202c578(wireless, task->partyMemberIndex_34_)) {
            isDone = 1;
        }
        int tickCount = gameState->GetTickCount();
        if (tickCount == 0) {
            tickCount = 1;
        }
        if (CountDownWaitTime_ov017_021a85e8((unsigned char*)task, tickCount) == 0) {
            isDone = 1;
        }
        if (isDone) {
#if defined(jpn)
            StartMessage_0204500c((MessageWindow_02021b84*)messageWindow, (char*)((char*)((StringList*)(task->pStringList_1c_))->GetString(0x71)), 0);
#else
            StartMessage_0204500c((MessageWindow_02021b84*)messageWindow, (char*)((char*)((StringList*)(task->pStringList_1c_))->GetString(0x71)), 0, 0xe3);
#endif
            task->state_24_ = 7;
        }
    } else if (task->state_24_ == 5) {
        messageWindow->nextPageMarkerCounter_19ae_ = 0;
        int tickCount = gameState->GetTickCount();
        if (tickCount == 0) {
            tickCount = 1;
        }
        if (CountDownWaitTime_ov017_021a85e8((unsigned char*)task, tickCount) == 0 && messageWindow->messageState_9a0_ == 3) {
            if (IsLocalWirelessPlayerDisconnected_0202c578(wireless, 0) || IsLocalWirelessPlayerDisconnected_0202c578(wireless, task->partyMemberIndex_34_)) {
#if defined(jpn)
                StartMessage_0204500c((MessageWindow_02021b84*)messageWindow, (char*)((char*)((StringList*)(task->pStringList_1c_))->GetString(0x71)), 0);
#else
                StartMessage_0204500c((MessageWindow_02021b84*)messageWindow, (char*)((char*)((StringList*)(task->pStringList_1c_))->GetString(0x71)), 0, 0xe3);
#endif
                task->state_24_ = 7;
            } else {
                Struct_ov017_021a7e14_3* item = FindItemData_020dedd0(task->pItemTable_2c_, task->itemId_30_);
                Struct_ov017_021a7e14_4 itemContext;
                InitItemTable_020de824(itemContext.itemTable_14_);
                ResetItemContext_0207cbe8((char*)&itemContext);
                ResetItemContext_0207cbe8((char*)&itemContext);
                itemContext.pItemTable_2c_ = task->pItemTable_2c_;
                if ((unsigned char)item->category_8_0_ == 8) {
                    AddItemToBagThenHeldItems_0207cf30(&itemContext, task->itemId_30_, 1, 0);
                }
#if !defined(jpn)
                ClearMessageParams_02046380(messageWindow);
                SetMessageNumber_020465c0(messageWindow, 0, 1);
                SetMessageNumberWidth_020465f0((unsigned char*)messageWindow, 0, 1);
                messageWindow->unknown1_0_ = task->pMemberNoun_40_;
                messageWindow->pItemNoun_18_ = task->pItemNoun_3c_;
                messageWindow->pVocationNoun_28_ = task->pVocationNoun_44_;
#endif
#if defined(jpn)
                StartMessage_0204500c((MessageWindow_02021b84*)messageWindow, (char*)((char*)((StringList*)(task->pStringList_1c_))->GetString(0x6f)), 0);
#else
                StartMessage_0204500c((MessageWindow_02021b84*)messageWindow, (char*)((char*)((StringList*)(task->pStringList_1c_))->GetString(0x6f)), 0, 0xe3);
#endif
                task->state_24_ = 7;
            }
        }
    } else if (task->state_24_ == 6) {
        ResetMessageWindow_02043204((char*)messageWindow);
        messageWindow->isOpen_998_ = 1;
#if defined(jpn)
        StartMessage_0204500c((MessageWindow_02021b84*)messageWindow, (char*)((char*)((StringList*)(task->pStringList_1c_))->GetString(0x65)), isDone);
#else
        StartMessage_0204500c((MessageWindow_02021b84*)messageWindow, (char*)((char*)((StringList*)(task->pStringList_1c_))->GetString(0x65)), isDone, 0xe3);
#endif
        task->state_24_ = 7;
    } else if (task->state_24_ == 7) {
        if (messageWindow->isOpen_998_ == 0) {
            isDone = 1;
        }
        if (isDone) {
            ResetMessageWindow_02043204((char*)messageWindow);
            EnablePlayerControl_020397c0(currentLeader);
            DestroyItemTransferReceiveTask_ov017_021a7dd8(task);
            LoadFileTables_020a0c0c();
            task->isFinished_1_ = 1;
        }
    }
}
