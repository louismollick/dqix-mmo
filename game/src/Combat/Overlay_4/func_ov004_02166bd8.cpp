#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif


struct MenuGrid_ov004_02153e20 {
    char unknown_0_[0x5c];
    short page_5c_;
    short pageCount_5e_;
};

struct Struct_ov004_02166bd8 {
    char unknown_0_[0x3a];
    unsigned char isShortenedUnderWindow_3a_;
    char unknown_3b_[9];
    short oamCount_44_;
    short oamCountUnderWindow_46_;
};

struct QuestManager_02065990_3 {
    char unknown_0_[0xa8];
    unsigned char unknown_a8_[1];
};

struct Struct_ov004_02166bd8_2 {
    short questNumber_0_;
    unsigned short questState_2_0_ : 2;
    unsigned short isExtraQuest_2_2_ : 1;
    unsigned short unknown_2_3_ : 1;
    unsigned short isNonStoryQuest_2_4_ : 1;
    unsigned short unknown_2_5_ : 11;
    char numberText_4_[4];
    Struct_ov004_02166bd8_2* pNext_8_;
};

struct Struct_ov004_02166bd8_3 {
    int unknown_0_;
    const char* pTitle_4_;
};

struct QuestMessageList_0208bf78_5 {
    int unknown_0_[4];
};

struct Struct_ov004_02166bd8_4 {
    char unknown_0_[8];
    Struct_ov004_02166bd8_2* pFirstShownQuest_8_;
    QuestMessageList_0208bf78_5 questMessages_c_;
};

struct Struct_ov004_0217101c_3 {
#if defined(jpn)
    char** unknown_0_;
    Struct_ov004_02166bd8_4* unknown_4_;
#else
    Struct_ov004_02166bd8_4* unknown_0_;
    char** unknown_4_;
#endif
};

extern "C" void* func_0205ec34();
extern "C" void RefreshQuestListModeLabels_ov004_02166608(void*);
extern "C" MenuGrid_ov004_02153e20* func_ov023_021f6524(void*, int);
extern "C" QuestManager_02065990_3* GetQuestManager_02094d6c();
extern "C" void GetMessageWindow_020421a0();
extern "C" void func_ov023_021f65d4(void*, int, int);
extern "C" Struct_ov004_02166bd8_3* FindQuestMessage_0208d994(QuestMessageList_0208bf78_5*, int);
extern "C" void SetMenuGridCell_ov023_021f9b30(MenuGrid_ov004_02153e20*, unsigned short, unsigned int, unsigned int);
extern "C" Struct_ov004_02166bd8* func_ov004_02165ea4(void*, int, int);
struct Struct_02000c9c_8;
extern "C" int func_0200fb08(Struct_02000c9c_8*);
extern "C" unsigned int GetQuestIdByNumber_020965ac(QuestManager_02065990_3*, unsigned char);
extern "C" int IsQuestBitSet_02096100(int, unsigned char*, int);
extern "C" const char* FindMenuObjectString_ov023_021f63ac(void*, int, int);
extern "C" void* memset(void*, int, unsigned int);
extern "C" void AppendXPositionTag_02041a28(char*, int);
extern "C" void AppendText_02042058(char*, const char*);
extern "C" void SetMenuTextLabelText_ov023_021f63f8(void*, int, char*, int);
extern "C" void func_ov023_021f6600(void*, int, int);
extern "C" void MoveMenuGridCursorToFilledCell_ov023_021f9d14(MenuGrid_ov004_02153e20*, void*);
extern "C" void SetMenuWindowPageNumbers_ov023_021f6630(int, int, short, short);

extern Struct_ov004_0217101c_3 gQuestList_ov004_0217101c;

