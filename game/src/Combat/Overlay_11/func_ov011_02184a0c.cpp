#include <globaldefs.h>

struct Menu_ov011_02184a0c {
    char unknown_0_[0x1b2];
    unsigned short cursorObjectId_1b2_;
};

// USA: SetMenuCursorObjectId_ov011_02184a0c
extern "C" ARM void SetMenuCursorObjectId_ov011_02184a0c(Menu_ov011_02184a0c* menu, unsigned short objectId) {
    menu->cursorObjectId_1b2_ = objectId;
}
