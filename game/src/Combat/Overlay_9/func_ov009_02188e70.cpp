// USA: SetCursorRectToItem_ov009_02188e70
#include <globaldefs.h>
#include "Resource/CharacterCreationUI.h"

extern "C" ARM void SetCursorRectToItem_ov009_02188e70(CompanionCreationMenu_ov009_021842a0* menu, int index) {
    CursorLayout_ov009_02188e70* layout = &menu->cursorLayout_c2c_;
    int top;
    int width;
    int height;
    int rowSpacing;
    int columnCount = layout->columnCount_18_;
    top = layout->top_4_;
    width = layout->width_8_;
    height = layout->height_c_;
    rowSpacing = layout->rowSpacing_14_;
#if defined(jpn)
    int column = index % columnCount;
    int row = index / columnCount;
    menu->cursorX_c4c_ = layout->columnSpacing_10_ * column + layout->left_0_;
    menu->cursorY_c4e_ = rowSpacing * row + top;
#else
    menu->cursorX_c4c_ = layout->columnSpacing_10_ * (index % columnCount) + layout->left_0_;
    menu->cursorY_c4e_ = rowSpacing * (index / columnCount) + top;
#endif
    menu->cursorWidth_c50_ = width;
    menu->cursorHeight_c52_ = height;
#if defined(jpn)
    if (menu->step_c58_ == 8) {
        if (column >= 5)
            menu->cursorX_c4c_ += 8;
        if (column == columnCount - 1) {
            menu->cursorX_c4c_ += 16;
            menu->cursorWidth_c50_ += 8;
            if (row == 5)
                menu->cursorWidth_c50_ += 8;
        }
    }
#endif
    menu->pickX_c54_ = menu->cursorX_c4c_;
    menu->pickY_c56_ = menu->cursorY_c4e_;
}
