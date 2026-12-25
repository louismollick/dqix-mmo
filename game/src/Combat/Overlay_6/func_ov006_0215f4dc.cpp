#include <globaldefs.h>
#include "Resource/StringList.h"

struct MenuLayout_02080f8c;
struct MenuLayout_02080fa8;

struct KrakPotMenu_ov006_02157a60 {
#if !defined(jpn)
    int unknown_0_;
    char** pRowNames_4_;
#endif
    char unknown_8_[0xc];
    void* unknown_14_;
    char unknown_18_[0x30];
    short** unknown_48_;
    unsigned char** unknown_4c_;
    unsigned short* pEntryCounts_50_;
#if defined(jpn)
    char unknown1_4c_[0x118];
#else
    char unknown_54_[0x11c];
#endif
    char itemNames_170_[0xc];
#if defined(jpn)
    char unknown1_170_[0x1f2];
#else
    char unknown_17c_[0x1e6];
#endif
    short categoryTextId_362_;
    char unknown_364_[0xc];
    short unknown_370_;
    char unknown_372_[0x16];
    unsigned char page_388_;
    unsigned char pageCount_389_;
    unsigned char ingredientCategory_38a_;
    unsigned char quantity_38b_;
    char unknown_38c_[8];
    unsigned short unknown_394_;
};

extern "C" void HideMenuLayoutWindowTexts_02080b54(void*, int);
extern "C" void SetMenuLayoutWindowTextsUnselectable_02080608(void*, int);
extern "C" void SetMenuLayoutTextSelectable_020806c4(void*, int);
extern "C" void ShowMenuLayoutText_02080b40(void*, int);
extern "C" void* FindNounInTable_020e5294(void*, int);
#if defined(jpn)
struct Struct_0201099c_3;
#endif
extern "C" void SetMenuLayoutTextString_02080f8c(MenuLayout_02080f8c*, int, int);
extern "C" void SetMenuLayoutTextValue_02080fa8(MenuLayout_02080fa8*, int, int);
extern "C" void CapitalizeMenuLayoutText_020805f4(void*, int);
extern "C" void SetMenuLayoutWindowPageArrows_02081130(void*, int, int);
extern "C" void* memset(void*, int, unsigned int);
extern "C" void ExpandInflectionTags_020e4864(const char*, char*, int, int, int, int);
extern "C" void OpenMenuLayoutWindow_020813ec(void*, int);

// USA: DrawIngredientListPage_ov006_0215f4dc
extern "C" ARM void DrawIngredientListPage_ov006_0215f4dc(KrakPotMenu_ov006_02157a60* menu) {
    short category;
    unsigned char* heldCounts;
    unsigned short entryCount;
    short timesSignTextId;
    void* menuLayout;
    short* itemIds;
    int nameTextId;
    int countTextId;
    unsigned short entryIndex;
    unsigned char i;
    category = menu->categoryTextId_362_ - 0x5b;
    entryIndex = menu->page_388_ * 8;
    heldCounts = menu->unknown_4c_[category];
    itemIds = menu->unknown_48_[category];
    menuLayout = menu->unknown_14_;
    entryCount = menu->pEntryCounts_50_[category];
    nameTextId = 0x64;
    timesSignTextId = 0x6c;
    countTextId = 0x74;
    HideMenuLayoutWindowTexts_02080b54(menuLayout, 0x11);
    SetMenuLayoutWindowTextsUnselectable_02080608(menuLayout, 0x11);
    menu->unknown_394_ &= ~4;
    if (entryCount > 8) menu->unknown_394_ |= 4;
    for (i = 0; i < 8; i++) {
        if (entryCount > entryIndex && itemIds[entryIndex] > 0) {
            SetMenuLayoutTextSelectable_020806c4(menuLayout, nameTextId);
            ShowMenuLayoutText_02080b40(menuLayout, nameTextId);
            ShowMenuLayoutText_02080b40(menuLayout, timesSignTextId);
            ShowMenuLayoutText_02080b40(menuLayout, countTextId);
#if defined(jpn)
            SetMenuLayoutTextString_02080f8c((MenuLayout_02080f8c*)menuLayout, nameTextId, (int)((StringList*)((Struct_0201099c_3*)menu->itemNames_170_))->GetString(itemIds[entryIndex]));
#else
            const char** noun = (const char**)FindNounInTable_020e5294(menu->itemNames_170_, itemIds[entryIndex]);
            if (noun != NULL) {
                memset(menu->pRowNames_4_[i], 0, 4);
                ExpandInflectionTags_020e4864(*noun, menu->pRowNames_4_[i], 1, 0, 0, 0);
                SetMenuLayoutTextString_02080f8c((MenuLayout_02080f8c*)menu->unknown_14_, nameTextId, (int)menu->pRowNames_4_[i]);
            }
            CapitalizeMenuLayoutText_020805f4(menuLayout, nameTextId);
#endif
            unsigned char heldCount = heldCounts[entryIndex];
            if (menu->unknown_370_ == itemIds[entryIndex]) heldCount -= menu->quantity_38b_;
            SetMenuLayoutTextValue_02080fa8((MenuLayout_02080fa8*)menuLayout, countTextId, heldCount);
        }
        nameTextId = (short)(nameTextId + 1);
        timesSignTextId++;
        countTextId = (short)(countTextId + 1);
        entryIndex++;
    }
    ShowMenuLayoutText_02080b40(menuLayout, 0x7c);
    ShowMenuLayoutText_02080b40(menuLayout, 0x7d);
    ShowMenuLayoutText_02080b40(menuLayout, 0x7e);
    SetMenuLayoutTextValue_02080fa8((MenuLayout_02080fa8*)menuLayout, 0x7c, menu->page_388_ + 1);
    SetMenuLayoutTextValue_02080fa8((MenuLayout_02080fa8*)menuLayout, 0x7d, menu->pageCount_389_);
    SetMenuLayoutWindowPageArrows_02081130(menuLayout, 0x11, (menu->unknown_394_ & 4) ? 1 : 0);
    OpenMenuLayoutWindow_020813ec(menuLayout, 0x11);
}
