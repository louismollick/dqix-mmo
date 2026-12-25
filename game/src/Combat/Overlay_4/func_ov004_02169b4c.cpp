#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct StringList_02072a68_2;
struct MessageWindow_020465c0;
struct MenuGrid_ov004_021549e4_3;
struct Struct_02046574_2;
#if defined(jpn)
extern "C" void* func_ov004_02168f08(void* arg0, int arg1);
extern "C" void func_020474a8(void* arg0, int arg1, char* arg2, char* arg3);
#else
extern "C" void* func_ov023_021f6524(void* arg0, int arg1);
#endif
#if defined(jpn)
extern "C" struct StringList_02072a68_2* FindMenuStringList_ov004_02168b08(void* arg0, int arg1);
#else
extern "C" struct StringList_02072a68_2* FindMenuStringList_ov004_02168b08(void* menu, int id);
#endif
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void* func_02053c6c(unsigned char* arg0);
extern "C" void* func_0205ec34(void* arg0);
extern "C" int GetMenuGridCursorIndex_ov023_021f9bc8(char* grid);
extern "C" unsigned int GetMenuGridCell_ov023_021f9b6c(struct MenuGrid_ov004_021549e4_3* grid, unsigned int row, unsigned int column);
extern "C" void __clear(void* arg0, int arg1);
extern "C" void func_02042764(const char* arg0, char* arg1, int arg2);
extern "C" void* FindMenuTextLabel_ov004_02168a6c(void* menu, int id);
extern "C" void* FindStringInList_02072a68(struct StringList_02072a68_2* stringList, int stringId);
extern "C" void ClearMessageParams_02046380(void* window);
extern "C" void SetMessageString_02046574(struct Struct_02046574_2* window, int index, char* text);
extern "C" void func_02046608(void* arg0, int arg1, char* arg2, char* arg3, int arg4, int arg5, unsigned char arg6);
extern "C" char* func_020d2f88(char* arg0, char* arg1);
extern "C" int GetBattleRecords_020ac4c0(void* records);
extern "C" void SetMessageNumber_020465c0(struct MessageWindow_020465c0* window, int index, int number);
extern "C" int func_0206dfb0(int arg0, unsigned char* arg1, int arg2);
extern "C" void SetMessageNumberWidth_020465f0(unsigned char* window, int index, unsigned char width);
extern "C" void SetMessageNumberAlignment_020465d8(unsigned char* window, int index, unsigned char alignment);
#if defined(jpn)
extern "C" void* func_ov004_02168fa4(void*, int);
extern "C" void RedrawMenuWindow_ov023_021f809c(void*, void*);
#else
extern "C" int func_ov023_021f6680(void* arg0, int arg1);
#endif

struct Struct_ov004_02169b4c {
    unsigned int playTimeHours_0_0_ : 14;
    unsigned int alchemyCount_1_6_ : 17;
    unsigned int unknown_3_7_ : 1;
    unsigned int multiplayerTimeHours_4_0_ : 14;
    unsigned int battleVictoryCount_5_6_ : 17;
    unsigned int unknown_7_7_ : 1;
    unsigned int playTimeMinutes_8_0_ : 7;
    unsigned int multiplayerTimeMinutes_8_7_ : 7;
    unsigned int defeatedMonsterListCompletion_9_6_ : 7;
    unsigned int itemListCompletion_a_5_ : 7;
    unsigned int unknown_b_4_ : 4;
    unsigned int accoladeCount_c_0_ : 10;
    unsigned int completedGrottoCount_d_2_ : 14;
    unsigned int wardrobeCompletion_f_0_ : 7;
    unsigned int unknown_f_7_ : 1;
    unsigned int completedQuestCount_10_0_ : 9;
    unsigned int canvassedGuestCount_11_1_ : 14;
    unsigned int alchenomiconCompletion_12_7_ : 7;
    unsigned int unknown_13_6_ : 2;
    short titleId_14_;
    unsigned char gender_16_0_ : 1;
};

struct Struct_ov004_02169b4c_2 {
    char unknown_0_[6];
    char name_6_[0xe];
    struct Struct_ov004_02169b4c summary_14_;
};

