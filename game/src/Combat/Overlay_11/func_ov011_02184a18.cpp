#include <globaldefs.h>

struct Menu_ov011_02184a18 { char unknown_0_[0x1b2]; unsigned short cursorObjectId_1b2_; };

// USA: GetMenuCursorObjectId_ov011_02184a18
extern "C" ARM unsigned short GetMenuCursorObjectId_ov011_02184a18(struct Menu_ov011_02184a18* menu) {
    return menu->cursorObjectId_1b2_;
}
