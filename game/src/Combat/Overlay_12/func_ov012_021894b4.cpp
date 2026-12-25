#include <globaldefs.h>
#include "GameState/GameState.h"
#include "std_library_functions.h"

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

struct StringList_02072a68_2;

struct Struct_ov012_021894b4
{
    unsigned int birthYear_0_0_ : 12;
    unsigned int birthMonth_1_4_ : 4;
    unsigned int birthDay_2_0_ : 5;
    unsigned int speechStyle_2_5_ : 4;
    unsigned int unknown_3_1_ : 1;
    unsigned int unknown_3_2_ : 1;
    unsigned int isSpeechStyleSet_3_3_ : 1;
    unsigned int unknown_3_4_ : 1;
    unsigned int unknown_3_5_ : 1;
    unsigned int unknown_3_6_ : 1;
    unsigned int isAgeShown_3_7_ : 1;
    unsigned int unknown_4_0_ : 9;
    int unknown_5_1_ : 10;
    int unknown_6_3_ : 11;
    int unknown_7_6_ : 1;
    unsigned int unknown_7_7_ : 1;
    char greeting_8_[0x74];
};

struct Struct_01ff8b48_12
{
#if defined(jpn)
    char unknown_0_[0x543c];
#else
    char unknown_0_[0x569c];
#endif
    Struct_ov012_021894b4 unknown_569c_;
};

struct Struct_ov012_021894b4_2
{
#if defined(jpn)
    char unknown_0_[0x1314];
    char stringList_133c_[0x1340 - 0x1314];
#else
    char unknown_0_[0x133c];
    char stringList_133c_[0x1370 - 0x133c];
#endif
    unsigned char step_1370_;
    unsigned char activeWindowId_1371_;
    char unknown_1372_[0x1378 - 0x1372];
    const char* pNewline_1378_;
#if defined(jpn)
    char unknown_137c_[0x1428 - 0x134c];
#else
    char unknown_137c_[0x13d0 - 0x137c];
#endif
    char* pInputText_13d0_;
    unsigned int cursorIndex_13d4_;
    char unknown_13d8_[0x1400 - 0x13d8];
    char titleText_1400_[0x40];
    char locationText_1440_[0x40];
};

#if defined(jpn)
#define func_02041fac func_02042638
#endif

extern "C" void AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" void AppendCursorTag_02041ea4(char* buffer, int entryIndex);
extern "C" const char* FindStringInList_02072a68(StringList_02072a68_2* stringList, int stringId);
extern "C" void AppendXPositionTag_02041a28(char* buffer, int x);
extern "C" void func_02041fac(char* arg0, int arg1, int arg2);
extern "C" void AppendYOffsetTag_02041b00(char* buffer, int yOffset);
extern "C" void AppendMenuEntry_02041b70(char* buffer, int entryIndex, const char* text);
extern "C" void AppendText_02042058(char* buffer, const char* text);
extern "C" void AppendOffsetTag_02041b34(char* buffer, int xOffset, int yOffset);
extern "C" void AppendHorizontalLineSegmentTag_02041cf4(char* buffer, int colorIndex, int left, int right, int y);
extern "C" void AppendVerticalLineSegmentTag_02041d48(char* buffer, int colorIndex, int x, int top, int bottom);
extern "C" void* GetMessageWindow_020421a0();
extern "C" void __clear(void* arg0, unsigned long arg1);
extern "C" void AppendPositionTag_02041a90(char* buffer, int x, int y);
extern "C" void AppendTextColorTag_02041e70(char* buffer, int colorIndex);
#if defined(jpn)
extern "C" int func_02042798(const char* arg0, int arg1, int arg2);
extern "C" void SetMessageNumber_020465c0(void* window, int index, int number);
extern "C" void SetMessageNumberAlignment_020465d8(void* window, int index, int alignment);
extern "C" void SetMessageNumberWidth_020465f0(void* window, int index, int width);
extern "C" void func_020474a8(void* arg0, int arg1, const char* arg2, char* arg3);
#else
extern "C" int func_020420e8(const char* arg0, int arg1);
extern "C" int func_020d2ff0(const char* arg0);
extern "C" void CopyCapitalizedText_0206819c(const char* text, char* outText, int font);

