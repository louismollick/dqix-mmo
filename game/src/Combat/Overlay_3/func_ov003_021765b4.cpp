#include <globaldefs.h>
#include "Input/Input.h"

#if defined(jpn)
enum { Enum_ov003_021765b4_54 = 0x2a };
enum { Enum_ov003_021765b4_2204 = 0x818 };
enum { Enum_ov003_021765b4_4088 = 0xf74 };
enum { Enum_ov003_021765b4_2208 = 0x81c };
enum { Enum_ov003_021765b4_4094 = 0xf7a };
enum { Enum_ov003_021765b4_4092 = 0xf78 };
#else
enum { Enum_ov003_021765b4_54 = 0x36 };
enum { Enum_ov003_021765b4_2204 = 0x89c };
enum { Enum_ov003_021765b4_4088 = 0xff8 };
enum { Enum_ov003_021765b4_2208 = 0x8a0 };
enum { Enum_ov003_021765b4_4094 = 0xffe };
enum { Enum_ov003_021765b4_4092 = 0xffc };
#endif

struct YesNoWindow_020e28dc;

struct Struct_ov000_0217ab8c {
    char unknown_0_[Enum_ov003_021765b4_54];
    short cursorTextId_36_;
};

extern "C" {
void OpenMenuLayoutWindow_020813ec(Struct_ov000_0217ab8c*, int);
}

extern "C" int IsYesNoWindowOpen_020e28dc(YesNoWindow_020e28dc*);
extern "C" int GetYesNoWindowChoice_020e2918(signed char*);
extern "C" int HighlightTouchedMenuLayoutText_02080dd4(void*, int, int, int, unsigned char*, unsigned char);

struct Struct_ov003_021765b4 {
    YesNoWindow_020e28dc* pYesNoWindow_0_;
    char unknown_4_[Enum_ov003_021765b4_2204 - 0x4];
    Struct_ov000_0217ab8c* pMenuLayout_89c_;
    char unknown_8a0_[Enum_ov003_021765b4_4088 - Enum_ov003_021765b4_2208];
    short* pCursorTextId_ff8_;
    char unknown_ffc_[Enum_ov003_021765b4_4094 - Enum_ov003_021765b4_4092];
    short windowId_ffe_;
    short currentTextId_1000_;
};

// USA: IsShopConfirmPressed_ov003_021765b4
extern "C" ARM unsigned char IsShopConfirmPressed_ov003_021765b4(Struct_ov003_021765b4* shop)
{
    unsigned char isConfirmed = 0;
    if (g_keyManager.TestKeysPressed(0x401))
        isConfirmed = 1;
    if (shop->pYesNoWindow_0_ != 0 && IsYesNoWindowOpen_020e28dc(shop->pYesNoWindow_0_))
    {
        int choice = GetYesNoWindowChoice_020e2918((signed char*)shop->pYesNoWindow_0_);
        if (choice >= 0)
        {
            isConfirmed = 1;
            *shop->pCursorTextId_ff8_ = choice + 2;
        }
    }
    else if (g_touchInput.pressed_ && shop->pCursorTextId_ff8_ != 0)
    {
        int touchX;
        int touchY;
        Struct_ov000_0217ab8c* menuLayout = shop->pMenuLayout_89c_;
        g_touchInput.GetTouchPoint(&touchX, &touchY);
        shop->currentTextId_1000_ = *shop->pCursorTextId_ff8_;
        int touchedTextId = HighlightTouchedMenuLayoutText_02080dd4(menuLayout, shop->windowId_ffe_, (short)touchX, (short)touchY, &isConfirmed, 1);
        if (touchedTextId < 0)
            return 0;
        *shop->pCursorTextId_ff8_ = touchedTextId;
        short cursorTextId = *shop->pCursorTextId_ff8_;
        if (shop->currentTextId_1000_ != cursorTextId)
        {
            menuLayout->cursorTextId_36_ = cursorTextId;
            OpenMenuLayoutWindow_020813ec(menuLayout, shop->windowId_ffe_);
        }
    }
    return isConfirmed;
}