struct Struct_ov004_02169b4c_3 {
    unsigned short unknown_0_;
    unsigned char unknown_2_;
    unsigned char unknown_3_;
    unsigned short unknown_4_;
    unsigned char unknown_6_;
    unsigned char unknown_7_;
    unsigned int unknown_8_0_ : 24;
    unsigned int completedQuestCount_b_0_ : 8;
    unsigned int unknown_c_0_ : 14;
    unsigned int completedGrottoCount_d_6_ : 14;
    unsigned int unknown_f_4_ : 4;
    char unknown_10_[0xb0 - 0x10];
};

struct Struct_ov004_02169b4c_4 {
#if defined(jpn)
    char unknown_0_[0x10];
#else
    char unknown1_0_[0x190];
#endif
    char* pPalsList_190_;
    struct Struct_ov004_02169b4c* pOwnSummary_194_;
    unsigned char isOwnRecordsShown_198_;
    char unknown_199_[3];
    char* pTextBuffer_19c_;
};

struct Struct_ov004_02169b4c_5 { char unknown_0_[0x5c]; short page_5c_; };
struct Struct_ov004_02169b4c_6 { int unknown_0_, y_4_, unknown_8_; };

class Struct_ov004_02169b4c_7 {
public:
    virtual void inline_ov004_02169b4c();
    virtual void inline_ov004_02169b4c_2();
    virtual void inline_ov004_02169b4c_3();
    virtual void inline_ov004_02169b4c_4();
    virtual void inline_ov004_02169b4c_5();
    virtual void inline_ov004_02169b4c_6();
    virtual void inline_ov004_02169b4c_7();
    virtual void inline_ov004_02169b4c_8(struct Struct_ov004_02169b4c_6* arg0);
    virtual struct Struct_ov004_02169b4c_6 inline_ov004_02169b4c_9();
    char unknown_4_[8];
    unsigned char unknown_c_0_ : 3;
    unsigned char isHidden_c_3_ : 1;
    char unknown_d_[0x20 - 0xd];
    char* pText_20_;
    char unknown_24_[0x45 - 0x24];
    unsigned char unknown_45_0_ : 1;
    unsigned char alignment_45_1_ : 6;
};

extern struct Struct_ov004_02169b4c_4* gPalsMenu_ov004_02171030;
extern char gNewlineText_ov004_02170704[];

