#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_ov005_0215ae7c func_ov005_0215c33c
#define LOW_REGION(j,u) (j)
#else
#define LOW_REGION(j,u) (u)
#endif

struct MessageWindow_02021b84;
struct PartyMember_02052e14;
struct ItemTable_0201099c_10;
struct Struct_0201099c_3;

struct Struct_ov005_02153ba4_2
{
    char unknown_0_[LOW_REGION(0x4f8,0x4fc)];
    int memberIndex_4fc_;
};

struct ItemData_0201099c_9
{
    int unknown_0_;
    const char* pName_4_;
};

struct Struct_ov005_02153954
{
    char unknown_0_[0xdf4];
    ItemTable_0201099c_10* unknown_df4_;
    char unknown_df8_[LOW_REGION(0x3d7c,0x3e04) - 0xdf8];
    signed char unknown_3e04_;
    char unknown_3e05_[0x3e84 - 0x3e05];
    unsigned short unknown_3e84_[8][LOW_REGION(0xa,0x40)];
    unsigned char unknown_4284_[8];
};

extern "C" MessageWindow_02021b84* GetMessageWindow_020421a0();
extern "C" Struct_ov005_02153ba4_2* GetEquipMenu_ov017_021a193c(int* equipMenuTask);
extern "C" short* GetEquippedItems_02052e14(PartyMember_02052e14* gameObject);
extern "C" void ReleaseGlyphCodes_020462d0(MessageWindow_02021b84* window, unsigned short* glyphCodes, int maxCodeCount);
extern "C" ItemData_0201099c_9* FindItemData_020dedd0(ItemTable_0201099c_10* itemTable, int itemId);
extern "C" void __clear(void* arg0, unsigned long arg1);
extern "C" void CopyCapitalizedText_0206819c(const char* text, char* outText, int font);
extern "C" void func_02046608(MessageWindow_02021b84* arg0, int, const char* arg2, char* arg3, int arg4, int, unsigned char);
extern "C" int func_020d2f88(char* arg0, char* arg1);
extern "C" void ConvertTextToMessageGlyphs_02045d14(MessageWindow_02021b84* window, const char* text, unsigned short* glyphCodes, int);
extern "C" void UpdateMessageWindowGraphics_020439b0(MessageWindow_02021b84* window, int);
#if defined(jpn)
extern "C" void func_020471d0(MessageWindow_02021b84* arg0, int, unsigned short* arg2, int);
extern "C" void ConvertTextToMessageGlyphs_02045d14(MessageWindow_02021b84* arg0, const char* arg1, unsigned short* arg2, int);
#endif

extern "C" const unsigned char data_ov005_0215cc04[8];
extern "C" char data_ov005_0215ce08[];

// USA: func_ov005_0215ae7c
extern "C" ARM void func_ov005_0215ae7c(Struct_ov005_02153954* arg0)
{
    MessageWindow_02021b84* var0 = GetMessageWindow_020421a0();
    GameState* var1 = GameState::GetInstance();
    PartyMember_02052e14* var2 =
        (PartyMember_02052e14*)GetPartyMemberBaseByIndex_0200ff1c(var1, GetEquipMenu_ov017_021a193c((int*)GetGameResources()->unknown_ptr_array_36fc[3])->memberIndex_4fc_);
    if (var2 == NULL)
        return;
    short* var3 = GetEquippedItems_02052e14(var2);
    for (int var4 = 0; var4 < 8; var4++)
    {
#if defined(jpn)
        func_020471d0(var0, 0xa, arg0->unknown_3e84_[var4], 0xa);
#else
        ReleaseGlyphCodes_020462d0(var0, arg0->unknown_3e84_[var4], 0x40);
#endif
        for (int var5 = 0; var5 < LOW_REGION(0xa,0x40); var5++)
            arg0->unknown_3e84_[var4][var5] = 0xffff;
#if !defined(jpn)
        arg0->unknown_4284_[var4] = 0;
#endif
    }
    for (int var6 = 0; var6 < 8; var6++)
    {
        short var7 = var3[data_ov005_0215cc04[var6]];
        ItemData_0201099c_9* var8 = FindItemData_020dedd0(arg0->unknown_df4_, var7);
#if defined(jpn)
        if (var8 != NULL)
        {
            ConvertTextToMessageGlyphs_02045d14(var0, var8->pName_4_, arg0->unknown_3e84_[var6], 0xa);
        }
        else if (var7 <= 0)
        {
            ConvertTextToMessageGlyphs_02045d14(var0, ((StringList*)((Struct_0201099c_3*)arg0->unknown_df8_))->GetString(0x2ee0), arg0->unknown_3e84_[var6], 0xa);
        }
        else
        {
            ConvertTextToMessageGlyphs_02045d14(var0, ((StringList*)((Struct_0201099c_3*)arg0->unknown_df8_))->GetString(0x32c7), arg0->unknown_3e84_[var6], 0xa);
        }
#else
        char var9[0x80];
        __clear(var9, sizeof(var9));
        if (var8 != NULL)
        {
            char var10[0x80];
            __clear(var10, sizeof(var10));
            CopyCapitalizedText_0206819c(var8->pName_4_, var10, 0);
            func_02046608(var0, 0, var10, var9, 0x58, 0, 0);
        }
        else if (var7 <= 0)
        {
            func_02046608(var0, 0, ((StringList*)((Struct_0201099c_3*)arg0->unknown_df8_))->GetString(0x2ee0), var9, 0x58, 0, 0);
        }
        else
        {
            func_02046608(var0, 0, ((StringList*)((Struct_0201099c_3*)arg0->unknown_df8_))->GetString(0x32c7), var9, 0x58, 0, 0);
        }
        if (func_020d2f88(var9, data_ov005_0215ce08))
            arg0->unknown_4284_[var6] = 1;
        ConvertTextToMessageGlyphs_02045d14(var0, var9, arg0->unknown_3e84_[var6], 0);
#endif
        UpdateMessageWindowGraphics_020439b0(var0, 0);
        arg0->unknown_3e04_ = 2;
    }
}
