#include <globaldefs.h>
#include <Memory/SafeAllocator.h>
#include <std_library_functions.h>

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif


struct Struct_ov004_02166198 {
    unsigned short questId_0_0_ : 9;
    unsigned short isNonStoryQuest_1_1_ : 1;
    unsigned short isExtraQuest_1_2_ : 1;
    unsigned short unknown_1_3_ : 1;
    unsigned short unknown_1_4_ : 1;
    unsigned short unknown_1_5_ : 3;
};
struct QuestManager_02065990_3 {
    unsigned char unknown_0_[0xa8];
    Struct_ov004_02166198* unknown_a8_;
    unsigned char unknown_ac_[0xcc];
};
struct FlagManager_0205faf4_3;
struct FlagManager_0205faf4_13;
struct Struct_ov000_02179cdc_2 {
    short unknown_0_;
    unsigned short questState_2_0_ : 2;
    unsigned short isExtraQuest_2_2_ : 1;
    unsigned short unknown_2_3_ : 1;
    unsigned short isNonStoryQuest_2_4_ : 1;
    unsigned short unknown_2_5_ : 1;
    unsigned short unknown_2_6_ : 10;
    char numberText_4_[4];
    int pNext_8_;
};
struct Struct_ov004_02166198_2 {
    Struct_ov000_02179cdc_2* pQuests_0_;
    Struct_ov000_02179cdc_2* pExtraQuests_4_;
    unsigned char unknown_8_[0x28];
    SafeAllocator questAllocator_30_;
    unsigned char unknown_44_[4];
    short questCount_48_;
    short extraQuestCount_4a_;
    short unknown_4c_;
    short questMessageCount_4e_;
};
extern "C" int* GetQuestManager_02094d6c();
extern "C" void* func_0205ec34();
extern "C" unsigned char GetQuestIdByNumber_020965ac(QuestManager_02065990_3*, unsigned char);
extern "C" int GetQuestState_0206e120(FlagManager_0205faf4_3*, int);
extern "C" int IsQuestUnlocked_0206e2dc(FlagManager_0205faf4_13*, int);
extern "C" int IsQuestCompleted_02096088(void*, int);
extern "C" void ClearShownQuestList_ov004_021660f4();
struct Struct_ov004_0217101c_2 {
#if defined(jpn)
    void** unknown_0_;
    Struct_ov004_02166198_2* unknown1_0_;
#else
    Struct_ov004_02166198_2* unknown1_0_;
    void** unknown_4_;
#endif
    Struct_ov004_02166198_2* inline_ov004_02166198() { return unknown1_0_; }
};
extern Struct_ov004_0217101c_2 gQuestList_ov004_0217101c;
#if defined(jpn)
extern char gQuestNumberFormat_ov004_jpn_02170e54[];
#else
extern char gQuestNumberFormat_ov004_021705a0[];
#endif

