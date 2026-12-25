#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Input/Input.h"

#if defined(jpn)
enum { Enum_ov003_02160a68_804 = 0x20c };
enum { Enum_ov003_02160a68_912 = 0x278 };
enum { Enum_ov003_02160a68_808 = 0x210 };
enum { Enum_ov003_02160a68_1160 = 0x2b0 };
enum { Enum_ov003_02160a68_916 = 0x27c };
#else
enum { Enum_ov003_02160a68_804 = 0x324 };
enum { Enum_ov003_02160a68_912 = 0x390 };
enum { Enum_ov003_02160a68_808 = 0x328 };
enum { Enum_ov003_02160a68_1160 = 0x488 };
enum { Enum_ov003_02160a68_916 = 0x394 };
#endif

extern "C" int GetResources_0200fb8c(int* gameState);
extern "C" int IsInputCooldownOver_ov017_021a4e70(unsigned char* gameResources);

struct YesNoWindow_020e28dc;
extern "C" int IsYesNoWindowOpen_020e28dc(struct YesNoWindow_020e28dc* yesNoWindow);
extern "C" int IsYesNoWindowCancelPressed_020e2984(struct YesNoWindow_020e28dc* yesNoWindow);

struct MenuLayout_0207fdcc_2;
extern "C" int IsPointInMenuLayoutWindow_02080d54(struct MenuLayout_0207fdcc_2* menuLayout, int windowId, int x, int y);

struct Struct_ov003_02160a68 {
    char unknown_0_[Enum_ov003_02160a68_804];
    struct MenuLayout_0207fdcc_2* pMenuLayout_324_;
    char unknown_328_[Enum_ov003_02160a68_912 - Enum_ov003_02160a68_808];
    struct YesNoWindow_020e28dc* pYesNoWindow_390_;
    char unknown_394_[Enum_ov003_02160a68_1160 - Enum_ov003_02160a68_916];
    short activeWindowId_488_;
};

// USA: IsPattyPavoMenuCancelPressed_ov003_02160a68
extern "C" ARM int IsPattyPavoMenuCancelPressed_ov003_02160a68(struct Struct_ov003_02160a68* pattyMenu) {
    int isCancelPressed = 0;
    unsigned char* gameResources = (unsigned char*)GetResources_0200fb8c((int*)GameState::GetInstance());
    if (g_keyManager.TestKeysPressed(2)) {
        if (IsInputCooldownOver_ov017_021a4e70(gameResources)) {
            isCancelPressed = 1;
        }
    }

    if (IsYesNoWindowOpen_020e28dc(pattyMenu->pYesNoWindow_390_)) {
        if (IsYesNoWindowCancelPressed_020e2984(pattyMenu->pYesNoWindow_390_)) {
            isCancelPressed = 1;
        }
    } else if (g_touchInput.pressed_ != 0) {
        int touchX, touchY;
        g_touchInput.GetTouchPoint(&touchX, &touchY);
        if (!IsPointInMenuLayoutWindow_02080d54(pattyMenu->pMenuLayout_324_, pattyMenu->activeWindowId_488_, (short)touchX, (short)touchY)) {
            isCancelPressed = 1;
        }
    }
    return isCancelPressed;
}
