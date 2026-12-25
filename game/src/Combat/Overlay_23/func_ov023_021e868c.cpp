#include <globaldefs.h>
#include <std_library_functions.h>
#include "GameState/GameState.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct MessageWindow_02021b84;
struct StringList_02072a68_2;
struct MessageWindow_020465c0;
struct LocalWireless_0202c1a4;
struct Struct_0201099c_3;

struct Struct_ov023_021e868c {
    unsigned int birthYear_0_0_ : 12;
    unsigned int birthMonth_1_4_ : 4;
    unsigned int birthDay_2_0_ : 5;
    unsigned int speechStyle_2_5_ : 4;
    unsigned int unknown_3_1_ : 1;
    unsigned int unknown_3_2_ : 1;
    unsigned int isSpeechStyleSet_3_3_ : 1;
    unsigned int isBirthDateSet_3_4_ : 1;
    unsigned int unknown_3_5_ : 1;
    unsigned int unknown_3_6_ : 1;
    unsigned int isAgeShown_3_7_ : 1;
    unsigned int unknown_4_0_ : 9;
    int locationId_5_1_ : 10;
    int titleId_6_3_ : 11;
    int unknown_7_6_ : 1;
    unsigned int unknown_7_7_ : 1;
};

struct Struct_ov023_021e868c_2 {
    char unknown_0_[0x3c];
    char name_3c_[1];
};

struct Struct_ov023_021e868c_3 {
    char unknown_0_[0x5d8];
    char* pText_5d8_;
    char unknown_5dc_[0x5f4 - 0x5dc];
    StringList_02072a68_2* pProfileStrings_5f4_;
#if defined(jpn)
    Struct_0201099c_3* pAccoladeNames_5f8_;
#endif
};

struct Struct_01ff91ac_27 {
    char unknown_0_[0x5400];
    Struct_ov023_021e868c unknown_5400_;
};

struct Struct_01ff91ac_28 {
#if defined(jpn)
    char unknown_0_[0x3c];
#else
    char unknown1_0_[0x29c];
#endif
    Struct_01ff91ac_27 unknown_29c_;
};

static inline Struct_ov023_021e868c* inline_ov003_02172e84(GameState* arg0)
{
    return &((Struct_01ff91ac_28*)arg0)->unknown_29c_.unknown_5400_;
}

extern "C" int GetMessageWindow_020421a0();
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" Struct_ov023_021e868c_2* func_02053c6c(unsigned char* arg0);
extern "C" int GetOwnProtagonistObjectIndex_0202c1a4(LocalWireless_0202c1a4* wireless);
extern "C" void AppendXPositionTag_02041a28(char* buffer, int x);
#if defined(jpn)
extern "C" int func_020420e8(char* arg0, int arg1);
#define func_02041a5c func_020420e8
#else
extern "C" int func_02041a5c(char* arg0, int arg1);
#endif
extern "C" void AppendPositionTag_02041a90(char* buffer, int x, int y);
extern "C" void AppendMenuEntry_02041b70(char* buffer, int entryIndex, const char* text);
#if defined(jpn)
extern "C" int func_02042638(char* arg0, int arg1, int arg2);
#define func_02041fac func_02042638
#else
extern "C" int func_02041fac(char* arg0, int arg1, int arg2);
#endif
extern "C" void AppendText_02042058(char* buffer, const char* text);
extern "C" const char* FindStringInList_02072a68(StringList_02072a68_2* stringList, int stringId);
extern "C" void SetMessageNumber_020465c0(MessageWindow_020465c0* window, int index, int number);
extern "C" void SetMessageNumberAlignment_020465d8(unsigned char* window, int index, unsigned char alignment);
extern "C" void SetMessageNumberWidth_020465f0(unsigned char* window, int index, unsigned char width);

extern "C" {
void* func_0202ae18();
#if defined(jpn)
void func_020474a8(MessageWindow_02021b84* arg0, unsigned char arg1, const char* arg2, char* arg3);
#else
int func_020420e8(const char* arg0, int arg1);
void func_02046608(MessageWindow_02021b84* arg0, int arg1, const char* arg2, char* arg3, int arg4, int arg5, int arg6);
#endif
}
#if defined(jpn)
#endif