// JPN: ShowPlayerRecords_ov004_02169b4c (0216a044)
// USA: ShowPlayerRecords_ov004_02169b4c
extern "C" ARM int ShowPlayerRecords_ov004_02169b4c(void* menu) {
    char* palsList = gPalsMenu_ov004_02171030->pPalsList_190_;
    if (!palsList) return 0;

#if defined(jpn)
    struct Struct_ov004_02169b4c_5* grid = static_cast<Struct_ov004_02169b4c_5*>(func_ov004_02168f08(menu, 0x64));
#else
    struct Struct_ov004_02169b4c_5* grid = static_cast<Struct_ov004_02169b4c_5*>(func_ov023_021f6524(menu, 0x64));
#endif
#if defined(jpn)
    struct StringList_02072a68_2* stringList = FindMenuStringList_ov004_02168b08(menu, 3);
#else
    struct StringList_02072a68_2* stringList = FindMenuStringList_ov004_02168b08(menu, 3);
#endif
    void* messageWindow = (void*)GetMessageWindow_020421a0();
    unsigned char* memberData = (unsigned char*)func_02053c6c((unsigned char*)GameState::GetInstance()->GetProtagonist());
    unsigned char* flagManager = (unsigned char*)func_0205ec34(memberData);
#if defined(jpn)
    struct StringList_02072a68_2* profileStringList = FindMenuStringList_ov004_02168b08(menu, 9);
#else
    struct StringList_02072a68_2* profileStringList = FindMenuStringList_ov004_02168b08(menu, 9);
#endif
#if defined(jpn)
    struct StringList_02072a68_2* maleTitleStringList = FindMenuStringList_ov004_02168b08(menu, 6);
#else
    struct StringList_02072a68_2* maleTitleStringList = FindMenuStringList_ov004_02168b08(menu, 6);
#endif
#if defined(jpn)
    struct StringList_02072a68_2* femaleTitleStringList = FindMenuStringList_ov004_02168b08(menu, 7);
#else
    struct StringList_02072a68_2* femaleTitleStringList = FindMenuStringList_ov004_02168b08(menu, 7);
#endif
    short page = grid->page_5c_;
    int cursorIndex = GetMenuGridCursorIndex_ov023_021f9bc8((char*)grid);
    int palIndex = cursorIndex + page * 8;
    if (!GetMenuGridCell_ov023_021f9b6c((struct MenuGrid_ov004_021549e4_3*)grid, (unsigned short)cursorIndex, 0)) return 0;

    struct Struct_ov004_02169b4c_2* palRecord = (struct Struct_ov004_02169b4c_2*)(palsList + 4) + palIndex;
#if !defined(jpn)
    char nameBuffer[0x30];
    __clear(nameBuffer, 0x30);
#endif
    char* name;
    struct Struct_ov004_02169b4c* summary;
    if (gPalsMenu_ov004_02171030->isOwnRecordsShown_198_) {
        name = (char*)(memberData + 0x3c);
        summary = gPalsMenu_ov004_02171030->pOwnSummary_194_;
    } else {
        summary = &palRecord->summary_14_;
#if defined(jpn)
        name = palRecord->name_6_;
#else
        func_02042764(palRecord->name_6_, nameBuffer, 1);
        name = nameBuffer;
#endif
    }

    char* textCursor = gPalsMenu_ov004_02171030->pTextBuffer_19c_;
    memset(textCursor, 0, 4);
    Struct_ov004_02169b4c_7* label;

#if defined(jpn)
    ClearMessageParams_02046380(messageWindow);
    char* timeFormat = static_cast<char*>(FindStringInList_02072a68(stringList, 0x23));
    SetMessageNumber_020465c0(static_cast<MessageWindow_020465c0*>(messageWindow), 0, summary->playTimeHours_0_0_);
    SetMessageNumberWidth_020465f0(static_cast<unsigned char*>(messageWindow), 0, 4);
    SetMessageNumberAlignment_020465d8(static_cast<unsigned char*>(messageWindow), 0, 1);
    SetMessageNumber_020465c0(static_cast<MessageWindow_020465c0*>(messageWindow), 1, summary->playTimeMinutes_8_0_);
    SetMessageNumberWidth_020465f0(static_cast<unsigned char*>(messageWindow), 1, 2);
    SetMessageNumberAlignment_020465d8(static_cast<unsigned char*>(messageWindow), 1, 1);
    func_020474a8(messageWindow, 8, timeFormat, textCursor);
    label = static_cast<Struct_ov004_02169b4c_7*>(FindMenuTextLabel_ov004_02168a6c(menu, 0x190));
    label->pText_20_ = textCursor;
    textCursor += strlen(textCursor) + 1;

    ClearMessageParams_02046380(messageWindow);
    SetMessageNumber_020465c0(static_cast<MessageWindow_020465c0*>(messageWindow), 0, summary->multiplayerTimeHours_4_0_);
    SetMessageNumberWidth_020465f0(static_cast<unsigned char*>(messageWindow), 0, 4);
    SetMessageNumberAlignment_020465d8(static_cast<unsigned char*>(messageWindow), 0, 1);
    SetMessageNumber_020465c0(static_cast<MessageWindow_020465c0*>(messageWindow), 1, summary->multiplayerTimeMinutes_8_7_);
    SetMessageNumberWidth_020465f0(static_cast<unsigned char*>(messageWindow), 1, 2);
    SetMessageNumberAlignment_020465d8(static_cast<unsigned char*>(messageWindow), 1, 1);
    func_020474a8(messageWindow, 8, static_cast<char*>(FindStringInList_02072a68(stringList, 0x23)), textCursor);
    label = static_cast<Struct_ov004_02169b4c_7*>(FindMenuTextLabel_ov004_02168a6c(menu, 0x191));
    label->pText_20_ = textCursor;
    textCursor += strlen(textCursor) + 1;

#else
    label = static_cast<Struct_ov004_02169b4c_7*>(FindMenuTextLabel_ov004_02168a6c(menu, 0x190));
    label->alignment_45_1_ = 2;
    sprintf(textCursor, static_cast<char*>(FindStringInList_02072a68(stringList, 0x23)), summary->playTimeHours_0_0_);
    label->pText_20_ = textCursor;
    textCursor += strlen(textCursor) + 1;

    label = static_cast<Struct_ov004_02169b4c_7*>(FindMenuTextLabel_ov004_02168a6c(menu, 0x1c2));
    label->alignment_45_1_ = 2;
    sprintf(textCursor, static_cast<char*>(FindStringInList_02072a68(stringList, 0x23)), summary->playTimeMinutes_8_0_);
    label->pText_20_ = textCursor;
    textCursor += strlen(textCursor) + 1;

    label = static_cast<Struct_ov004_02169b4c_7*>(FindMenuTextLabel_ov004_02168a6c(menu, 0x191));
    label->alignment_45_1_ = 2;
    sprintf(textCursor, static_cast<char*>(FindStringInList_02072a68(stringList, 0x23)), summary->multiplayerTimeHours_4_0_);
    label->pText_20_ = textCursor;
    textCursor += strlen(textCursor) + 1;

    label = static_cast<Struct_ov004_02169b4c_7*>(FindMenuTextLabel_ov004_02168a6c(menu, 0x1c3));
    label->alignment_45_1_ = 2;
    sprintf(textCursor, static_cast<char*>(FindStringInList_02072a68(stringList, 0x23)), summary->multiplayerTimeMinutes_8_7_);
    label->pText_20_ = textCursor;
    textCursor += strlen(textCursor) + 1;

#endif
    ClearMessageParams_02046380(messageWindow);
    char* title;
    if (summary->titleId_14_ >= 700) {
        title = static_cast<char*>(FindStringInList_02072a68(profileStringList, (short)(summary->titleId_14_ + 20000)));
    } else if (summary->gender_16_0_) {
        title = static_cast<char*>(FindStringInList_02072a68(femaleTitleStringList, summary->titleId_14_));
    } else {
        title = static_cast<char*>(FindStringInList_02072a68(maleTitleStringList, summary->titleId_14_));
    }
    SetMessageString_02046574((struct Struct_02046574_2*)messageWindow, 0, title);
    SetMessageString_02046574((struct Struct_02046574_2*)messageWindow, 1, name);
#if defined(jpn)
    func_020474a8(messageWindow, 0xa, static_cast<char*>(FindStringInList_02072a68(stringList, 0x22)), textCursor);
#else
    func_02046608(messageWindow, 0xa, static_cast<char*>(FindStringInList_02072a68(stringList, 0x22)), textCursor, 0xf0, 1, 0);
#endif

    label = static_cast<Struct_ov004_02169b4c_7*>(FindMenuTextLabel_ov004_02168a6c(menu, 0x192));
    label->pText_20_ = textCursor;
#if !defined(jpn)
    struct Struct_ov004_02169b4c_6 titlePosition = label->inline_ov004_02169b4c_9();
    titlePosition.y_4_ = 0x7000;
    if (func_020d2f88(textCursor, gNewlineText_ov004_02170704)) titlePosition.y_4_ = 0x2000;
    label->inline_ov004_02169b4c_8(&titlePosition);
#endif
    textCursor += strlen(textCursor) + 1;

    ClearMessageParams_02046380(messageWindow);
    unsigned char paramIndex = 0;
    unsigned char shownRecordMask = 0;
    struct Struct_ov004_02169b4c_3 battleRecords;
    GetBattleRecords_020ac4c0(&battleRecords);
    shownRecordMask |= 1;
    SetMessageNumber_020465c0(static_cast<MessageWindow_020465c0*>(messageWindow), paramIndex++, summary->battleVictoryCount_5_6_);
    if (func_0206dfb0((int)flagManager, flagManager + 0x8c, 0x1198)) {
        shownRecordMask |= 2;
        SetMessageNumber_020465c0(static_cast<MessageWindow_020465c0*>(messageWindow), paramIndex++, summary->alchemyCount_1_6_);
    }
    shownRecordMask |= 4;
    SetMessageNumber_020465c0(static_cast<MessageWindow_020465c0*>(messageWindow), paramIndex++, summary->accoladeCount_c_0_);
    if (battleRecords.completedQuestCount_b_0_) {
        shownRecordMask |= 8;
        SetMessageNumber_020465c0(static_cast<MessageWindow_020465c0*>(messageWindow), paramIndex++, summary->completedQuestCount_10_0_);
    }
    if (battleRecords.completedGrottoCount_d_6_) {
        shownRecordMask |= 0x10;
        SetMessageNumber_020465c0(static_cast<MessageWindow_020465c0*>(messageWindow), paramIndex++, summary->completedGrottoCount_d_2_);
    }
    if (func_0206dfb0((int)flagManager, flagManager + 0x8c, 0x1199)) {
        shownRecordMask |= 0x20;
        SetMessageNumber_020465c0(static_cast<MessageWindow_020465c0*>(messageWindow), paramIndex++, summary->canvassedGuestCount_11_1_);
    }

    unsigned char shownRecordCount = 0;
    int i;
    for (i = 0; i < 6; i++) {
        if (shownRecordMask & (1 << i)) {
            SetMessageNumberWidth_020465f0(static_cast<unsigned char*>(messageWindow), shownRecordCount, 5);
            SetMessageNumberAlignment_020465d8(static_cast<unsigned char*>(messageWindow), shownRecordCount, 1);
            strcpy(textCursor, static_cast<char*>(FindStringInList_02072a68(stringList, (short)(i + 0x28))));
            int labelOffset = shownRecordCount * 3;
            label = static_cast<Struct_ov004_02169b4c_7*>(FindMenuTextLabel_ov004_02168a6c(menu, labelOffset + 0x1f4));
            if (!label) continue;
            label->pText_20_ = textCursor;
            textCursor += strlen(textCursor) + 1;
#if defined(jpn)
            func_020474a8(messageWindow, 8, static_cast<char*>(FindStringInList_02072a68(stringList, (short)(shownRecordCount + 0x14))), textCursor);
#else
            func_02046608(messageWindow, 8, static_cast<char*>(FindStringInList_02072a68(stringList, (short)(shownRecordCount + 0x14))), textCursor, 0x100, 0, 0);
#endif
            label = static_cast<Struct_ov004_02169b4c_7*>(FindMenuTextLabel_ov004_02168a6c(menu, labelOffset + 0x1f5));
            if (!label) continue;
            label->pText_20_ = textCursor;
            textCursor += strlen(textCursor) + 1;
            int unitStringId;
            if (i == 5) {
                unitStringId = 0x30;
            } else if ((i == 2) | (i == 3)) {
                unitStringId = 0x2f;
            } else {
                unitStringId = 0x2e;
            }
            strcpy(textCursor, static_cast<char*>(FindStringInList_02072a68(stringList, unitStringId)));
            label = static_cast<Struct_ov004_02169b4c_7*>(FindMenuTextLabel_ov004_02168a6c(menu, labelOffset + 0x1f6));
            if (!label) continue;
            label->pText_20_ = textCursor;
            textCursor += strlen(textCursor) + 1;
            shownRecordCount++;
        }
    }
    for (int j = shownRecordCount; j < 6; j++) {
        int hiddenLabelOffset = j * 3;
        (static_cast<Struct_ov004_02169b4c_7*>(FindMenuTextLabel_ov004_02168a6c(menu, hiddenLabelOffset + 0x1f4)))->isHidden_c_3_ = 1;
        (static_cast<Struct_ov004_02169b4c_7*>(FindMenuTextLabel_ov004_02168a6c(menu, hiddenLabelOffset + 0x1f5)))->isHidden_c_3_ = 1;
        (static_cast<Struct_ov004_02169b4c_7*>(FindMenuTextLabel_ov004_02168a6c(menu, hiddenLabelOffset + 0x1f6)))->isHidden_c_3_ = 1;
    }

    ClearMessageParams_02046380(messageWindow);
    SetMessageNumber_020465c0(static_cast<MessageWindow_020465c0*>(messageWindow), 0, summary->defeatedMonsterListCompletion_9_6_);
    SetMessageNumberWidth_020465f0(static_cast<unsigned char*>(messageWindow), 0, 3);
    SetMessageNumberAlignment_020465d8(static_cast<unsigned char*>(messageWindow), 0, 1);
    SetMessageNumber_020465c0(static_cast<MessageWindow_020465c0*>(messageWindow), 1, summary->wardrobeCompletion_f_0_);
    SetMessageNumberWidth_020465f0(static_cast<unsigned char*>(messageWindow), 1, 3);
    SetMessageNumberAlignment_020465d8(static_cast<unsigned char*>(messageWindow), 1, 1);
    SetMessageNumber_020465c0(static_cast<MessageWindow_020465c0*>(messageWindow), 2, summary->itemListCompletion_a_5_);
    SetMessageNumberWidth_020465f0(static_cast<unsigned char*>(messageWindow), 2, 3);
    SetMessageNumberAlignment_020465d8(static_cast<unsigned char*>(messageWindow), 2, 1);
    SetMessageNumber_020465c0(static_cast<MessageWindow_020465c0*>(messageWindow), 3, summary->alchenomiconCompletion_12_7_);
    SetMessageNumberWidth_020465f0(static_cast<unsigned char*>(messageWindow), 3, 3);
    SetMessageNumberAlignment_020465d8(static_cast<unsigned char*>(messageWindow), 3, 1);

    int completionCount = (shownRecordMask & 2) ? 4 : 3;
    for (int k = 0; k < completionCount; k++) {
#if defined(jpn)
        func_020474a8(messageWindow, 8, static_cast<char*>(FindStringInList_02072a68(stringList, (short)(k + 0x1e))), textCursor);
#else
        func_02046608(messageWindow, 8, static_cast<char*>(FindStringInList_02072a68(stringList, (short)(k + 0x1e))), textCursor, 0x100, 0, 0);
#endif
        (static_cast<Struct_ov004_02169b4c_7*>(FindMenuTextLabel_ov004_02168a6c(menu, k * 2 + 6 + 0x200)))->pText_20_ = textCursor;
        textCursor += strlen(textCursor) + 1;
    }
    if (completionCount == 3) {
        (static_cast<Struct_ov004_02169b4c_7*>(FindMenuTextLabel_ov004_02168a6c(menu, 0x19c)))->isHidden_c_3_ = 1;
        (static_cast<Struct_ov004_02169b4c_7*>(FindMenuTextLabel_ov004_02168a6c(menu, 0x20c)))->isHidden_c_3_ = 1;
        (static_cast<Struct_ov004_02169b4c_7*>(FindMenuTextLabel_ov004_02168a6c(menu, 0x20d)))->isHidden_c_3_ = 1;
    }

#if defined(jpn)
    {
        void* window = func_ov004_02168fa4(menu, 0x18);
        if (window != 0) RedrawMenuWindow_ov023_021f809c(window, menu);
    }
    {
        void* window = func_ov004_02168fa4(menu, 0x19);
        if (window != 0) RedrawMenuWindow_ov023_021f809c(window, menu);
    }
    {
        void* window = func_ov004_02168fa4(menu, 0x1c);
        if (window != 0) RedrawMenuWindow_ov023_021f809c(window, menu);
    }
    {
        void* window = func_ov004_02168fa4(menu, 0x1a);
        if (window != 0) RedrawMenuWindow_ov023_021f809c(window, menu);
    }
    {
        void* window = func_ov004_02168fa4(menu, 0x1d);
        if (window != 0) RedrawMenuWindow_ov023_021f809c(window, menu);
    }
    {
        void* window = func_ov004_02168fa4(menu, 0x1b);
        if (window != 0) RedrawMenuWindow_ov023_021f809c(window, menu);
    }
#else
    func_ov023_021f6680(menu, 0x18);
    func_ov023_021f6680(menu, 0x19);
    func_ov023_021f6680(menu, 0x1c);
    func_ov023_021f6680(menu, 0x1a);
    func_ov023_021f6680(menu, 0x1d);
    func_ov023_021f6680(menu, 0x1b);
#endif
    return 0;
}
