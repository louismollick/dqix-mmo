#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#include <globaldefs.h>
#include "GameState/GameState.h"

struct StringList_02072a68_2;
struct MenuCursor_0205c508;
struct MessageWindow_020465c0;
struct Struct_ov012_02189af4 {
    int unknown_0_;
    int pageCount_4_;
    int unknown_8_;
    int unknown_c_;
    int unknown_10_;
    int page_14_;
};

struct Struct_ov012_02189af4_2 {
    unsigned char unknown_0_[0x54];
    Struct_ov012_02189af4 unknown_54_;
    Struct_ov012_02189af4* inline_ov012_02189af4_3() { return &unknown_54_; }
};

extern "C" void AppendFrameTag_02041c08(char*, int, int, int, int, int);
extern "C" int AppendCursorTag_02041ea4(char*, int);
extern "C" void* GetMessageWindow_020421a0();
extern "C" void GetMenuCursorPageRange_0205c508(MenuCursor_0205c508*, int*, int*);
extern "C" int AppendText_02042058(char*, const char*);
extern "C" const char* FindStringInList_02072a68(StringList_02072a68_2*, int);
extern "C" int AppendMenuEntry_02041b70(char*, int, const char*);
extern "C" int AppendXPositionTag_02041a28(char*, int);
extern "C" void ClearMessageParams_02046380(void*);
extern "C" void SetMessageNumber_020465c0(MessageWindow_020465c0*, int, int);
extern "C" void SetMessageNumberWidth_020465f0(unsigned char*, int, unsigned char);
extern "C" void SetMessageNumberAlignment_020465d8(unsigned char*, int, unsigned char);
extern "C" void AppendFontSizeTag_02041d9c(char*, int);
extern "C" void func_0202ae18();

extern "C" ARM void BuildProfileOccupationText_ov012_0218a5f0(char* profileMenu, char* buffer, int hasFrame) {
    if (!buffer) return;
    int cursorEntryIndex = *(int*)(profileMenu + 0x1444) % 10;
    if (hasFrame)
        AppendFrameTag_02041c08(buffer, cursorEntryIndex, 8, 5, 5, 5);
    AppendCursorTag_02041ea4(buffer, cursorEntryIndex);
    void* messageWindow = GetMessageWindow_020421a0();
    int i;
    Struct_ov012_02189af4* cursor = ((Struct_ov012_02189af4_2*)(profileMenu + 0x90))->inline_ov012_02189af4_3();
    int page = cursor->page_14_;
    int pageCount = cursor->pageCount_4_;
    int pageStartIndex, pageEndIndex;
    GetMenuCursorPageRange_0205c508((MenuCursor_0205c508*)cursor, &pageStartIndex, &pageEndIndex);
    func_0202ae18();
    GameState::GetInstance();
    for (i = pageStartIndex; i < pageEndIndex; ++i) {
        if (i != pageStartIndex)
            AppendText_02042058(buffer, *(const char**)(profileMenu + 0x1348));
        if (i == 0) {
            const char* currentVocationLabel = FindStringInList_02072a68((StringList_02072a68_2*)(profileMenu + 0x1314), 0x50dc);
            AppendMenuEntry_02041b70(buffer, i % 10, currentVocationLabel);
        } else {
            const char* occupationName = FindStringInList_02072a68((StringList_02072a68_2*)(profileMenu + 0x1314), (short)(0x5140 + i - 1));
            AppendMenuEntry_02041b70(buffer, i % 10, occupationName);
        }
    }
    ClearMessageParams_02046380(messageWindow);
    SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 0, page + 1);
    SetMessageNumber_020465c0((MessageWindow_020465c0*)messageWindow, 1, pageCount);
    SetMessageNumberWidth_020465f0((unsigned char*)messageWindow, 0, 2);
    SetMessageNumberWidth_020465f0((unsigned char*)messageWindow, 1, 2);
    SetMessageNumberAlignment_020465d8((unsigned char*)messageWindow, 0, 1);
    SetMessageNumberAlignment_020465d8((unsigned char*)messageWindow, 1, 0);
    AppendFontSizeTag_02041d9c(buffer, 8);
    AppendText_02042058(buffer, FindStringInList_02072a68((StringList_02072a68_2*)(profileMenu + 0x1314), 0x6b));
}

#else
#include <globaldefs.h>
#include "GameState/GameState.h"

struct MenuCursor_0205c508;
struct StringList_02072a68_2;

struct Struct_ov012_0218a5f0
{
    int unknown_0_;
    int pageCount_4_;
    int unknown_8_[6];
};