// USA: BuildPlayerInfoPanelProfileText_ov023_021e868c
// JPN: func_ov023_021e85e0
extern "C" ARM void BuildPlayerInfoPanelProfileText_ov023_021e868c(Struct_ov023_021e868c_3* panel)
{
    GameState* gameState = GameState::GetInstance();
    MessageWindow_02021b84* messageWindow = (MessageWindow_02021b84*)GetMessageWindow_020421a0();
    void* wireless = func_0202ae18();
    Struct_ov023_021e868c_2* memberData = NULL;
    if (IsLocalWirelessOn_0202b7d8((int*)wireless) == 0)
    {
        void* firstMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, 0);
        if (firstMember != NULL)
            memberData = func_02053c6c((unsigned char*)firstMember);
    }
    else
    {
        void* ownProtagonist = GetPartyMemberBaseByIndex_0200ff1c(gameState, GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4*)wireless));
        if (ownProtagonist != NULL)
            memberData = func_02053c6c((unsigned char*)ownProtagonist);
    }
    if (memberData == NULL)
        return;
    Struct_ov023_021e868c* profile = inline_ov003_02172e84(gameState);
    char* text = panel->pText_5d8_;
    char formattedText[0x20] = {};
#if defined(jpn)
    AppendXPositionTag_02041a28(text, (0xd0 - (strlen(memberData->name_3c_) * 10 / 2)) / 2);
#else
    AppendXPositionTag_02041a28(text, (0xd0 - func_020420e8(memberData->name_3c_, 0)) >> 1);
#endif
    func_02041fac(text, (int)memberData->name_3c_, 0x10);
    const char* locationName = FindStringInList_02072a68(panel->pProfileStrings_5f4_, (short)(profile->locationId_5_1_ + 10000));
    AppendMenuEntry_02041b70(text, 0, FindStringInList_02072a68(panel->pProfileStrings_5f4_, 2));
    AppendText_02042058(text, FindStringInList_02072a68(panel->pProfileStrings_5f4_, 0x6c));
#if defined(jpn)
    int locationX = (0x6e - strlen(locationName) * 10 / 2) / 2 + 0x56;
    AppendXPositionTag_02041a28(text, locationX);
#else
    AppendXPositionTag_02041a28(text, ((0x6e - func_020420e8(locationName, 0)) >> 1) + 0x56);
#endif
    AppendText_02042058(text, locationName);
    AppendText_02042058(text, FindStringInList_02072a68(panel->pProfileStrings_5f4_, 0));
    AppendMenuEntry_02041b70(text, 1, FindStringInList_02072a68(panel->pProfileStrings_5f4_, 3));
    AppendXPositionTag_02041a28(text, 0x4c);
    AppendText_02042058(text, FindStringInList_02072a68(panel->pProfileStrings_5f4_, 0x6c));
    if (profile->isAgeShown_3_7_)
    {
        AppendXPositionTag_02041a28(text, 0x5a);
    }
    else
    {
        AppendPositionTag_02041a90(text, 0x6e, 0x34);
#if defined(jpn)
        func_020474a8(messageWindow, 10, FindStringInList_02072a68(panel->pProfileStrings_5f4_, 0x78), formattedText);
#else
        func_02046608(messageWindow, 10, FindStringInList_02072a68(panel->pProfileStrings_5f4_, 0x78), formattedText, 0x100, 0, 0);
#endif
        AppendText_02042058(text, formattedText);
        AppendPositionTag_02041a90(text, 0x5a, 0x28);
    }
    if (profile->isBirthDateSet_3_4_)
    {
        SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 0, profile->birthYear_0_0_);
        SetMessageNumberAlignment_020465d8((unsigned char*)messageWindow, 0, 1);
        SetMessageNumberWidth_020465f0((unsigned char*)messageWindow, 0, 4);
#if defined(jpn)
        const char* yearFormat = FindStringInList_02072a68(panel->pProfileStrings_5f4_, 0x64);
        func_020474a8(messageWindow, 10, yearFormat, formattedText);
#else
        func_02046608(messageWindow, 10, FindStringInList_02072a68(panel->pProfileStrings_5f4_, 0x64), formattedText, 0x100, 0, 0);
#endif
        AppendText_02042058(text, formattedText);
        memset(formattedText, 0, sizeof(formattedText));
        SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 0, profile->birthMonth_1_4_);
        SetMessageNumberAlignment_020465d8((unsigned char*)messageWindow, 0, 1);
        SetMessageNumberWidth_020465f0((unsigned char*)messageWindow, 0, 2);
#if defined(jpn)
        const char* monthFormat = FindStringInList_02072a68(panel->pProfileStrings_5f4_, 0x65);
        func_020474a8(messageWindow, 10, monthFormat, formattedText);
#else
        func_02046608(messageWindow, 10, FindStringInList_02072a68(panel->pProfileStrings_5f4_, 0x65), formattedText, 0x100, 0, 0);
#endif
        AppendText_02042058(text, formattedText);
        memset(formattedText, 0, sizeof(formattedText));
        SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 0, profile->birthDay_2_0_);
        SetMessageNumberAlignment_020465d8((unsigned char*)messageWindow, 0, 1);
        SetMessageNumberWidth_020465f0((unsigned char*)messageWindow, 0, 2);
#if defined(jpn)
        const char* dayFormat = FindStringInList_02072a68(panel->pProfileStrings_5f4_, 0x66);
        func_020474a8(messageWindow, 10, dayFormat, formattedText);