// USA: BuildQuestLists_ov004_02166198
extern "C" ARM void BuildQuestLists_ov004_02166198() {
    Struct_ov000_02179cdc_2* quests;
    Struct_ov000_02179cdc_2* extraQuests;
    Struct_ov004_02166198* questSummaries;
    Struct_ov004_02166198_2* questList = gQuestList_ov004_0217101c.inline_ov004_02166198();
    short questMessageCount = questList->questMessageCount_4e_;
    QuestManager_02065990_3* questManager = (QuestManager_02065990_3*)(GetQuestManager_02094d6c());
    questSummaries = questManager->unknown_a8_;
    void* flagManager = func_0205ec34();
    short questCount = 0;
    short extraQuestCount = 0;
    Struct_ov004_02166198* candidateSummary;
    short candidateQuestNumber;
    for (candidateQuestNumber = 1; candidateQuestNumber <= questMessageCount; candidateQuestNumber++) {
        int candidateQuestId = GetQuestIdByNumber_020965ac(questManager, (unsigned char)(candidateQuestNumber));
        candidateSummary = questSummaries;
        int candidateIndex;
        for (candidateIndex = 0; candidateIndex < 0xcc; candidateIndex++, candidateSummary++) {
            if (candidateSummary->questId_0_0_ == candidateQuestId) break;
        }
        if (candidateIndex == 0xcc) continue;
        if (candidateSummary->questId_0_0_ == 0 || candidateSummary->questId_0_0_ >= 0xff) continue;
        int candidateQuestState = GetQuestState_0206e120((FlagManager_0205faf4_3*)(flagManager), candidateSummary->questId_0_0_);
        if (candidateSummary->isExtraQuest_1_2_) {
            if (IsQuestUnlocked_0206e2dc((FlagManager_0205faf4_13*)(flagManager), candidateSummary->questId_0_0_)) extraQuestCount++;
        } else {
            switch (candidateQuestState) {
            case 1:
                if (IsQuestCompleted_02096088(questManager, candidateSummary->questId_0_0_)) questCount++;
                break;
            case 2:
            case 3:
                questCount++;
                break;
#if !defined(jpn)
            case 0:
                if (IsQuestCompleted_02096088(questManager, candidateSummary->questId_0_0_)) questCount++;
                break;
#endif
            }
        }
    }
    questList->questCount_48_ = questCount;
    questList->extraQuestCount_4a_ = extraQuestCount;
    questList->pQuests_0_ = 0;
    questList->pExtraQuests_4_ = 0;
    questList->questAllocator_30_.Reset();
    if (questCount) questList->pQuests_0_ = (Struct_ov000_02179cdc_2*)(questList->questAllocator_30_.Allocate(questCount * sizeof(Struct_ov000_02179cdc_2)));
    if (extraQuestCount) questList->pExtraQuests_4_ = (Struct_ov000_02179cdc_2*)(questList->questAllocator_30_.Allocate(extraQuestCount * sizeof(Struct_ov000_02179cdc_2)));
    short filledQuestCount = 0;
    short filledExtraQuestCount = 0;
    quests = questList->pQuests_0_;
    extraQuests = questList->pExtraQuests_4_;
    for (short i = 1; i <= questMessageCount; i++) {
        int questState;
        int questId = GetQuestIdByNumber_020965ac(questManager, (unsigned char)(i));
        Struct_ov004_02166198* questSummary = questSummaries;
        int summaryIndex;
        for (summaryIndex = 0; summaryIndex < 0xcc; summaryIndex++, questSummary++) {
            if (questSummary->questId_0_0_ == questId) break;
        }
        if (summaryIndex == 0xcc) continue;
        if (questSummary->questId_0_0_ == 0 || questSummary->questId_0_0_ >= 0xff) continue;
        questState = GetQuestState_0206e120((FlagManager_0205faf4_3*)(flagManager), questSummary->questId_0_0_);
        bool isListed = false;
        if (questSummary->isExtraQuest_1_2_) {
            if (IsQuestUnlocked_0206e2dc((FlagManager_0205faf4_13*)(flagManager), questSummary->questId_0_0_)) {
                isListed = true;
                if (questState == 1 && IsQuestCompleted_02096088(questManager, questSummary->questId_0_0_)) questState = 3;
            }
        } else {
            switch (questState) {
            case 1:
                if (IsQuestCompleted_02096088(questManager, questSummary->questId_0_0_)) { isListed = true; questState = 3; }
                break;
            case 2:
            case 3:
                isListed = true;
                break;
#if !defined(jpn)
            case 0:
                if (IsQuestCompleted_02096088(questManager, questSummary->questId_0_0_)) { isListed = true; questState = 3; }
                break;
#endif
            }
        }
        if (!isListed) continue;
        short* filledCount = &filledQuestCount;
        Struct_ov000_02179cdc_2* quest = &quests[filledQuestCount];
        if (questSummary->isExtraQuest_1_2_) {
            filledCount = &filledExtraQuestCount;
            quest = &extraQuests[filledExtraQuestCount];
        }
        quest->unknown_0_ = -1;
        quest->questState_2_0_ = 0;
        quest->isExtraQuest_2_2_ = 0;
        quest->unknown_2_3_ = 0;
        quest->isNonStoryQuest_2_4_ = 0;
        quest->unknown_2_5_ = 0;
        quest->pNext_8_ = 0;
        memset(quest->numberText_4_, 0, sizeof(quest->numberText_4_));
        quest->unknown_0_ = i;
        quest->questState_2_0_ = (unsigned short)(questState);
        quest->isExtraQuest_2_2_ = questSummary->isExtraQuest_1_2_;
        quest->unknown_2_3_ = questSummary->unknown_1_4_;
        quest->isNonStoryQuest_2_4_ = questSummary->isNonStoryQuest_1_1_;
        quest->unknown_2_5_ = questSummary->unknown_1_3_;
#if defined(jpn)
        sprintf(quest->numberText_4_, gQuestNumberFormat_ov004_jpn_02170e54, i);
#else
        sprintf(quest->numberText_4_, gQuestNumberFormat_ov004_021705a0, i);
#endif
        quest->pNext_8_ = 0;
        (*filledCount)++;
    }
    ClearShownQuestList_ov004_021660f4();
}