#if defined(jpn)
struct Struct_ov004_0215de9c;
extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" Struct_ov004_0215de9c* FindMenuObjectById_ov023_021f6880(void*, int);
extern "C" int func_ov023_021f6f10(Struct_ov004_0215de9c*);
extern "C" void func_ov023_021fb27c(Struct_ov004_0215de9c*, int);
extern "C" void func_ov023_021fa62c(Struct_ov004_0215de9c*, int);
extern "C" void func_ov023_021fa634(Struct_ov004_0215de9c*, int);
extern "C" void SetMenuTextLabelStringId_ov023_021f645c(void*, int, unsigned short, unsigned char);
extern const char data_ov004_02170e59[];

struct Struct_ov004_0215de9c {
    Struct_ov004_0215de9c* inline_ov004_02166bd8_2(int arg0) {
        func_ov023_021fb27c(this, arg0);
        return this;
    }
};

static inline Struct_ov004_0215de9c* inline_ov004_02166bd8(Struct_ov004_0215de9c* arg0) {
    return (arg0 == NULL) ? NULL : (func_ov023_021f6f10(arg0) != 1) ? NULL : arg0;
}
#endif

// USA: RefreshQuestList_ov004_02166bd8
// JPN: RefreshQuestList_ov004_02166bd8
extern "C" ARM int RefreshQuestList_ov004_02166bd8(void* menu) {
    func_0205ec34();
    RefreshQuestListModeLabels_ov004_02166608(menu);
    short page = 0;
    short pageCount = 1;
    MenuGrid_ov004_02153e20* grid = func_ov023_021f6524(menu, 0x5b);
    if (grid) {
        page = grid->page_5c_;
        pageCount = grid->pageCount_5e_;
    }
    Struct_ov004_02166bd8_2* quest;
#if defined(jpn)
    Struct_ov004_02166bd8_4* questList = gQuestList_ov004_0217101c.unknown_4_;
#endif
    int rowTextId = 0xbe;
    int hiddenObjectId = 0xc8;
    int stateIconId = 0xd2;
    int storyIconId = 0xdc;
#if !defined(jpn)
    Struct_ov004_02166bd8_4* questList = gQuestList_ov004_0217101c.unknown_0_;
#endif
    quest = questList->pFirstShownQuest_8_;
    short skipCount = page * 8;
    while (quest && skipCount) {
        skipCount--;
        quest = quest->pNext_8_;
    }
    QuestManager_02065990_3* questManager = GetQuestManager_02094d6c();
    GetMessageWindow_020421a0();
#if !defined(jpn)
    unsigned char* var11 = questManager->unknown_a8_;
#endif
    for (short row = 0; row < 8; rowTextId++, hiddenObjectId++, stateIconId++, storyIconId++, row++) {
        int isRowFilled = 0;
        func_ov023_021f65d4(menu, rowTextId, 8);
        func_ov023_021f65d4(menu, hiddenObjectId, 8);
        func_ov023_021f65d4(menu, stateIconId, 8);
        func_ov023_021f65d4(menu, storyIconId, 8);
        if (quest) {
            Struct_ov004_02166bd8_3* questMessage = FindQuestMessage_0208d994(&questList->questMessages_c_, quest->questNumber_0_);
            if (questMessage) {
                isRowFilled = 1;
                SetMenuGridCell_ov023_021f9b30(grid, rowTextId, (unsigned short)row, 0);
                int isStoryIconShown = 0;
                if (!quest->isNonStoryQuest_2_4_) {
#if defined(jpn)
                    Struct_ov004_0215de9c* var25 = inline_ov004_02166bd8(FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), storyIconId));
                    Struct_ov004_0215de9c* storyIcon = (var25 == NULL) ? NULL : var25->inline_ov004_02166bd8_2(6);
                    func_ov023_021fa62c(storyIcon, 0x40004000);
                    func_ov023_021fa634(storyIcon, -1);
                    if (row >= 1 && row <= 3)
                        func_ov023_021fa634(storyIcon, 0x4000);
#else
                    Struct_ov004_02166bd8* storyIcon = func_ov004_02165ea4(menu, storyIconId, 6);
                    storyIcon->oamCount_44_ = 4;
                    storyIcon->oamCountUnderWindow_46_ = 0;
                    storyIcon->isShortenedUnderWindow_3a_ = (row != 0);
                    if (row >= 1 && row <= 3) {
                        int language = func_0200fb08((Struct_02000c9c_8*)GameState::GetInstance());
                        int oamCountUnderWindow = 2;
                        switch (language) {
                        case 4:
                            oamCountUnderWindow = 3;
                            break;
                        case 3:
                            oamCountUnderWindow = 1;
                            break;
                        case 5:
                            oamCountUnderWindow = 3;
                            break;
                        }
                        storyIcon->oamCountUnderWindow_46_ = oamCountUnderWindow;
                    }
#endif
                    isStoryIconShown = 1;
                }
#if defined(jpn)
                unsigned short metatileIndex = 5;
                unsigned short var24 = 0xf;
                unsigned int questId = GetQuestIdByNumber_020965ac(questManager, (unsigned char)quest->questNumber_0_);
                int isQuestAccepted = IsQuestBitSet_02096100((int)questManager, questManager->unknown_a8_ + 0x400, questId);
                if (quest->isExtraQuest_2_2_ && !isQuestAccepted)
                    metatileIndex = 10;
                const char* title = questMessage->pTitle_4_;
                switch (quest->questState_2_0_) {
                case 0:
                case 1:
                    metatileIndex = 5;
                    if (!isQuestAccepted)
                        title = data_ov004_02170e59;
                    break;
                case 2:
                    metatileIndex = 6;
                    var24 = 0xd;
                    break;
                case 3:
                    metatileIndex = 7;
                    var24 = 9;
                    break;
                }
#else
                unsigned int questId = GetQuestIdByNumber_020965ac(questManager, (unsigned char)quest->questNumber_0_);
                int isQuestAccepted = IsQuestBitSet_02096100((int)questManager, var11 + 0x400, questId);
                int metatileIndex = 10;
                const char* title = questMessage->pTitle_4_;
                switch (quest->questState_2_0_) {
                case 0:
                case 1:
                    if (!isQuestAccepted)
                        title = FindMenuObjectString_ov023_021f63ac(menu, 3, 10);
                    break;
                case 2:
                    metatileIndex = 11;
                    break;
                case 3:
                    metatileIndex = 12;
                    break;
                }
#endif
#if defined(jpn)
                char* rowText = gQuestList_ov004_0217101c.unknown_0_[row];
#else
                char* rowText = gQuestList_ov004_0217101c.unknown_4_[row];
#endif
                memset(rowText, 0, 0x80);
#if defined(jpn)
                AppendText_02042058(rowText, quest->numberText_4_);
                AppendXPositionTag_02041a28(rowText, 0x30);
#else
                AppendXPositionTag_02041a28(rowText, 0x1c);
                AppendText_02042058(rowText, quest->numberText_4_);
                AppendXPositionTag_02041a28(rowText, 0x2e);
#endif
                if (title)
                    AppendText_02042058(rowText, title);
                SetMenuTextLabelText_ov023_021f63f8(menu, rowTextId, rowText, 0xf);
#if defined(jpn)
                SetMenuTextLabelStringId_ov023_021f645c(menu, stateIconId, metatileIndex, var24);
#else
                func_ov004_02165ea4(menu, stateIconId, metatileIndex)->isShortenedUnderWindow_3a_ = 0;
#endif
                func_ov023_021f6600(menu, rowTextId, 8);
                func_ov023_021f6600(menu, stateIconId, 8);
                if (isStoryIconShown)
                    func_ov023_021f6600(menu, storyIconId, 8);
            }
            quest = quest->pNext_8_;
        }
        if (!isRowFilled)
            SetMenuGridCell_ov023_021f9b30(grid, 0, (unsigned short)row, 0);
    }
    MoveMenuGridCursorToFilledCell_ov023_021f9d14(grid, menu);
    SetMenuWindowPageNumbers_ov023_021f6630((int)menu, 0x17, page, pageCount);
    return 0;
}
