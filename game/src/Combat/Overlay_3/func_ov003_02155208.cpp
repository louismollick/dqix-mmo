#include <globaldefs.h>
#include "Input/Input.h"

#if defined(jpn)
enum { Enum_ov003_02155208_486 = 0x1e2 };
#else
enum { Enum_ov003_02155208_486 = 0x1e6 };
#endif

struct YesNoWindow_020e28dc;
struct MenuLayout_0207fdcc_2;

extern "C" int IsYesNoWindowOpen_020e28dc(struct YesNoWindow_020e28dc* yesNoWindow);
extern "C" int IsYesNoWindowCancelPressed_020e2984(struct YesNoWindow_020e28dc* yesNoWindow);
extern "C" int IsPointInMenuLayoutWindow_02080d54(struct MenuLayout_0207fdcc_2* menuLayout, int windowId, int x, int y);

struct Struct_ov003_02155208 {
    char unknown_0_[0x18];
    struct MenuLayout_0207fdcc_2* pMenuLayout_18_;
    struct YesNoWindow_020e28dc* pYesNoWindow_1c_;
    char unknown_20_[Enum_ov003_02155208_486 - 0x20];
    short windowId_1e6_;
};

// USA: IsAbbeyCancelPressed_ov003_02155208
extern "C" ARM int IsAbbeyCancelPressed_ov003_02155208(struct Struct_ov003_02155208* abbey) {
    int isCancelled = 0;
    if (g_keyManager.TestKeysPressed(2)) isCancelled = 1;

    if (abbey->pYesNoWindow_1c_ != NULL && IsYesNoWindowOpen_020e28dc(abbey->pYesNoWindow_1c_)) {
        if (IsYesNoWindowCancelPressed_020e2984(abbey->pYesNoWindow_1c_)) {
            isCancelled = 1;
        }
    } else if (g_touchInput.pressed_ != 0) {
        int touchX, touchY;
        g_touchInput.GetTouchPoint(&touchX, &touchY);
        if (!IsPointInMenuLayoutWindow_02080d54(abbey->pMenuLayout_18_, abbey->windowId_1e6_, (short)touchX, (short)touchY)) {
            isCancelled = 1;
        }
    }
    return isCancelled;
}
