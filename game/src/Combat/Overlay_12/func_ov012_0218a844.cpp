#define LOW_REGION(j, u) (u)
#include <globaldefs.h>
#include "Resource/StringList.h"

struct MenuCursor_0205c508;
struct Struct_0201099c_3;

struct Struct_ov012_0218a844
{
    int unknown_0_;
    int pageCount_4_;
    int unknown_8_[6];
};

struct Struct_0201099c_22
{
    char unknown_0_[0x54];
    Struct_ov012_0218a844 unknown_54_;
    char unknown_74_[LOW_REGION(0x128c, 0x1298) - 0x74];

    Struct_ov012_0218a844* inline_ov012_0218a844() { return &unknown_54_; }
};

struct Struct_ov012_0218a844_2
{
    char unknown_0_[LOW_REGION(0x90, 0xac)];
    Struct_0201099c_22 windowManager_ac_;
    char unknown_1344_[LOW_REGION(0x1348, 0x1378) - LOW_REGION(0x131c, 0x1344)];
    const char* pNewline_1378_;
    char unknown_137c_[LOW_REGION(0x1420, 0x13c8) - LOW_REGION(0x134c, 0x137c)];
    short* unknown_13c8_;
    char unknown_13cc_[LOW_REGION(0x1448, 0x13f0) - LOW_REGION(0x1424, 0x13cc)];
    int unknown_13f0_;

    Struct_0201099c_22* inline_ov012_0218a844_2() { return &windowManager_ac_; }
};

extern "C" void AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" void AppendCursorTag_02041ea4(char* buffer, int entryIndex);
extern "C" void* GetMessageWindow_020421a0();
extern "C" void GetMenuCursorPageRange_0205c508(MenuCursor_0205c508* cursor, int* outPageStartIndex, int* outPageEndIndex);
extern "C" void AppendText_02042058(char* buffer, const char* text);
extern "C" void AppendXPositionTag_02041a28(char* buffer, int x);
extern "C" void AppendMenuEntry_02041b70(char* buffer, int entryIndex, const char* text);
extern "C" void AppendPositionTag_02041a90(char* buffer, int x, int y);
extern "C" void SetProfileWindowPageNumber_ov012_021842a0(Struct_ov012_0218a844_2* profileMenu, int windowId, int page, int pageCount);

extern "C" const char gSpaceText_ov012_0218b310[];


// USA: func_ov012_0218a844
extern "C" ARM void func_ov012_0218a844(Struct_ov012_0218a844_2* arg0, char* arg1, int arg2)
{
    if (arg1 == 0)
        return;

    int var0 = arg0->unknown_13f0_ & 0xf;
    if (arg2)
        AppendFrameTag_02041c08(arg1, var0, 8, 5, 5, 5);
    AppendCursorTag_02041ea4(arg1, var0);
    GetMessageWindow_020421a0();
    int var2;
    Struct_ov012_0218a844* var3 = arg0->inline_ov012_0218a844_2()->inline_ov012_0218a844();
    int var4 = var3->unknown_8_[3];
    int var5 = var3->pageCount_4_;
    int var6;
    int var7;
    GetMenuCursorPageRange_0205c508((MenuCursor_0205c508*)var3, &var6, &var7);
    for (var2 = var6; var2 < var7; var2++)
    {
        if (var2 % 2 == 0)
        {
            if (var2 != var6)
                AppendText_02042058(arg1, arg0->pNewline_1378_);
        }
        else
        {
            AppendXPositionTag_02041a28(arg1, LOW_REGION(0x7c, 0x88));
        }
        AppendMenuEntry_02041b70(arg1, var2 & 0xf, ((StringList*)((Struct_0201099c_3*)arg0->unknown_1344_))->GetString(arg0->unknown_13c8_[var2]));
    }
    if (var5 > 1)
    {
        SetProfileWindowPageNumber_ov012_021842a0(arg0, 12, var4, var5);
        AppendPositionTag_02041a90(arg1, 0x56, 0x94);
        AppendText_02042058(arg1, gSpaceText_ov012_0218b310);
    }
}
