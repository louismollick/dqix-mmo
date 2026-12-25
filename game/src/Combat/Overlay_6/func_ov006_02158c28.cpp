#define R(j,u) (u)
#include <globaldefs.h>
#include "Input/Input.h"

struct Struct_ov006_02158c28 {
    char unknown_0_[R(0x3c, 0x44)];
    short* pCursorTextId_44_;
    char unknown_48_[0x38f - R(0x40, 0x48)];
    unsigned char state_38f_;
    unsigned char step_390_;
};

// USA: CloseKrakPotOnYPress_ov006_02158c28
extern "C" ARM void CloseKrakPotOnYPress_ov006_02158c28(struct Struct_ov006_02158c28* menu) {
    if (!g_keyManager.TestKeysPressed(0x800)) {
        return;
    }
    if (menu->pCursorTextId_44_ != 0) {
        *menu->pCursorTextId_44_ = -1;
    }
    menu->pCursorTextId_44_ = 0;
    menu->state_38f_ = 0xc;
    menu->step_390_ = 0;
}
