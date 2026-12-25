#include <globaldefs.h>
#include "Resource/CharacterCreationUI.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

typedef unsigned char Type_020b1300;
typedef signed char Type_ov002_0215ab60;
typedef short Type_ov003_021666c4;
typedef unsigned int Type_020b11c8;

struct MenuLayout_02080cc0 {
#if defined(jpn)
    Type_020b1300 unknown_0_[0x2a];
#else
    Type_020b1300 unknown_0_[0x36];
#endif
    Type_ov003_021666c4 cursorTextId_36_;
};
struct MenuLayout_02080f8c;
struct MenuLayout_02080fa8;
struct MenuLayout_02081198;
struct MenuLayout_02081164;
struct Struct_ov003_021666c4 {
    Type_020b1300 isFound_0_0_ : 1;
    Type_020b1300 memberCount_0_1_ : 6;
    Type_020b1300 isListed_0_7_ : 1;
#if defined(jpn)
    char name_1_[0x1a];
#else
    char name_1_[0x36];
#endif
};
struct Struct_ov003_021666c4_2 {
    Struct_ov003_021666c4 entries_0_[10];
    Type_ov003_021666c4 entryCount_226_;
    Type_020b1300 unknown_228_[0xb4];
    Struct_0201099c_3 stringList_2dc_;
    Type_020b1300 unknown_2e4_[0x40];
    MenuLayout_02080cc0* pMenuLayout_324_;
#if defined(jpn)
    Type_020b1300 unknown_328_[0x7c];
#else
    Type_020b1300 unknown_328_[0x13c];
#endif
    Type_020b11c8 flags_464_;
    Type_020b1300 unknown_468_[0x38];
    Type_ov002_0215ab60 pageIndex_4a0_;
    Type_020b1300 unknown_4a1_[0x1c];
    Type_020b1300 firstNameTextId_4bd_;
};

extern "C" void HideMenuLayoutWindowTexts_02080b54(void*, int);
extern "C" void func_0202ae18();
extern "C" void SetMenuLayoutTextColor_02080cc0(MenuLayout_02080cc0*, int, int);
extern "C" void ShowMenuLayoutText_02080b40(void*, int);
extern "C" void SetMenuLayoutTextString_02080f8c(MenuLayout_02080f8c*, int, int);
extern "C" void SetMenuLayoutTextValue_02080fa8(MenuLayout_02080fa8*, Type_ov003_021666c4, int);
extern "C" void SetMenuLayoutWindowTransparent_02081198(MenuLayout_02081198*, int, int);
extern "C" void SetMenuLayoutWindowFrameless_02081164(MenuLayout_02081164*, int, int);
extern "C" void OpenMenuLayoutWindow_020813ec(void*, int);
extern "C" void SetNameTextSizes_ov003_02160794(Struct_ov003_021666c4_2*);

// USA: RefreshVisitWorldList_ov003_021666c4
extern "C" ARM void RefreshVisitWorldList_ov003_021666c4(Struct_ov003_021666c4_2* menu) {
    MenuLayout_02080cc0* menuLayout = menu->pMenuLayout_324_;
    HideMenuLayoutWindowTexts_02080b54(menuLayout, 16);
    int textId = 69;
    func_0202ae18();
    menu->firstNameTextId_4bd_ = textId;
    int entryIndex = menu->pageIndex_4a0_ * 4;
    int pageEndIndex = entryIndex + 4;
    for (; entryIndex < pageEndIndex; textId = (Type_ov003_021666c4)(textId + 1), entryIndex++) {
        int color = 15;
        if (textId == menuLayout->cursorTextId_36_) color = 10;
        SetMenuLayoutTextColor_02080cc0(menuLayout, textId, color);
        Struct_ov003_021666c4* entry = &menu->entries_0_[entryIndex];
        if (entry->isListed_0_7_ && entryIndex < menu->entryCount_226_) {
            char* name;
            int freeSlotCount;
            if (entry->isFound_0_0_) {
                name = entry->name_1_;
                freeSlotCount = 4 - entry->memberCount_0_1_;
            } else {
                if (textId == menuLayout->cursorTextId_36_) SetMenuLayoutTextColor_02080cc0(menuLayout, textId, 8);
                else SetMenuLayoutTextColor_02080cc0(menuLayout, textId, 4);
                name = entry->name_1_;
                freeSlotCount = 0;
            }
            for (int j = 1; j < 3; j = (Type_ov003_021666c4)(j + 1)) {
                int columnTextId = textId + j * 4;
                SetMenuLayoutTextColor_02080cc0(menuLayout, (Type_ov003_021666c4)columnTextId, color);
                ShowMenuLayoutText_02080b40(menuLayout, (Type_ov003_021666c4)(unsigned int)columnTextId);
            }
            SetMenuLayoutTextString_02080f8c((MenuLayout_02080f8c*)menuLayout, textId, (int)name);
#if defined(jpn)
            int freeSlotTextId = textId + 8;
            SetMenuLayoutTextColor_02080cc0(menuLayout, (Type_ov003_021666c4)freeSlotTextId, color);
            SetMenuLayoutTextValue_02080fa8((MenuLayout_02080fa8*)menuLayout, freeSlotTextId, freeSlotCount);
#else
            SetMenuLayoutTextValue_02080fa8((MenuLayout_02080fa8*)menuLayout, (Type_ov003_021666c4)(textId + 4), freeSlotCount);
#endif
        } else {
            int emptyText = ((int)((StringList*)(&menu->stringList_2dc_))->GetString(30000));
            SetMenuLayoutTextString_02080f8c((MenuLayout_02080f8c*)menuLayout, (Type_ov003_021666c4)textId, emptyText);
        }
        ShowMenuLayoutText_02080b40(menuLayout, textId);
    }
    SetMenuLayoutTextValue_02080fa8((MenuLayout_02080fa8*)menuLayout, 201, menu->pageIndex_4a0_ + 1);
    SetMenuLayoutTextValue_02080fa8((MenuLayout_02080fa8*)menuLayout, 202, 2);
    ShowMenuLayoutText_02080b40(menuLayout, 200);
    ShowMenuLayoutText_02080b40(menuLayout, 201);
    ShowMenuLayoutText_02080b40(menuLayout, 202);
    SetMenuLayoutWindowTransparent_02081198((MenuLayout_02081198*)menuLayout, 16, 1);
    SetMenuLayoutWindowFrameless_02081164((MenuLayout_02081164*)menuLayout, 16, 1);
    OpenMenuLayoutWindow_020813ec(menuLayout, 16);
    menu->flags_464_ |= 0xd00000;
    SetNameTextSizes_ov003_02160794(menu);
}