extern "C" const short data_ov012_0218af92[];
extern "C" const char gProfileBirthdayFormat_ov012_0218b305[];
#endif

static inline Struct_ov012_021894b4* inline_ov012_021894b4(GameState* arg0)
{
    return &((Struct_01ff8b48_12*)arg0)->unknown_569c_;
}

// USA: BuildProfileSettingsText_ov012_021894b4
extern "C" ARM void BuildProfileSettingsText_ov012_021894b4(Struct_ov012_021894b4_2* profileMenu, char* buffer, int hasFrame)
{
    if (buffer == 0)
        return;

    int cursorIndex = profileMenu->cursorIndex_13d4_;
    if (hasFrame)
        AppendFrameTag_02041c08(buffer, cursorIndex, 8, 5, 5, 5);
    AppendCursorTag_02041ea4(buffer, cursorIndex);
#if defined(jpn)
    AppendXPositionTag_02041a28(buffer, 0x3e);
    const char* heading = FindStringInList_02072a68((StringList_02072a68_2*)profileMenu->stringList_133c_, 1);
#else
    const char* heading = FindStringInList_02072a68((StringList_02072a68_2*)profileMenu->stringList_133c_, 1);
    AppendXPositionTag_02041a28(buffer, (0xe0 - func_020420e8(heading, 0)) >> 1);
#endif
    func_02041fac(buffer, (int)heading, 0x10);
    AppendYOffsetTag_02041b00(buffer, 3);
    AppendMenuEntry_02041b70(buffer, 0, FindStringInList_02072a68((StringList_02072a68_2*)profileMenu->stringList_133c_, 2));
#if defined(jpn)
    AppendText_02042058(buffer, profileMenu->pNewline_1378_);
    const char* label = FindStringInList_02072a68((StringList_02072a68_2*)profileMenu->stringList_133c_, 3);
    AppendMenuEntry_02041b70(buffer, 1, label);
    AppendText_02042058(buffer, profileMenu->pNewline_1378_);
    label = FindStringInList_02072a68((StringList_02072a68_2*)profileMenu->stringList_133c_, 4);
    AppendMenuEntry_02041b70(buffer, 2, label);
    AppendText_02042058(buffer, profileMenu->pNewline_1378_);
    label = FindStringInList_02072a68((StringList_02072a68_2*)profileMenu->stringList_133c_, 5);
    AppendMenuEntry_02041b70(buffer, 3, label);
    AppendText_02042058(buffer, profileMenu->pNewline_1378_);
    label = FindStringInList_02072a68((StringList_02072a68_2*)profileMenu->stringList_133c_, 6);
    AppendMenuEntry_02041b70(buffer, 4, label);
    AppendText_02042058(buffer, profileMenu->pNewline_1378_);
    AppendOffsetTag_02041b34(buffer, 3, 3);
    label = FindStringInList_02072a68((StringList_02072a68_2*)profileMenu->stringList_133c_, 0xc);
    AppendMenuEntry_02041b70(buffer, 5, label);
#else
    int i;
    const short* labelStringIds = data_ov012_0218af92;
    for (i = 1;; i++, labelStringIds++)
    {
        short labelStringId = *labelStringIds;
        if (labelStringId < 0)
            break;
        AppendText_02042058(buffer, profileMenu->pNewline_1378_);
        if (i == 5)
            AppendOffsetTag_02041b34(buffer, 3, 3);
        AppendMenuEntry_02041b70(buffer, i, FindStringInList_02072a68((StringList_02072a68_2*)profileMenu->stringList_133c_, labelStringId));
    }
#endif
    AppendHorizontalLineSegmentTag_02041cf4(buffer, 0x7fff, 2, 0xdd, 0x66);
    AppendVerticalLineSegmentTag_02041d48(buffer, 0x7fff, 0x58, 0x10, 0x66);

    GameState* gameState = GameState::GetInstance();
    Struct_ov012_021894b4* profile = inline_ov012_021894b4(gameState);
#if defined(jpn)
    void* messageWindow = GetMessageWindow_020421a0();
    char numberText[0x20];
    __clear(numberText, sizeof(numberText));
    char* locationText = profileMenu->locationText_1440_;
    AppendPositionTag_02041a90(buffer, func_02042798(locationText, 0x88, 0xa) + 0x58, 0x16);
    AppendText_02042058(buffer, locationText);

    AppendPositionTag_02041a90(buffer, 0x62, 0x26);
    if (inline_ov012_021894b4(gameState)->isAgeShown_3_7_)
    {
        SetMessageNumber_020465c0(messageWindow, 0, inline_ov012_021894b4(gameState)->birthYear_0_0_);
        SetMessageNumberAlignment_020465d8(messageWindow, 0, 1);
        SetMessageNumberWidth_020465f0(messageWindow, 0, 4);
        func_020474a8(messageWindow, 0xa, FindStringInList_02072a68((StringList_02072a68_2*)profileMenu->stringList_133c_, 0x64), numberText);
    }
    else
    {
        AppendText_02042058(buffer, FindStringInList_02072a68((StringList_02072a68_2*)profileMenu->stringList_133c_, 0x78));
    }
    AppendText_02042058(buffer, numberText);

    memset(numberText, 0, sizeof(numberText));
    SetMessageNumber_020465c0(messageWindow, 0, profile->birthMonth_1_4_);
    SetMessageNumberAlignment_020465d8(messageWindow, 0, 1);
    SetMessageNumberWidth_020465f0(messageWindow, 0, 2);
    func_020474a8(messageWindow, 0xa, FindStringInList_02072a68((StringList_02072a68_2*)profileMenu->stringList_133c_, 0x65), numberText);
    AppendText_02042058(buffer, numberText);

    memset(numberText, 0, sizeof(numberText));
    SetMessageNumber_020465c0(messageWindow, 0, profile->birthDay_2_0_);
    SetMessageNumberAlignment_020465d8(messageWindow, 0, 1);
    SetMessageNumberWidth_020465f0(messageWindow, 0, 2);
    func_020474a8(messageWindow, 0xa, FindStringInList_02072a68((StringList_02072a68_2*)profileMenu->stringList_133c_, 0x66), numberText);
    AppendText_02042058(buffer, numberText);

    AppendPositionTag_02041a90(buffer, func_02042798(profileMenu->titleText_1400_, 0x88, 0xa) + 0x58, 0x36);
    AppendText_02042058(buffer, profileMenu->titleText_1400_);

    const char* speechStyleName;
    if (profile->isSpeechStyleSet_3_3_)
        speechStyleName = FindStringInList_02072a68((StringList_02072a68_2*)profileMenu->stringList_133c_, (short)(profile->speechStyle_2_5_ + 30000));
    else
        speechStyleName = FindStringInList_02072a68((StringList_02072a68_2*)profileMenu->stringList_133c_, 0x6d);
    AppendPositionTag_02041a90(buffer, func_02042798(speechStyleName, 0x88, 0xa) + 0x58, 0x46);
    AppendText_02042058(buffer, speechStyleName);

    const char* emptyGreetingText = FindStringInList_02072a68((StringList_02072a68_2*)profileMenu->stringList_133c_, 0x71);
#else
    GetMessageWindow_020421a0();
    char numberText[0x20];
    __clear(numberText, sizeof(numberText));
    AppendPositionTag_02041a90(buffer, ((0x88 - func_020420e8(profileMenu->locationText_1440_, 0)) >> 1) + 0x58, 0x16);
    AppendText_02042058(buffer, profileMenu->locationText_1440_);

    char birthdayText[0x100];
    __clear(birthdayText, sizeof(birthdayText));
    const char* monthName = FindStringInList_02072a68((StringList_02072a68_2*)profileMenu->stringList_133c_, (short)(inline_ov012_021894b4(gameState)->birthMonth_1_4_ + 0x13));
    int birthdayWidth;
    if (inline_ov012_021894b4(gameState)->isAgeShown_3_7_)
    {
        sprintf(birthdayText, gProfileBirthdayFormat_ov012_0218b305, profile->birthDay_2_0_, monthName, inline_ov012_021894b4(gameState)->birthYear_0_0_);
        birthdayWidth = func_020420e8(birthdayText, 0);
    }
    else
    {
        const char* hiddenBirthdayText = FindStringInList_02072a68((StringList_02072a68_2*)profileMenu->stringList_133c_, 0x78);
        int hiddenBirthdayLength = func_020d2ff0(hiddenBirthdayText);
        char untaggedText[0x40];
        __clear(untaggedText, sizeof(untaggedText));
        memcpy(untaggedText, hiddenBirthdayText + 8, hiddenBirthdayLength - 0x11);
        birthdayWidth = func_020420e8(untaggedText, 0);
        sprintf(birthdayText, hiddenBirthdayText);
    }
    AppendPositionTag_02041a90(buffer, ((0x88 - birthdayWidth) >> 1) + 0x58, 0x26);
    AppendText_02042058(buffer, birthdayText);

    char capitalizedTitle[0x80];
    __clear(capitalizedTitle, sizeof(capitalizedTitle));
    CopyCapitalizedText_0206819c(profileMenu->titleText_1400_, capitalizedTitle, 0);
    AppendPositionTag_02041a90(buffer, ((0x88 - func_020420e8(capitalizedTitle, 0)) >> 1) + 0x58, 0x36);
    AppendText_02042058(buffer, capitalizedTitle);

    short speechStyleStringId = 0x6d;
    unsigned int isSpeechStyleSet = profile->isSpeechStyleSet_3_3_;
    if (isSpeechStyleSet)
        speechStyleStringId = profile->speechStyle_2_5_ + 30000;
    const char* speechStyleName = FindStringInList_02072a68((StringList_02072a68_2*)profileMenu->stringList_133c_, speechStyleStringId);
    AppendPositionTag_02041a90(buffer, ((0x88 - func_020420e8(speechStyleName, 0)) >> 1) + 0x58, 0x46);
    AppendText_02042058(buffer, speechStyleName);
#endif

    char* greeting = (char*)profile->greeting_8_;
    int isGreetingEmpty = 0;
    if (profileMenu->activeWindowId_1371_ == 14 && profileMenu->step_1370_ >= 1 && profileMenu->step_1370_ <= 4)
        greeting = profileMenu->pInputText_13d0_;
    const char* greetingStatus;
#if defined(jpn)
    if (greeting[0] == emptyGreetingText[0] && greeting[1] == emptyGreetingText[1])
#else
    if (*greeting == 0)
#endif
    {
        greetingStatus = FindStringInList_02072a68((StringList_02072a68_2*)profileMenu->stringList_133c_, 0x12);
        isGreetingEmpty = 1;
    }
    else
    {
        greetingStatus = FindStringInList_02072a68((StringList_02072a68_2*)profileMenu->stringList_133c_, 0x13);
    }
#if defined(jpn)
    AppendPositionTag_02041a90(buffer, func_02042798(greetingStatus, 0x88, 0xa) + 0x58, 0x56);
#else
    AppendPositionTag_02041a90(buffer, ((0x88 - func_020420e8(greetingStatus, 0)) >> 1) + 0x58, 0x56);
#endif
    if (isGreetingEmpty)
        AppendTextColorTag_02041e70(buffer, 3);
    AppendText_02042058(buffer, greetingStatus);
}