#else
        func_02046608(messageWindow, 10, FindStringInList_02072a68(panel->pProfileStrings_5f4_, 0x66), formattedText, 0x100, 0, 0);
#endif
        AppendText_02042058(text, formattedText);
        AppendText_02042058(text, FindStringInList_02072a68(panel->pProfileStrings_5f4_, 0));
    }
    else
    {
#if defined(jpn)
        func_020474a8(messageWindow, 10, FindStringInList_02072a68(panel->pProfileStrings_5f4_, 0x6e), formattedText);
#else
        func_02046608(messageWindow, 10, FindStringInList_02072a68(panel->pProfileStrings_5f4_, 0x6e), formattedText, 0x100, 0, 0);
#endif
        AppendText_02042058(text, formattedText);
        memset(formattedText, 0, sizeof(formattedText));
#if defined(jpn)
        func_020474a8(messageWindow, 10, FindStringInList_02072a68(panel->pProfileStrings_5f4_, 0x6f), formattedText);
#else
        func_02046608(messageWindow, 10, FindStringInList_02072a68(panel->pProfileStrings_5f4_, 0x6f), formattedText, 0x100, 0, 0);
#endif
        AppendText_02042058(text, formattedText);
        memset(formattedText, 0, sizeof(formattedText));
#if defined(jpn)
        func_020474a8(messageWindow, 10, FindStringInList_02072a68(panel->pProfileStrings_5f4_, 0x70), formattedText);
#else
        func_02046608(messageWindow, 10, FindStringInList_02072a68(panel->pProfileStrings_5f4_, 0x70), formattedText, 0x100, 0, 0);
#endif
        AppendText_02042058(text, formattedText);
        AppendText_02042058(text, FindStringInList_02072a68(panel->pProfileStrings_5f4_, 0));
    }
    int titleId = profile->titleId_6_3_;
#if defined(jpn)
    const char* titleName;
    if (titleId < 700)
        titleName = (const char*)((int)((StringList*)(panel->pAccoladeNames_5f8_))->GetString((short)titleId));
    else
        titleName = FindStringInList_02072a68(panel->pProfileStrings_5f4_, (short)(titleId + 20000));
#else
    short titleStringId = titleId + 20000;
    if (titleId < 700)
        titleStringId = titleId;
    const char* titleName = FindStringInList_02072a68(panel->pProfileStrings_5f4_, titleStringId);
#endif
    func_02041a5c(text, 0x42);
    AppendMenuEntry_02041b70(text, 2, FindStringInList_02072a68(panel->pProfileStrings_5f4_, 4));
    AppendXPositionTag_02041a28(text, 0x4c);
    AppendText_02042058(text, FindStringInList_02072a68(panel->pProfileStrings_5f4_, 0x6c));
#if defined(jpn)
    int titleX = (0x6e - strlen(titleName) * 10 / 2) / 2 + 0x56;
    AppendXPositionTag_02041a28(text, titleX);
#else
    AppendXPositionTag_02041a28(text, ((0x6e - func_020420e8(titleName, 0)) >> 1) + 0x56);
#endif
    AppendText_02042058(text, titleName);
    AppendText_02042058(text, FindStringInList_02072a68(panel->pProfileStrings_5f4_, 0));
#if defined(jpn)
    const char* speechStyleName;
    if (profile->isSpeechStyleSet_3_3_)
        speechStyleName = FindStringInList_02072a68(panel->pProfileStrings_5f4_, (short)(profile->speechStyle_2_5_ + 30000));
    else
        speechStyleName = FindStringInList_02072a68(panel->pProfileStrings_5f4_, 0x6d);
#else
    short speechStyleStringId = 0x6d;
    if (profile->isSpeechStyleSet_3_3_)
        speechStyleStringId = profile->speechStyle_2_5_ + 30000;
    const char* speechStyleName = FindStringInList_02072a68(panel->pProfileStrings_5f4_, speechStyleStringId);
#endif
    AppendMenuEntry_02041b70(text, 3, FindStringInList_02072a68(panel->pProfileStrings_5f4_, 5));
    AppendXPositionTag_02041a28(text, 0x4c);
    AppendText_02042058(text, FindStringInList_02072a68(panel->pProfileStrings_5f4_, 0x6c));
#if defined(jpn)
    int speechStyleX = (0x6e - strlen(speechStyleName) * 10 / 2) / 2 + 0x56;
    AppendXPositionTag_02041a28(text, speechStyleX);
#else
    AppendXPositionTag_02041a28(text, ((0x6e - func_020420e8(speechStyleName, 0)) >> 1) + 0x56);
#endif
    AppendText_02042058(text, speechStyleName);
}

#if defined(jpn)
#undef func_02041a5c
#undef func_02041fac
#endif
