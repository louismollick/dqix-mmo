#include <globaldefs.h>

struct MenuGrid_ov004_021549e4_5 {
    char unknown_0_[0x26];
    unsigned short columnCount_26_;
    unsigned short cursorRow_28_;
    unsigned short cursorColumn_2a_;
};

// USA: SetMenuGridCursorIndex_ov023_021f9bdc
extern "C" ARM void SetMenuGridCursorIndex_ov023_021f9bdc(struct MenuGrid_ov004_021549e4_5* grid, int index) {
    grid->cursorRow_28_ = index / grid->columnCount_26_;
    grid->cursorColumn_2a_ = index % grid->columnCount_26_;
}
