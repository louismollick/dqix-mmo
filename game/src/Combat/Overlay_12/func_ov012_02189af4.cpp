
#include <globaldefs.h>

struct MenuCursor_0205c508;
struct StringList_02072a68_2;

struct Struct_ov012_02189af4_3
{
    int unknown_0_;
    int pageCount_4_;
    int unknown_8_[6];
};

struct Struct_01ff91ac_14
{
    char unknown_0_[0x54];
    Struct_ov012_02189af4_3 unknown_54_;
    char unknown_74_[0x1290 - 0x74];

    Struct_ov012_02189af4_3* inline_ov012_02189af4() { return &unknown_54_; }
};

struct Struct_ov012_02189af4_4
{
    char unknown_0_[0xac];
    Struct_01ff91ac_14 windowManager_ac_;
    char unknown_133c_[0x1378 - 0x133c];
    const char* pNewline_1378_;
    char unknown_137c_[0x13d8 - 0x137c];
    int cursorIndices_13d8_[6];

    Struct_01ff91ac_14* inline_ov012_02189af4_2() { return &windowManager_ac_; }
};

extern "C" void AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" void AppendCursorTag_02041ea4(char* buffer, int entryIndex);
extern "C" void* GetMessageWindow_020421a0();
extern "C" void GetMenuCursorPageRange_0205c508(MenuCursor_0205c508* cursor, int* outPageStartIndex, int* outPageEndIndex);
extern "C" void AppendText_02042058(char* buffer, const char* text);
extern "C" const char* FindStringInList_02072a68(StringList_02072a68_2* stringList, int stringId);
extern "C" void AppendMenuEntry_02041b70(char* buffer, int entryIndex, const char* text);
extern "C" void AppendXPositionTag_02041a28(char* buffer, int x);
extern "C" void SetProfileWindowPageNumber_ov012_021842a0(Struct_ov012_02189af4_4* profileMenu, int windowId, int page, int pageCount);

// USA: func_ov012_02189af4
extern "C" ARM void func_ov012_02189af4(Struct_ov012_02189af4_4* arg0, char* arg1, int arg2)
{
    if (arg1 == 0)
        return;

    int var10 = arg0->cursorIndices_13d8_[1] & 0xf;
    if (arg2)
        AppendFrameTag_02041c08(arg1, var10, 8, 5, 5, 5);
    AppendCursorTag_02041ea4(arg1, var10);
    GetMessageWindow_020421a0();
    Struct_ov012_02189af4_3* var11 = arg0->inline_ov012_02189af4_2()->inline_ov012_02189af4();
    int var12 = var11->unknown_8_[3];
    int var13 = var11->pageCount_4_;
    int var14;
    int var15;
    GetMenuCursorPageRange_0205c508((MenuCursor_0205c508*)var11, &var14, &var15);
    int var16 = var14 + (var15 + 1 - var14) / 2;
    for (int var17 = var14; var17 < var16; var17++)
    {
        if (var17 != var14)
            AppendText_02042058(arg1, arg0->pNewline_1378_);
        AppendMenuEntry_02041b70(arg1, var17 & 0xf, FindStringInList_02072a68((StringList_02072a68_2*)arg0->unknown_133c_, (short)(var17 + 0x2846)));
        int var18 = var17 + (var15 + 1 - var14) / 2;
        if (var18 < 0xc0)
        {
            AppendXPositionTag_02041a28(arg1, 0x56);
            AppendMenuEntry_02041b70(arg1, var18 & 0xf, FindStringInList_02072a68((StringList_02072a68_2*)arg0->unknown_133c_, (short)(var18 + 0x2846)));
        }
    }
    SetProfileWindowPageNumber_ov012_021842a0(arg0, 3, var12, var13);
}

