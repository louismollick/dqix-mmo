#include <globaldefs.h>
#include "Resource/CharacterCreationUI.h"

struct KeyMenuCursor_0205bef8;
extern "C" void InitKeyMenuCursor_0205bef8(struct KeyMenuCursor_0205bef8* cursor);
struct MenuCursor_0205ba68;
extern "C" void SetMenuCursorGrid_0205ba68(struct MenuCursor_0205ba68* cursor, int columnCount, int rowCount, int isRowMajor);
struct MenuCursor_0205bacc;
extern "C" void SetMenuCursorItemCount_0205bacc(struct MenuCursor_0205bacc* cursor, int itemCount);
struct MenuCursor_0205bb04;
extern "C" void SetMenuCursorIndex_0205bb04(struct MenuCursor_0205bb04* cursor, int index);

// USA: ConfigureStepCursor_ov009_02188c2c
extern "C" ARM void ConfigureStepCursor_ov009_02188c2c(CompanionCreationMenu_ov009_021842a0* menu) {
    int columnCount, rowCount, itemCount, pageCount, index;
    signed char step = menu->step_c58_;

    switch (step) {
    case 1:
        columnCount = 1;
        rowCount = 2;
        itemCount = rowCount;
        pageCount = columnCount;
        index = menu->gender_da3_;
        break;
    case 2: {
        unsigned char gender = menu->gender_da3_;
        columnCount = 5;
        rowCount = 1;
        itemCount = columnCount;
        pageCount = rowCount;
        index = menu->bodyTypes_da4_[gender];
        break;
    }
    case 3: {
        unsigned char gender = menu->gender_da3_;
        columnCount = 5;
        rowCount = 2;
        index = menu->hairstyles_dac_[gender];
        itemCount = 0xa;
        pageCount = 1;
        break;
    }
    case 4: {
        unsigned char gender = menu->gender_da3_;
        columnCount = 5;
        rowCount = 2;
        index = menu->hairColors_dae_[gender];
        itemCount = 0xa;
        pageCount = 1;
        break;
    }
    case 5: {
        unsigned char gender = menu->gender_da3_;
        columnCount = 5;
        rowCount = 2;
        index = menu->faces_da6_[gender];
        itemCount = 0xa;
        pageCount = 1;
        break;
    }
    case 6: {
        unsigned char gender = menu->gender_da3_;
        columnCount = 4;
        rowCount = 2;
        index = menu->skinColors_daa_[gender];
        itemCount = 8;
        pageCount = 1;
        break;
    }
    case 7: {
        unsigned char gender = menu->gender_da3_;
        columnCount = 4;
        rowCount = 2;
        index = menu->eyeColors_da8_[gender];
        itemCount = 8;
        pageCount = 1;
        break;
    }
    case 8:
        columnCount = 0xb;
        rowCount = 6;
        itemCount = 0x42;
        pageCount = 1;
#if defined(jpn)
        index = menu->nameKeyIndex_d8c_;
#else
        index = 0;
#endif
        break;
    default:
        break;
    }

    KeyMenuCursor_ov009_02188c2c* cursor = &menu->keyCursor_bec_;
    InitKeyMenuCursor_0205bef8((struct KeyMenuCursor_0205bef8*)cursor);
    SetMenuCursorGrid_0205ba68((struct MenuCursor_0205ba68*)cursor, columnCount, rowCount, 1);
    SetMenuCursorItemCount_0205bacc((struct MenuCursor_0205bacc*)cursor, itemCount);
    cursor->pageCount_4_ = pageCount;
    SetMenuCursorIndex_0205bb04((struct MenuCursor_0205bb04*)cursor, index);
    cursor->hasRowWrap_3d_ = 0;
}
