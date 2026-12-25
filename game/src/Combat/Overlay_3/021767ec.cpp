#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov003_021767ec_2204 = 0x818 };
enum { Enum_ov003_021767ec_4166 = 0xfc2 };
enum { Enum_ov003_021767ec_4116 = 0xf90 };
enum { Enum_ov003_021767ec_2101 = 0x7b1 };
enum { Enum_ov003_021767ec_2120 = 0x7c4 };
enum { Enum_ov003_021767ec_2164 = 0x7f0 };
enum { Enum_ov003_021767ec_13 = 0xc };
enum { Enum_ov003_021767ec_4118 = 0xf92 };
#else
enum { Enum_ov003_021767ec_2204 = 0x89c };
enum { Enum_ov003_021767ec_4166 = 0x1046 };
enum { Enum_ov003_021767ec_4116 = 0x1014 };
enum { Enum_ov003_021767ec_2101 = 0x835 };
enum { Enum_ov003_021767ec_2120 = 0x848 };
enum { Enum_ov003_021767ec_2164 = 0x874 };
enum { Enum_ov003_021767ec_13 = 0xd };
enum { Enum_ov003_021767ec_4118 = 0x1016 };
#endif

struct MenuLayout_0207fdcc_2;
extern "C" void ShowMenuLayoutWindow_02080c20(struct MenuLayout_0207fdcc_2* menuLayout, int windowId);
extern "C" void SetMenuLayoutWindowPalette_02080c68(void* menuLayout, int windowId, int palette);
extern "C" void HideMenuLayoutWindowTexts_02080b54(void* menuLayout, int windowId);
extern "C" void SetMenuLayoutWindowTextsUnselectable_02080608(void* menuLayout, int windowId);
extern "C" void SetMenuLayoutWindowPageArrows_02081130(void* menuLayout, int windowId, int hasPageArrows);

struct ItemTable_0201099c_10;
struct ItemData_0201099c_9;
extern "C" struct ItemData_0201099c_9* FindItemData_020dedd0(struct ItemTable_0201099c_10* itemTable, int itemId);
extern "C" unsigned int GetShopItemPrice_ov003_02175898(char* shop, void* item);

extern "C" void func_0208077c(void* arg0, int arg1, short arg2);
extern "C" int ShowMenuLayoutText_02080b40(void* menuLayout, int textId);

struct Struct_ov003_021767ec;
#if !defined(jpn)
extern "C" void func_ov003_0217818c(char* arg0, struct Struct_ov003_021767ec* arg1, int arg2, int arg3);
#endif

#if !defined(jpn)
extern "C" void CapitalizeMenuLayoutText_020805f4(void* menuLayout, int textId);
#endif

struct MenuLayout_02080f8c;
extern "C" void SetMenuLayoutTextString_02080f8c(struct MenuLayout_02080f8c* menuLayout, int textId, int text);
struct MenuLayout_02080fa8;
extern "C" void SetMenuLayoutTextValue_02080fa8(struct MenuLayout_02080fa8* menuLayout, int textId, int value);

extern "C" void SetMenuLayoutTextSelectable_020806c4(void* menuLayout, int textId);
extern "C" int OpenMenuLayoutWindow_020813ec(void* menuLayout, int windowId);

// USA: ShowShopItemList_ov003_021767ec
extern "C" ARM int ShowShopItemList_ov003_021767ec(char* shop) {
    struct MenuLayout_0207fdcc_2* menuLayout = *(struct MenuLayout_0207fdcc_2**)(shop + Enum_ov003_021767ec_2204);
    short nameTextId = 7;
    short priceTextId = 13;
    short priceSuffixTextId = 19;

    ShowMenuLayoutWindow_02080c20(menuLayout, 3);
    SetMenuLayoutWindowPalette_02080c68(menuLayout, 3, 0);
    HideMenuLayoutWindowTexts_02080b54(menuLayout, 3);
    SetMenuLayoutWindowTextsUnselectable_02080608(menuLayout, 3);

    unsigned short flags = *(unsigned short*)(shop + Enum_ov003_021767ec_4166);
    SetMenuLayoutWindowPageArrows_02081130(menuLayout, 3, (flags & 0x400) != 0);

    short page = *(short*)(shop + Enum_ov003_021767ec_4116);
    unsigned char endIndex;
    unsigned char itemIndex = page * 6;
    endIndex = itemIndex + 6;

    for (; itemIndex < endIndex; ) {
        int name = 0;
        unsigned int price = 0;
        unsigned char itemCount = *(unsigned char*)(shop + Enum_ov003_021767ec_2101);
        if (itemIndex < itemCount) {
            short itemId = *(short*)(shop + Enum_ov003_021767ec_2120 + itemIndex * 2);
            struct ItemData_0201099c_9* item = FindItemData_020dedd0((struct ItemTable_0201099c_10*)(shop + Enum_ov003_021767ec_2164), itemId);
            if (item != NULL) {
                name = *(unsigned int*)((char*)item + 4);
                price = GetShopItemPrice_ov003_02175898(shop, item);
                func_0208077c(menuLayout, nameTextId, Enum_ov003_021767ec_13);
                ShowMenuLayoutText_02080b40(menuLayout, nameTextId);
                ShowMenuLayoutText_02080b40(menuLayout, priceTextId);
                ShowMenuLayoutText_02080b40(menuLayout, priceSuffixTextId);
#if !defined(jpn)
                func_ov003_0217818c(shop, (struct Struct_ov003_021767ec*)item, priceTextId, priceSuffixTextId);
#endif
            }
#if !defined(jpn)
            CapitalizeMenuLayoutText_020805f4(menuLayout, nameTextId);
#endif
            SetMenuLayoutTextString_02080f8c((struct MenuLayout_02080f8c*)menuLayout, nameTextId, name);
            SetMenuLayoutTextValue_02080fa8((struct MenuLayout_02080fa8*)menuLayout, priceTextId, price);
            SetMenuLayoutTextSelectable_020806c4(menuLayout, nameTextId);
        }
        nameTextId = nameTextId + 1;
        priceTextId = priceTextId + 1;
        priceSuffixTextId = priceSuffixTextId + 1;
        itemIndex = itemIndex + 1;
    }

    ShowMenuLayoutText_02080b40(menuLayout, 0x19);
    ShowMenuLayoutText_02080b40(menuLayout, 0x1a);
    ShowMenuLayoutText_02080b40(menuLayout, 0x1b);
    SetMenuLayoutTextValue_02080fa8((struct MenuLayout_02080fa8*)menuLayout, 0x19, *(short*)(shop + Enum_ov003_021767ec_4116) + 1);
    SetMenuLayoutTextValue_02080fa8((struct MenuLayout_02080fa8*)menuLayout, 0x1a, *(short*)(shop + Enum_ov003_021767ec_4118));
    return OpenMenuLayoutWindow_020813ec(menuLayout, 3);
}
