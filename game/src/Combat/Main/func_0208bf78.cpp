#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Resource/GameResources.h"
#include "Combat/ScriptElementList.h"
#include "Resource/CharacterCreationUI.h"
#include "std_library_functions.h"
#include "Graphics/BGLayer.h"
#include "Resource/PAC.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define data_020f114d data_020f1251
#define data_020f116b data_020f126f
#define data_020f117f data_020f1283
#define data_020f1192 data_020f1296
#endif

struct Struct_0208b9a0;
struct Struct_02013fb4;
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;
struct QuestMessageList_0208bf78_5;
struct FlagManager_0205faf4_3;
struct Struct_0205faf4_4;
struct QuestManager_0205faf4_7;
struct QueueNode_02015438;
struct BGLayer_02020cb8;
struct BGLayer_02020cb8_5;
struct BGLayer_02020cb8_6;

struct Struct_0208bf78_6 {
    unsigned int year_0_0_ : 7;
    unsigned int month_0_7_ : 4;
    unsigned int day_1_3_ : 5;
    unsigned int hour_2_0_ : 5;
    unsigned int minute_2_5_ : 6;
};

struct QuestManager_02065990_3 {
    unsigned char unknown_0_[0x178];
    Struct_0208bf78_6 timestamps_178_[204];
    unsigned char acceptedQuestBits_4a8_[0x20];
};

struct Struct_0208bf78_7 {
    unsigned int unknown_0_0_ : 16;
    unsigned int hasProgressNumbers_2_0_ : 1;
    unsigned int unknown_2_1_ : 15;
    unsigned short messageNumbers_4_[2];
    unsigned short unknown_8_;
    unsigned short progressNumbers_a_[3];
};

struct MessageWindow_020465c0 {
#if defined(jpn)
    unsigned char unknown_0_[0x2c];
#else
    unsigned char unknown_0_[0x60];
#endif
    char* unknown_60_;
};

struct Struct_0208bf78 {
    unsigned char unknown_0_[0x1c];
    short width_1c_;
    short height_1e_;
    unsigned char unknown_20_[8];
    short characterAdvance_28_;
    short lineHeight_2a_;
    unsigned char unknown_2c_[0x28];
};

struct Struct_0208bf78_2 {
    unsigned char unknown_0_[8];
    char* pCharacterData_8_;
    unsigned char unknown_c_[0x80];
    Struct_0208bf78 unknown_8c_;
};

struct Struct_0208bf78_3 {
    unsigned char unknown_0_[0x1c];
    unsigned char isSubScreen_1c_0_ : 4;
    unsigned char bgIndex_1c_4_ : 4;
    unsigned char unknown_1d_[3];
};

struct Struct_02000c9c_25 {
    unsigned char unknown_0_[0x28];
    SafeAllocator unknown_28_;
    SafeAllocator* inline_0208bf78() { return &unknown_28_; }
};

struct Struct_0208bf78_4 {
    Struct_02000c9c_25* pAllocators_0_;
    Struct_0201099c_3 stringList_4_;
    unsigned char unknown_c_[0x10];
    Struct_0208d550 questMessages_1c_;
    unsigned char unknown_2c_[0x90];
    int loadTaskId_bc_;
    unsigned char unknown_c0_[0x12];
    short questNumber_d2_;
    unsigned char unknown_d4_;
    unsigned char unknown_d5_;
    unsigned char loadStep_d6_;
    unsigned char unknown_d7_[3];
    unsigned short displayFlags_da_;
    unsigned char isExtraQuestCheckNeeded_dc_;
    unsigned char isExtraQuest_dd_;
    unsigned char unknown_de_;
    unsigned char isQuestList_df_;
};

