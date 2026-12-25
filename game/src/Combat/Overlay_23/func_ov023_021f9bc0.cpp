#include <globaldefs.h>

struct MenuGrid_ov004_021549e4_4 {
    char unknown_0_[0x26];
    unsigned short columnCount_26_;
    unsigned short cursorRow_28_;
    unsigned short cursorColumn_2a_;
};

// USA: GetMenuGridCursorColumn_ov023_021f9bc0
extern "C" ARM unsigned short GetMenuGridCursorColumn_ov023_021f9bc0(struct MenuGrid_ov004_021549e4_4* grid) {
    return grid->cursorColumn_2a_;
}
