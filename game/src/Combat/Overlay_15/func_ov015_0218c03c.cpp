#include <globaldefs.h>
#include <std_library_functions.h>

struct ItemTable_0201099c_10;
struct ItemData_02015ef4_4;

struct Struct_ov005_021556e4
{
    void* pEquipData_0_;
    int unknown_4_;
    unsigned int unknown_8_;
    unsigned int unknown_c_;
    unsigned int unknown_10_0_ : 20;
    unsigned int unknown_12_4_ : 8;
    unsigned int unknown_13_4_ : 4;
    int unknown_14_;
    short unknown_18_;
    unsigned short unknown_1a_;
};

struct Struct_ov015_0218c03c
{
    char unknown_0_[0x4c];
    char unknown_4c_[0x18];
};

struct Struct_ov015_0218c03c_2
{
    Struct_ov015_0218c03c* pScene_0_;
    char pTextureArenaSlot_4_[0x1c];
    int* pItemIds_20_;
    char pModelObjects_24_[0x3b - 0x24];
    unsigned char gender_3b_;
    unsigned char unknown_3c_;
};

struct Struct_ov015_02193cd4
{
    char unknown_0_[8];
};

struct Struct_ov015_02193ce5
{
    char unknown_0_[10];
};

extern "C" Struct_ov005_021556e4* FindItemData_020dedd0(ItemTable_0201099c_10* itemTable, int itemId);
extern "C" unsigned short GetItemGraphicNumber_020de234(ItemData_02015ef4_4* item, int gender);

extern const Struct_ov015_02193cd4 gCharacterModelExtension_ov015_02193cd4;
extern const Struct_ov015_02193ce5 gViewerHairModelVariantLetterTable_ov015_02193ce5;
extern const char gCharacterTextureExtension_ov015_02193fe4[];
extern const char gDollPartFileNameFormat_ov015_02193fea[];
extern const char gCharacterPartFileNameFormat_ov015_02193ffa[];

// USA: func_ov015_0218c03c
extern "C" ARM bool func_ov015_0218c03c(Struct_ov015_0218c03c_2* arg0, char* arg1, unsigned int arg2, int arg3)
{
    Struct_ov005_021556e4* var0 = FindItemData_020dedd0((ItemTable_0201099c_10*)&arg0->pScene_0_->unknown_4c_, (short)arg0->pItemIds_20_[arg2]);
    Struct_ov005_021556e4* var1 = FindItemData_020dedd0((ItemTable_0201099c_10*)&arg0->pScene_0_->unknown_4c_, (short)arg0->pItemIds_20_[7]);
    int var2 = GetItemGraphicNumber_020de234((ItemData_02015ef4_4*)var0, arg0->gender_3b_);
    Struct_ov015_02193cd4 var3 = gCharacterModelExtension_ov015_02193cd4;
    char var4[2] = {0};
    char var5[2] = {0};
    switch (arg2)
    {
    case 0:
    case 1:
    case 2:
    default:
        break;
    case 4:
        strcpy(var3.unknown_0_, gCharacterTextureExtension_ov015_02193fe4);
        var4[0] = 'a';
        var4[1] = 0;
        var2 += arg0->unknown_3c_;
        break;
    case 3:
        var4[0] = 'a';
        var4[1] = 0;
        if (var1 != NULL && var1->unknown_18_ > -1)
        {
            int var6 = (int)GetItemGraphicNumber_020de234((ItemData_02015ef4_4*)var1, arg0->gender_3b_) / 100;
            if ((unsigned int)var6 >= 10)
                return false;
            Struct_ov015_02193ce5 var7 = gViewerHairModelVariantLetterTable_ov015_02193ce5;
            char var8 = var7.unknown_0_[var6];
            if (var8 == 0)
                return false;
            var4[0] = var8;
            if (var6 == 3 && arg0->gender_3b_ == 0 && var0->unknown_18_ == 0x2329)
                var4[0] = 'f';
        }
        break;
    case 5:
    case 6:
        if (arg3)
            strcpy(var3.unknown_0_, gCharacterTextureExtension_ov015_02193fe4);
        break;
    }
    if (arg3 == 0)
        sprintf(arg1, gDollPartFileNameFormat_ov015_02193fea, (char)var0->unknown_12_4_, var2, var4, var5, var3.unknown_0_);
    else
        sprintf(arg1, gCharacterPartFileNameFormat_ov015_02193ffa, (char)var0->unknown_12_4_, var2, var4, var5, var3.unknown_0_);
    return true;
}