extern "C" void ResetQuestMessages_0208d854(Struct_0208b9a0*);
extern "C" QuestManager_02065990_3* GetQuestManager_02094d6c();
extern "C" unsigned char GetQuestIdByNumber_020965ac(QuestManager_02065990_3*, unsigned char);
extern "C" int func_02095870(void*, Struct_02013fb4*, int, int, unsigned char*);
extern "C" int GetQuestMessageTitle_0208d9e8(QuestMessageList_0208bf78_5*, int);
extern "C" int IsQuestCompleted_02096088(void*, int);
extern "C" int IsQuestBitSet_02096100(int, unsigned char*, int);
extern "C" int GetQuestState_0206e120(FlagManager_0205faf4_3*, int);
extern "C" unsigned char GetAcceptedQuestStage_0209618c(QuestManager_0205faf4_7*, int);
extern "C" int GetQuestMessageProgressText_0208da18(QuestMessageList_0208bf78_5*, int, int);
extern "C" int GetQuestMessageCompletedText_0208dac4(QuestMessageList_0208bf78_5*, int);
extern "C" int GetQuestMessageDescription_0208da00(QuestMessageList_0208bf78_5*, int);
extern "C" int GetResources_0200fb8c(int*);
extern "C" int GetQueueHeadType_02046b24(QueueNode_02015438**);
extern "C" int GetQuestMessageHint_0208dadc(QuestMessageList_0208bf78_5*, int);
extern "C" int IsQuestMarkedCancelled_0206e260(Struct_0205faf4_4*, int);
extern "C" MessageWindow_020465c0* GetMessageWindow_020421a0();
extern "C" Struct_0208bf78_7* FindAcceptedQuest_02096134(QuestManager_0205faf4_7*, int);
extern "C" void SetMessageNumber_020465c0(MessageWindow_020465c0*, int, int);
extern "C" void SetBG0SubControl_0208c9cc(int, int, int, int, int);
extern "C" void InitTextWindow_0204c684(Struct_0208bf78_2*);
extern "C" FlagManager_0205faf4_3* func_0205ec34();
extern "C" void ClearMessageParams_02046380(MessageWindow_020465c0*);
extern "C" void func_0208d42c(void*, Struct_0208bf78_2*, short, short, int, unsigned char, unsigned char, unsigned char, unsigned char);
#if defined(jpn)
extern "C" void func_02050678(void*, short, short, const char*, int, unsigned char, short*, short*);
extern "C" void func_020474a8(MessageWindow_020465c0*, int, const char*, char*);
extern "C" int func_020d2ff0(const char*);
extern char data_020f1234[], data_020f129b[];
#else
extern "C" void func_0204f41c(Struct_0208bf78_2*, short, short, const char*, int, unsigned char, short*, short*, int);
extern "C" void func_02046608(MessageWindow_020465c0*, int, const char*, char*, int, int, unsigned char);
extern "C" int func_020420e8(char*, int);
extern char data_020f1120[], data_020f113b[], data_020f1197[];
#endif

extern char data_020f114d[], data_020f116b[], data_020f117f[], data_020f1192[];

static inline unsigned char inline_0208bf78_2(QuestManager_02065990_3* arg0, int arg1) {
    return GetQuestIdByNumber_020965ac(arg0, arg1);
}

static inline Struct_0208bf78_6 inline_0208bf78_3(QuestManager_02065990_3* arg0, unsigned char arg1) {
    return arg0->timestamps_178_[arg1];
}

static inline bool inline_0208bf78_4(unsigned char arg0, int arg1) {
    return GetQuestState_0206e120(func_0205ec34(), arg0) == arg1;
}

static inline bool inline_0208bf78_5(FlagManager_0205faf4_3* arg0, unsigned char arg1, int arg2) {
    return GetQuestState_0206e120(arg0, arg1) == arg2;
}

#if defined(jpn)
static inline void inline_0208bf78_6(void* arg0, short arg1, short arg2, int arg3, unsigned char arg4) {
    if (arg0) {
        char var0[8] = {0};
        short var1;
        short var2;
        sprintf(var0, data_020f129b, arg3);
        func_020d2ff0(var0);
        func_02050678(arg0, arg1, arg2, var0, 8, arg4, &var1, &var2);
    }
}
#endif

