#include <globaldefs.h>
#include "Input/Input.h"

#if defined(jpn)
enum { Enum_ov003_021550dc_54 = 0x2a };
enum { Enum_ov003_021550dc_486 = 0x1e2 };
#else
enum { Enum_ov003_021550dc_54 = 0x36 };
enum { Enum_ov003_021550dc_486 = 0x1e6 };
#endif

struct YesNoWindow_020e28dc;

struct Struct_ov000_0217ab8c {
    char unknown_0_[Enum_ov003_021550dc_54];
    short cursorTextId_36_;
};

extern "C" int IsYesNoWindowOpen_020e28dc(struct YesNoWindow_020e28dc* yesNoWindow);
extern "C" int GetYesNoWindowChoice_020e2918(signed char* yesNoWindow);
extern "C" int HighlightTouchedMenuLayoutText_02080dd4(void* layout, int windowId, int x, int y, unsigned char* isTouchedAgain, unsigned char isRedrawn);
extern "C" void OpenMenuLayoutWindow_020813ec(void* menuLayout, int windowId);

struct Struct_ov003_021550dc {
    char unknown_0_[0x8];
    short* pCursorTextId_8_;
    char unknown_c_[0x18 - 0xc];
    Struct_ov000_0217ab8c* pMenuLayout_18_;
    YesNoWindow_020e28dc* pYesNoWindow_1c_;
    char unknown_20_[Enum_ov003_021550dc_486 - 0x20];
    short windowId_1e6_;
    short currentTextId_1e8_;
};

// USA: IsAbbeyConfirmPressed_ov003_021550dc
extern "C" ARM unsigned char IsAbbeyConfirmPressed_ov003_021550dc(Struct_ov003_021550dc* abbey) {
    unsigned char isConfirmed = 0;
    if (g_keyManager.TestKeysPressed(0x401)) {
        isConfirmed = 1;
    }
    if (abbey->pYesNoWindow_1c_ != NULL && IsYesNoWindowOpen_020e28dc(abbey->pYesNoWindow_1c_)) {
        int choice = GetYesNoWindowChoice_020e2918((signed char*)abbey->pYesNoWindow_1c_);
        if (choice >= 0) {
            isConfirmed = 1;
            *abbey->pCursorTextId_8_ = choice + 6;
        }
    } else if (g_touchInput.pressed_ != 0 && abbey->pCursorTextId_8_ != NULL) {
        Struct_ov000_0217ab8c* menuLayout = abbey->pMenuLayout_18_;
        int touchX, touchY;
        g_touchInput.GetTouchPoint(&touchX, &touchY);
        abbey->currentTextId_1e8_ = *abbey->pCursorTextId_8_;
        int touchedTextId = HighlightTouchedMenuLayoutText_02080dd4(menuLayout, abbey->windowId_1e6_, (short)touchX, (short)touchY, &isConfirmed, 1);
        if (touchedTextId < 0) {
            return 0;
        }
        *abbey->pCursorTextId_8_ = touchedTextId;
        short cursorTextId = *abbey->pCursorTextId_8_;
        if (abbey->currentTextId_1e8_ != cursorTextId) {
            menuLayout->cursorTextId_36_ = cursorTextId;
            OpenMenuLayoutWindow_020813ec(menuLayout, abbey->windowId_1e6_);
        }
    }
    return isConfirmed;
}
