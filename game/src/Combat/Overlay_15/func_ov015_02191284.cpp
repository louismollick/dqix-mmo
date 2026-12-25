#include <globaldefs.h>

struct Struct_02029988_2
{
    char entryType_0_[0x5c];
    short firstSelectableIndex_5c_;
    short lastSelectableIndex_5e_;
    short cursorIndex_60_;
    char visibleRowCount_62_[0x80 - 0x62];
};

// USA: GetTextMenuCursorRow_ov015_02191284
extern "C" ARM int GetTextMenuCursorRow_ov015_02191284(Struct_02029988_2* menu) {
    return menu->cursorIndex_60_ - menu->firstSelectableIndex_5c_;
}