// USA: LoadQuestDisplay_0208bf78
extern "C" ARM void LoadQuestDisplay_0208bf78(Struct_0208bf78_4* display) {
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    if (display->loadStep_d6_ == 0) {
        ResetQuestMessages_0208d854((Struct_0208b9a0*)&display->questMessages_1c_);
#if defined(jpn)
        display->loadTaskId_bc_ = backgroundLoader->QueueLoadFile(data_020f1234, 0);
#else
        display->loadTaskId_bc_ = backgroundLoader->QueueLoadFileInGP2(data_020f1120, data_020f113b, 0);
#endif
        display->loadStep_d6_++;
    } else if (display->loadStep_d6_ == 1) {
        if (!backgroundLoader->GetTaskStatus(display->loadTaskId_bc_)) return;
        SafeAllocator* allocator = display->pAllocators_0_->inline_0208bf78();
        allocator->Reset();
        void* fileData = 0;
        unsigned int fileSize = 0;
        backgroundLoader->GetLoadedFileByID(display->loadTaskId_bc_, &fileData, &fileSize);
        if (allocator && fileData && fileSize) {
            LoadQuestMessages_0208d860(&display->questMessages_1c_, allocator, fileData, fileSize, &display->questNumber_d2_, 1, 0xfff);
        }
        backgroundLoader->RemoveTask(display->loadTaskId_bc_);
        display->loadTaskId_bc_ = -1;
        display->loadStep_d6_++;
        if (!display->isExtraQuestCheckNeeded_dc_) display->loadStep_d6_ = 4;
    } else if (display->loadStep_d6_ == 2) {
        display->loadTaskId_bc_ = backgroundLoader->QueueLoadFile(data_020f114d, 0);
        display->loadStep_d6_++;
    } else if (display->loadStep_d6_ == 3) {
        if (!backgroundLoader->GetTaskStatus(display->loadTaskId_bc_)) return;
        void* questOrderData;
        unsigned int questOrderSize;
        backgroundLoader->GetLoadedFileByID(display->loadTaskId_bc_, &questOrderData, &questOrderSize);
        if (questOrderData) {
            QuestManager_02065990_3* questManager = GetQuestManager_02094d6c();
            unsigned char isExtraQuest = 0;
            func_02095870(questManager, (Struct_02013fb4*)questOrderData, questOrderSize, inline_0208bf78_2(questManager, display->questNumber_d2_), &isExtraQuest);
            display->isExtraQuest_dd_ = isExtraQuest;
        }
        backgroundLoader->RemoveTask(display->loadTaskId_bc_);
        display->loadTaskId_bc_ = -1;
        display->loadStep_d6_++;
    } else if (display->loadStep_d6_ == 4) {
        if (display->questNumber_d2_ == 9999) {
            display->loadTaskId_bc_ = backgroundLoader->QueueLoadFile(data_020f116b, 0);
        } else {
            display->loadTaskId_bc_ = backgroundLoader->QueueLoadFile(data_020f117f, 0);
        }
        display->loadStep_d6_++;
    } else if (display->loadStep_d6_ == 5) {
        if (!backgroundLoader->GetTaskStatus(display->loadTaskId_bc_)) return;
        void* files[4] = {0};
        void* fileName;
        void* pac;
        unsigned int pacSize;
        backgroundLoader->GetLoadedFileByID(display->loadTaskId_bc_, &pac, &pacSize);
        int numFiles = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)pac));
        int fileSizes[4];
        for (int i = 0; i < numFiles; i++) {
            files[i] = GetFileInPACByIndex((void*)((PacEntry_02020aec*)pac), i, (const char**)(&fileName), (unsigned int*)(&fileSizes[i]));
        }
        Struct_0208bf78_2 textWindow;
        short textWidth;
        short textHeight;
        char* characterFile = (char*)files[0];
        InitTextWindow_0204c684(&textWindow);
        textWindow.pCharacterData_8_ = characterFile + 0x10;
        textWindow.unknown_8c_.width_1c_ = 0x20;
        textWindow.unknown_8c_.height_1e_ = 0x18;
        textWindow.unknown_8c_.characterAdvance_28_ = 0xc;
#if defined(jpn)
        textWindow.unknown_8c_.lineHeight_2a_ = 0x15;
#else
        textWindow.unknown_8c_.lineHeight_2a_ = 0x10;
