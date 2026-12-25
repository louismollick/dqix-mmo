#if defined(jpn)
#define R(j,u) (j)
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>

struct KeyMenuCursor_0205bef8;
struct MenuCursor_0205ba68;
struct MenuCursor_0205bacc;

struct Struct_ov005_021571d0 {
    int unknown_0_;
    int pageCount_4_;
    char unknown_8_[0x3c - 0x8];
    unsigned char hasColumnWrap_3c_;
    unsigned char hasRowWrap_3d_;
};

struct Struct_ov005_02153954 {
    char unknown_0_[R(0x196c, 0x19f4)];
    Struct_ov005_021571d0 unknown_19f4_;
    char unknown_1a34_[0x3db8 - 0x19f4 - sizeof(Struct_ov005_021571d0)];
    unsigned char unknown_3db8_;
    char unknown_3db9_[0x3dbb - 0x3db9];
    signed char selectionIndex_3dbb_;
    unsigned char unknown_3dbc_;
};

extern "C" void InitKeyMenuCursor_0205bef8(KeyMenuCursor_0205bef8* cursor);
extern "C" void SetMenuCursorGrid_0205ba68(MenuCursor_0205ba68* cursor, int columnCount, int rowCount, int isRowMajor);
extern "C" void SetMenuCursorItemCount_0205bacc(MenuCursor_0205bacc* cursor, int itemCount);
extern "C" void SetMenuCursorIndex_0205bb04(void* cursor, int index);

// USA: InitEquipMenuKeyCursor_ov005_021571d0
extern "C" ARM void InitEquipMenuKeyCursor_ov005_021571d0(Struct_ov005_02153954* equipMenuUI) {
    int columnCount;
    short rowCount;
    int isRowMajor;
    int itemCount;
    int pageCount;
    short cursorIndex;
    unsigned char hasColumnWrap;
    unsigned char hasRowWrap;
    switch (equipMenuUI->unknown_3db8_) {
    case 0:
        rowCount = 8;
        columnCount = 1;
        isRowMajor = 0;
        itemCount = 8;
        pageCount = 1;
        hasColumnWrap = 0;
        hasRowWrap = 1;
        cursorIndex = equipMenuUI->unknown_3dbc_;
        break;
    case 2:
        rowCount = 1;
        columnCount = 8;
        isRowMajor = 0;
        pageCount = 1;
        itemCount = 8;
        hasColumnWrap = 1;
        hasRowWrap = 0;
        cursorIndex = equipMenuUI->unknown_3dbc_;
        break;
    case 3:
        rowCount = 1;
        columnCount = 8;
        isRowMajor = 0;
        pageCount = 1;
        itemCount = 8;
        hasColumnWrap = 1;
        hasRowWrap = 0;
        cursorIndex = equipMenuUI->unknown_3dbc_;
        break;
    case 4:
    case 6:
        isRowMajor = 1;
        columnCount = 4;
        rowCount = 4;
        pageCount = 1;
        hasColumnWrap = 1;
        cursorIndex = equipMenuUI->selectionIndex_3dbb_ - 8;
        itemCount = 0x10;
        hasRowWrap = 0;
        break;
    }
    InitKeyMenuCursor_0205bef8((KeyMenuCursor_0205bef8*)&equipMenuUI->unknown_19f4_);
    SetMenuCursorGrid_0205ba68((MenuCursor_0205ba68*)&equipMenuUI->unknown_19f4_, columnCount, rowCount, isRowMajor);
    SetMenuCursorItemCount_0205bacc((MenuCursor_0205bacc*)&equipMenuUI->unknown_19f4_, itemCount);
    equipMenuUI->unknown_19f4_.pageCount_4_ = pageCount;
    SetMenuCursorIndex_0205bb04(&equipMenuUI->unknown_19f4_, cursorIndex);
    equipMenuUI->unknown_19f4_.hasColumnWrap_3c_ = hasColumnWrap;
    equipMenuUI->unknown_19f4_.hasRowWrap_3d_ = hasRowWrap;
}
