
#include <globaldefs.h>

struct MenuCursor_0205c508;
struct StringList_02072a68_2;

struct Struct_ov012_02189dfc
{
    int unknown_0_;
    int pageCount_4_;
    int unknown_8_[6];
};

struct Struct_01ff91ac_15
{
    char unknown_0_[0x54];
    Struct_ov012_02189dfc unknown_54_;
    char unknown_74_[0x133c - 0xac - 0x74];

    Struct_ov012_02189dfc* inline_ov012_02189dfc() { return &unknown_54_; }
};

struct Struct_ov012_02189dfc_2
{
    char unknown_0_[0xac];
    Struct_01ff91ac_15 windowManager_ac_;
    char unknown_133c_[0x1378 - 0x133c];
    const char* pNewline_1378_;
    char unknown_137c_[0x13c0 - 0x137c];
    signed char* unknown_13c0_;
    unsigned short unknown_13c4_0_ : 5;
    unsigned short unknown_13c4_5_ : 11;
    char unknown_13c6_[0x13d8 - 0x13c6];
    int unknown_13d8_[6];

    Struct_01ff91ac_15* inline_ov012_02189dfc_2() { return &windowManager_ac_; }
};

extern "C" void AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" void AppendCursorTag_02041ea4(char* buffer, int entryIndex);
extern "C" void* GetMessageWindow_020421a0();
extern "C" void GetMenuCursorPageRange_0205c508(MenuCursor_0205c508* cursor, int* outPageStartIndex, int* outPageEndIndex);
extern "C" void AppendText_02042058(char* buffer, const char* text);
extern "C" const char* FindStringInList_02072a68(StringList_02072a68_2* stringList, int stringId);
extern "C" void AppendMenuEntry_02041b70(char* buffer, int entryIndex, const char* text);
extern "C" void AppendPositionTag_02041a90(char* buffer, int x, int y);
extern "C" void SetProfileWindowPageNumber_ov012_021842a0(Struct_ov012_02189dfc_2* profileMenu, int windowId, int page, int pageCount);

extern "C" const char gSpaceText_ov012_0218b310[];

// USA: func_ov012_02189dfc
extern "C" ARM void func_ov012_02189dfc(Struct_ov012_02189dfc_2* arg0, char* arg1, int arg2)
{
    if (arg1 == 0)
        return;

    int var9 = arg0->unknown_13d8_[3] % 9;
    if (arg2)
        AppendFrameTag_02041c08(arg1, var9, 8, 5, 5, 5);
    AppendCursorTag_02041ea4(arg1, var9);
    GetMessageWindow_020421a0();
    int var10;
    Struct_ov012_02189dfc* var11 = arg0->inline_ov012_02189dfc_2()->inline_ov012_02189dfc();
    int var12 = var11->unknown_8_[3];
    int var13 = var11->pageCount_4_;
    int var14;
    int var15;
    GetMenuCursorPageRange_0205c508((MenuCursor_0205c508*)var11, &var14, &var15);
    for (var10 = var14; var10 < var15; var10++)
    {
        if (var10 != var14)
            AppendText_02042058(arg1, arg0->pNewline_1378_);
        AppendMenuEntry_02041b70(arg1, var10 % 9, FindStringInList_02072a68((StringList_02072a68_2*)arg0->unknown_133c_, (short)(arg0->unknown_13c0_[var10] + 10000)));
    }
    if (arg0->unknown_13c4_0_ > 9)
    {
        SetProfileWindowPageNumber_ov012_021842a0(arg0, 5, var12, var13);
        AppendPositionTag_02041a90(arg1, 0x2a, 0x94);
        AppendText_02042058(arg1, gSpaceText_ov012_0218b310);
    }
}