#endif
        display->displayFlags_da_ &= ~8;
        if (display->questNumber_d2_ != 9999) {
            func_0205ec34();
            QuestManager_02065990_3* questManager = GetQuestManager_02094d6c();
            short questNumber = display->questNumber_d2_;
            char numberText[8] = {0};
            sprintf(numberText, data_020f1192, questNumber);
#if defined(jpn)
            func_02050678(&textWindow, 0x18, 0x16, numberText, 0xc, 0xf, &textWidth, &textHeight);
#else
            func_0204f41c(&textWindow, 0x18, 0x14, numberText, 0xc, 0xf, &textWidth, &textHeight, 0);
#endif
            int text = GetQuestMessageTitle_0208d9e8((QuestMessageList_0208bf78_5*)&display->questMessages_1c_, questNumber);
            bool isTitleHidden = 0;
            if (display->isExtraQuest_dd_ && !IsQuestCompleted_02096088(questManager, inline_0208bf78_2(questManager, questNumber))) {
                if (!IsQuestBitSet_02096100((int)questManager, questManager->acceptedQuestBits_4a8_, inline_0208bf78_2(questManager, questNumber))) isTitleHidden = 1;
            }
            if (isTitleHidden) text = ((int)((StringList*)(&display->stringList_4_))->GetString(3));
#if defined(jpn)
            func_02050678(&textWindow, 0x48, 0x16, (const char*)text, 0xc, 0xf, &textWidth, &textHeight);
            int idx = 0;
#else
            int idx = 0;
            func_0204f41c(&textWindow, 0x30, 0x14, (const char*)text, 0xc, 0xf, &textWidth, &textHeight, idx);
#endif
            if (inline_0208bf78_4(inline_0208bf78_2(questManager, questNumber), 2)) {
                text = GetQuestMessageProgressText_0208da18((QuestMessageList_0208bf78_5*)&display->questMessages_1c_, questNumber,
                                                      GetAcceptedQuestStage_0209618c((QuestManager_0205faf4_7*)questManager, inline_0208bf78_2(questManager, questNumber)));
                idx = 1;
                if (IsQuestCompleted_02096088(questManager, inline_0208bf78_2(questManager, questNumber))) display->displayFlags_da_ |= 8;
            } else if (inline_0208bf78_4(inline_0208bf78_2(questManager, questNumber), 3)) {
                display->displayFlags_da_ |= 8;
                text = GetQuestMessageCompletedText_0208dac4((QuestMessageList_0208bf78_5*)&display->questMessages_1c_, questNumber);
                idx = 2;
            } else if (display->isQuestList_df_ && IsQuestCompleted_02096088(questManager, inline_0208bf78_2(questManager, questNumber))) {
                display->displayFlags_da_ |= 8;
                text = GetQuestMessageCompletedText_0208dac4((QuestMessageList_0208bf78_5*)&display->questMessages_1c_, questNumber);
                idx = 2;
            } else {
                unsigned char questId = inline_0208bf78_2(questManager, questNumber);
                FlagManager_0205faf4_3* flagManager = func_0205ec34();
                bool isNotYetAccepted = inline_0208bf78_5(flagManager, questId, 0) || inline_0208bf78_5(flagManager, questId, 1);
                if (isNotYetAccepted) {
                    text = GetQuestMessageDescription_0208da00((QuestMessageList_0208bf78_5*)&display->questMessages_1c_, questNumber);
                    if (display->displayFlags_da_ & 0x40) idx = 1;
                    if (display->isExtraQuest_dd_) {
                        if (inline_0208bf78_4(inline_0208bf78_2(questManager, questNumber), 0)) {
                            text = ((int)((StringList*)(&display->stringList_4_))->GetString(4));
                        } else if (inline_0208bf78_4(inline_0208bf78_2(questManager, questNumber), 1)) {
                            GameResources* gameResources = (GameResources*)GetResources_0200fb8c((int*)GameState::GetInstance());
                            if (GetQueueHeadType_02046b24((QueueNode_02015438**)gameResources->unknown_ptr_array_36fc[0]) == 0x2d) {
                                text = GetQuestMessageHint_0208dadc((QuestMessageList_0208bf78_5*)&display->questMessages_1c_, questNumber);
                            }
                        }
                    }
                } else {
                    Struct_0205faf4_4* flagManagerForBit = (Struct_0205faf4_4*)func_0205ec34();
                    if (IsQuestMarkedCancelled_0206e260(flagManagerForBit, inline_0208bf78_2(questManager, questNumber))) {
                        text = GetQuestMessageDescription_0208da00((QuestMessageList_0208bf78_5*)&display->questMessages_1c_, questNumber);
                    }
                }
            }
            MessageWindow_020465c0* messageWindow = GetMessageWindow_020421a0();
            char* bodyText = messageWindow->unknown_60_;
#if defined(jpn)
            memset(bodyText, 0, 0x800);
#else
            memset(bodyText, 0, 0x960);
#endif
            Struct_0208bf78_7* acceptedQuest = FindAcceptedQuest_02096134((QuestManager_0205faf4_7*)questManager, inline_0208bf78_2(questManager, questNumber));
            if (acceptedQuest) {
                ClearMessageParams_02046380(messageWindow);
                if (acceptedQuest->hasProgressNumbers_2_0_) {
                    for (int i = 0; i < 3; i++) {
                        int number = acceptedQuest->progressNumbers_a_[i];
                        if (number > 99) number = 99;
                        SetMessageNumber_020465c0(messageWindow, i, number);
                    }
                }
                for (int i = 0; i < 2; i++) {
                    int number = acceptedQuest->messageNumbers_4_[i];
                    if (number > 99) number = 99;
                    SetMessageNumber_020465c0(messageWindow, i + 3, number);
                }
            }
#if defined(jpn)
            func_020474a8(messageWindow, 0xc, (const char*)text, bodyText);
            func_02050678(&textWindow, 0x13, 0x2e, bodyText, 0xc, 0xf, &textWidth, &textHeight);
#else
            func_02046608(messageWindow, 0xc, (const char*)text, bodyText, 0xe0, 0, 1);
            func_0204f41c(&textWindow, 0x10, 0x28, bodyText, 0xc, 0xf, &textWidth, &textHeight, 0);
#endif
            textWindow.unknown_8c_.characterAdvance_28_ = 0xa;
            textWindow.unknown_8c_.lineHeight_2a_ = 0x10;
#if defined(jpn)
            func_02050678(&textWindow, 0, 0, (const char*)((int)((StringList*)(&display->stringList_4_))->GetString(idx)), 0xa, 0xe, &textWidth, &textHeight);
#else
            func_0204f41c(&textWindow, 0, 0, (const char*)((int)((StringList*)(&display->stringList_4_))->GetString(idx)), 0xa, 0xe, &textWidth, &textHeight, 0);
#endif
            textWindow.unknown_8c_.characterAdvance_28_ = 8;
            textWindow.unknown_8c_.lineHeight_2a_ = 0x10;
#if defined(jpn)
            if (idx) {
                Struct_0208bf78_6 timestamp = inline_0208bf78_3(questManager, inline_0208bf78_2(questManager, questNumber));
                int day = timestamp.day_1_3_;
                int hour = timestamp.hour_2_0_;
                int minute = timestamp.minute_2_5_;
                func_0208d42c(display, &textWindow, 0x5c, 0xa8, timestamp.year_0_0_ + 2000, 0xf, 4, 1, 0);
                func_0208d42c(display, &textWindow, 0x82, 0xa8, timestamp.month_0_7_, 0xf, 2, 1, 0);
                inline_0208bf78_6(&textWindow, 0x9a, 0xa8, day, 0xf);
                func_0208d42c(display, &textWindow, 0xb7, 0xa8, hour, 0xf, 2, 1, 1);
                func_0208d42c(display, &textWindow, 0xcf, 0xa8, minute, 0xf, 2, 1, 1);
            }
#else
            if (idx) {
                Struct_0208bf78_6 timestamp = inline_0208bf78_3(questManager, inline_0208bf78_2(questManager, questNumber));
                char dateText[0x100] = {0};
                sprintf(dateText, data_020f1197, timestamp.day_1_3_, ((int)((StringList*)(&display->stringList_4_))->GetString((short)(timestamp.month_0_7_ + 4))), timestamp.year_0_0_ + 2000);
                func_0204f41c(&textWindow, 0xc6 - func_020420e8(dateText, 0), 0xa8, dateText, 8, 0xf, &textWidth, &textHeight, 0);
                func_0208d42c(display, &textWindow, 0xd7, 0xa8, timestamp.hour_2_0_, 0xf, 2, 1, 1);
                func_0208d42c(display, &textWindow, 0xda, 0xa8, timestamp.minute_2_5_, 0xf, 2, 0, 1);
            }
#endif
        }
        Struct_0208bf78_3 bgLayer;
        ((BGLayer*)((BGLayer_02020cb8*)&bgLayer))->Reset();
        ((BGLayer*)((unsigned char*)&bgLayer))->ConfigureTextMode(0);
        bgLayer.isSubScreen_1c_0_ = 1;
        bgLayer.bgIndex_1c_4_ = 0;
        ((BGLayer*)(&bgLayer))->SetPriority(0);
        ((BGLayer*)((BGLayer_02020cb8_5*)&bgLayer))->SetOffset(0, 0);
        SetBG0SubControl_0208c9cc(0, 0, 15, 0, 0);
        for (int i = 0; i < numFiles; i++) {
            ((BGLayer*)(&bgLayer))->ProcessGraphicsFileMetadata((const void*)((char*)files[i]));
            ((BGLayer*)((BGLayer_02020cb8_6*)&bgLayer))->StageGraphicsFileBuffer((const void*)((char*)files[i]));
        }
        backgroundLoader->RemoveTask(display->loadTaskId_bc_);
        display->loadTaskId_bc_ = -1;
        display->displayFlags_da_ &= ~0x20;
        display->loadStep_d6_ = 0;
    }
}
