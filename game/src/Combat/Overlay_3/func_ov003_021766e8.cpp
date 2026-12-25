#include <globaldefs.h>
#include "Input/Input.h"

#if defined(jpn)
enum { Enum_ov003_021766e8_2204 = 0x818 };
enum { Enum_ov003_021766e8_4094 = 0xf7a };
enum { Enum_ov003_021766e8_2208 = 0x81c };
#else
enum { Enum_ov003_021766e8_2204 = 0x89c };
enum { Enum_ov003_021766e8_4094 = 0xffe };
enum { Enum_ov003_021766e8_2208 = 0x8a0 };
#endif

struct YesNoWindow_020e28dc;
struct MenuLayout_0207fdcc_2;

extern "C" int IsYesNoWindowOpen_020e28dc(struct YesNoWindow_020e28dc* yesNoWindow);
extern "C" int IsYesNoWindowCancelPressed_020e2984(struct YesNoWindow_020e28dc* yesNoWindow);
extern "C" int IsPointInMenuLayoutWindow_02080d54(struct MenuLayout_0207fdcc_2* menuLayout, int windowId, int x, int y);

struct Struct_ov003_021766e8 {
    struct YesNoWindow_020e28dc* pYesNoWindow_0_;
    char unknown_4_[Enum_ov003_021766e8_2204 - 0x4];
    struct MenuLayout_0207fdcc_2* pMenuLayout_89c_;
    char unknown_8a0_[Enum_ov003_021766e8_4094 - Enum_ov003_021766e8_2208];
    short windowId_ffe_;
};

// USA: IsShopCancelPressed_ov003_021766e8
extern "C" ARM int IsShopCancelPressed_ov003_021766e8(struct Struct_ov003_021766e8* shop) {
    int isCancelled = 0;
    if (g_keyManager.TestKeysPressed(2)) isCancelled = 1;

    if (shop->pYesNoWindow_0_ != NULL && IsYesNoWindowOpen_020e28dc(shop->pYesNoWindow_0_)) {
        if (IsYesNoWindowCancelPressed_020e2984(shop->pYesNoWindow_0_)) {
            isCancelled = 1;
        }
    } else if (g_touchInput.pressed_ != 0) {
        int touchX, touchY;
        g_touchInput.GetTouchPoint(&touchX, &touchY);
        if (!IsPointInMenuLayoutWindow_02080d54(shop->pMenuLayout_89c_, shop->windowId_ffe_, (short)touchX, (short)touchY)) {
            isCancelled = 1;
        }
    }
    return isCancelled;
}