struct Struct_01ff91ac_16
{
    char unknown_0_[0x54];
    Struct_ov012_0218a5f0 unknown_54_;
    char unknown_74_[0x1290 - 0x74];

    Struct_ov012_0218a5f0* inline_ov012_0218a5f0() { return &unknown_54_; }
};

struct Struct_ov012_0218a5f0_2
{
    char unknown_0_[0x49c];
    unsigned char gender_49c_0_ : 1;
};

struct Struct_ov012_0218a5f0_3
{
    char unknown_0_[0x150];
    Struct_ov012_0218a5f0_2* pPartyMemberData_150_;
};

struct Struct_ov012_0218a5f0_4
{
    char unknown_0_[0xac];
    Struct_01ff91ac_16 windowManager_ac_;
    char stringList_133c_[0x1378 - 0x133c];
    const char* pNewline_1378_;
    char unknown_137c_[0x13d8 - 0x137c];
    int cursorIndices_13d8_[6];

    Struct_01ff91ac_16* inline_ov012_0218a5f0_2() { return &windowManager_ac_; }
};

extern "C" void AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" void AppendCursorTag_02041ea4(char* buffer, int entryIndex);
extern "C" void* GetMessageWindow_020421a0();
extern "C" void GetMenuCursorPageRange_0205c508(MenuCursor_0205c508* cursor, int* outPageStartIndex, int* outPageEndIndex);
extern "C" void func_0202ae18();
extern "C" void AppendText_02042058(char* buffer, const char* text);
extern "C" const char* FindStringInList_02072a68(StringList_02072a68_2* stringList, int stringId);
extern "C" void AppendMenuEntry_02041b70(char* buffer, int entryIndex, const char* text);
extern "C" void __clear(void* arg0, unsigned long arg1);
extern "C" void CopyCapitalizedText_0206819c(const char* text, char* outText, int font);
extern "C" void SetProfileWindowPageNumber_ov012_021842a0(Struct_ov012_0218a5f0_4* profileMenu, int windowId, int page, int pageCount);

// USA: BuildProfileOccupationText_ov012_0218a5f0
extern "C" ARM void BuildProfileOccupationText_ov012_0218a5f0(Struct_ov012_0218a5f0_4* profileMenu, char* buffer, int hasFrame)
{
    if (buffer == 0)
        return;

    int cursorEntryIndex = profileMenu->cursorIndices_13d8_[5] % 10;
    if (hasFrame)
        AppendFrameTag_02041c08(buffer, cursorEntryIndex, 8, 5, 5, 5);
    AppendCursorTag_02041ea4(buffer, cursorEntryIndex);
    GetMessageWindow_020421a0();
    Struct_ov012_0218a5f0_3* protagonist;
    int i;
    Struct_ov012_0218a5f0* cursor = profileMenu->inline_ov012_0218a5f0_2()->inline_ov012_0218a5f0();
    int page = cursor->unknown_8_[3];
    int pageCount = cursor->pageCount_4_;
    int pageStartIndex;
    int pageEndIndex;
    GetMenuCursorPageRange_0205c508((MenuCursor_0205c508*)cursor, &pageStartIndex, &pageEndIndex);
    func_0202ae18();
    protagonist = (Struct_ov012_0218a5f0_3*)GameState::GetInstance()->GetProtagonist();
    int defaultLabelStringId = 0x50dc;
    for (i = pageStartIndex; i < pageEndIndex; i++)
    {
        if (i != pageStartIndex)
            AppendText_02042058(buffer, profileMenu->pNewline_1378_);
        if (i == 0)
        {
            int labelStringId = defaultLabelStringId;
            if (protagonist->pPartyMemberData_150_->gender_49c_0_ == 1)
                labelStringId = 0x510e;
            const char* currentVocationLabel = FindStringInList_02072a68((StringList_02072a68_2*)profileMenu->stringList_133c_, (short)labelStringId);
            AppendMenuEntry_02041b70(buffer, i % 10, currentVocationLabel);
        }
        else
        {
            int occupationTitleBaseId = 0x5140;
            if (protagonist->pPartyMemberData_150_->gender_49c_0_ == 1)
                occupationTitleBaseId = 0x51a4;
            const char* occupationName = FindStringInList_02072a68((StringList_02072a68_2*)profileMenu->stringList_133c_, (short)(occupationTitleBaseId + i - 1));
            char capitalizedName[0x80];
            __clear(capitalizedName, sizeof(capitalizedName));
            CopyCapitalizedText_0206819c(occupationName, capitalizedName, 0);
            AppendMenuEntry_02041b70(buffer, i % 10, capitalizedName);
        }
    }
    SetProfileWindowPageNumber_ov012_021842a0(profileMenu, 11, page, pageCount);
}

#endif
