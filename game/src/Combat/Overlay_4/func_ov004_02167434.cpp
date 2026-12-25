#include <globaldefs.h>

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif


struct Struct_ov004_02167434_2 {
    short questNumber_0_;
    unsigned short unknown_2_;
    char unknown_4_[4];
    struct Struct_ov004_02167434_2* pNext_8_;
};

struct Struct_ov004_02167434 {
    char unknown_0_[8];
    struct Struct_ov004_02167434_2* pFirstShownQuest_8_;
    char unknown_c_[0x3c];
    short questCount_48_;
    short extraQuestCount_4a_;
    short shownQuestCount_4c_;
    char unknown_4e_[3];
    unsigned char savedQuestStates_51_[1];
};

struct Struct_0205d594 {
    char unknown_0_[0x2cc];
    unsigned char unknown_2cc_[1];
};

struct QuestManager_02065990_3;
struct QuestDisplay_02065990_2;

extern "C" short func_ov004_02166684(int arg0);
extern "C" short GetSelectedQuestNumber_ov004_021666bc(void* menu, char* isExtraQuest);
extern "C" struct QuestManager_02065990_3* GetQuestManager_02094d6c(void);
extern "C" struct Struct_0205d594* func_0205ec34(void);
extern "C" unsigned char GetQuestIdByNumber_020965ac(QuestManager_02065990_3* questManager, unsigned char questNumber);
extern "C" int CancelQuest_02095d30(struct QuestManager_02065990_3* questManager, int questId, int isFlagsCleared);
extern "C" void BuildQuestLists_ov004_02166198(void);
extern "C" void func_ov004_02165f2c(void);
extern "C" void func_ov004_02165ef4(void* arg0);
extern "C" void MoveQuestListCursorToQuest_ov004_02166730(void* menu, int questNumber);
extern "C" void* FindMenuQuestDisplay_ov004_02165e70(void* menu, int id);
extern "C" void ReloadQuestDisplay_0208bf28(struct QuestDisplay_02065990_2* display, int questNumber, unsigned char isExtraQuest);
extern "C" void RefreshQuestList_ov004_02166bd8(void* menu);
extern "C" void QueueMenuScriptEntry_ov011_021848a0(void* menu, int entryId);

extern struct Struct_ov004_02167434* gQuestList_ov004_0217101c;
static inline Struct_ov004_02167434* inline_ov004_02167434() {
#if defined(jpn)
    return *(Struct_ov004_02167434**)((char*)&gQuestList_ov004_0217101c + 4);
#else
    return gQuestList_ov004_0217101c;
#endif
}

extern "C" static inline unsigned char* func_0205d594(struct Struct_0205d594* arg0) { return arg0->unknown_2cc_; }

// USA: CancelSelectedQuest_ov004_02167434
extern "C" ARM int CancelSelectedQuest_ov004_02167434(void* menu) {
    short selectedIndex = func_ov004_02166684((int)menu);
    short shownQuestNumber;
    char isExtraQuest;
    short questNumber = GetSelectedQuestNumber_ov004_021666bc(menu, &isExtraQuest);
    struct QuestManager_02065990_3* questManager = GetQuestManager_02094d6c();
    struct Struct_0205d594* flagManager = func_0205ec34();
    unsigned char questId = GetQuestIdByNumber_020965ac(questManager, (unsigned char)questNumber);
    CancelQuest_02095d30(questManager, questId, 1);

    unsigned char stateByteIndex = questId >> 1;
    unsigned char* questStates = func_0205d594(flagManager);
    unsigned char keptNibbleMask = (unsigned char)(questId & 1) == 0 ? 0xf0 : 0xf;
    unsigned char questStateBits = questStates[stateByteIndex] & ~keptNibbleMask;
    inline_ov004_02167434()->savedQuestStates_51_[stateByteIndex] &= keptNibbleMask;
    inline_ov004_02167434()->savedQuestStates_51_[stateByteIndex] |= questStateBits;

    BuildQuestLists_ov004_02166198();
    func_ov004_02165f2c();

    struct Struct_ov004_02167434* questList = inline_ov004_02167434();
    struct Struct_ov004_02167434_2* quest = questList->pFirstShownQuest_8_;
    if (questList->shownQuestCount_4c_ != 0 && quest != 0) {
        func_ov004_02165ef4(menu);
        short questIndex = 0;
        while (quest != 0 && selectedIndex != questIndex) {
            if (quest->pNext_8_ == 0) {
                break;
            }
            questIndex++;
            quest = quest->pNext_8_;
        }
        MoveQuestListCursorToQuest_ov004_02166730(menu, quest->questNumber_0_);
        unsigned char isShownQuestExtra = isExtraQuest;
        shownQuestNumber = quest->questNumber_0_;
        void* questDisplayObject = FindMenuQuestDisplay_ov004_02165e70(menu, 7);
        if (questDisplayObject != 0) {
            ReloadQuestDisplay_0208bf28((struct QuestDisplay_02065990_2*)((char*)questDisplayObject + 0x34), shownQuestNumber, isShownQuestExtra);
        }
        RefreshQuestList_ov004_02166bd8(menu);
        QueueMenuScriptEntry_ov011_021848a0(menu, 0x6c);
    } else {
        unsigned char isCancelledQuestExtra = isExtraQuest;
        void* emptyDisplayObject = FindMenuQuestDisplay_ov004_02165e70(menu, 7);
        if (emptyDisplayObject != 0) {
            ReloadQuestDisplay_0208bf28((struct QuestDisplay_02065990_2*)((char*)emptyDisplayObject + 0x34), 9999, isCancelledQuestExtra);
        }
        RefreshQuestList_ov004_02166bd8(menu);
        if (questList->questCount_48_ == 0 && questList->extraQuestCount_4a_ == 0) {
            QueueMenuScriptEntry_ov011_021848a0(menu, 0x6b);
        } else {
            QueueMenuScriptEntry_ov011_021848a0(menu, 0x12c);
        }
    }
    return 0;
}
