#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Input/Input.h"

#if defined(jpn)
#define FIRST_SHIFT 0x118
#define SECOND_SHIFT 0x1d8
#define CURSOR_OFFSET 0x2a
#define data_ov003_0217f484 data_ov003_0217e12c
#else
#define FIRST_SHIFT 0
#define SECOND_SHIFT 0
#define CURSOR_OFFSET 0x36
#endif
struct YesNoWindow_020e28dc;

struct Struct_ov003_02160854 {
    char unknown_0_[CURSOR_OFFSET];
    short unknown_36_;
};

struct Struct_ov003_02160854_2 {
    char unknown_0_[0x324 - FIRST_SHIFT];
    Struct_ov003_02160854* pMenuLayout_324_;
    char unknown_328_[0x390 - 0x328];
    YesNoWindow_020e28dc* pYesNoWindow_390_;
    char unknown_394_[0x470 - SECOND_SHIFT - (0x394 - FIRST_SHIFT)];
    short* pCursorTextId_470_;
    short currentTextId_474_;
    char unknown_476_[0x488 - 0x476];
    short activeWindowId_488_;
};

extern "C" int GetResources_0200fb8c(int* gameState);
extern "C" int IsInputCooldownOver_ov017_021a4e70(unsigned char* gameResources);
extern "C" int IsYesNoWindowOpen_020e28dc(YesNoWindow_020e28dc* yesNoWindow);
extern "C" int GetYesNoWindowChoice_020e2918(signed char* yesNoWindow);
extern "C" int HighlightTouchedMenuLayoutText_02080dd4(void* layout, int windowId, int x, int y, unsigned char* isTouchedAgain, unsigned char isRedrawn);

extern "C" {
extern short data_ov003_0217f484[];
extern short gLevelLabelTextFirstIds_ov003_0217f426[];
void HighlightMenuLayoutText_02080558(void* menuLayout, int windowId, int textId, int isExclusive, unsigned char isRedrawn);
void OpenMenuLayoutWindow_020813ec(Struct_ov003_02160854* menuLayout, int windowId);
void SetNameTextSizes_ov003_02160794(void* pattyMenu);
}

// USA: func_ov003_02160854
extern "C" ARM unsigned char func_ov003_02160854(Struct_ov003_02160854_2* arg0) {
    unsigned char var0 = 0;
    unsigned char* var1 = (unsigned char*)GetResources_0200fb8c((int*)GameState::GetInstance());
    if (g_keyManager.TestKeysPressed(0x401)) {
        if (IsInputCooldownOver_ov017_021a4e70(var1)) {
            var0 = 1;
        }
    }

    if (IsYesNoWindowOpen_020e28dc(arg0->pYesNoWindow_390_)) {
        int var2 = GetYesNoWindowChoice_020e2918((signed char*)arg0->pYesNoWindow_390_);
        if (var2 >= 0) {
            var0 = 1;
            *arg0->pCursorTextId_470_ = var2 + 0x2c;
        }
    } else if (g_touchInput.pressed_ && arg0->pCursorTextId_470_ != 0) {
        int var3;
        int var4;
        Struct_ov003_02160854* var5 = arg0->pMenuLayout_324_;
        g_touchInput.GetTouchPoint(&var3, &var4);
        int var6 = HighlightTouchedMenuLayoutText_02080dd4(var5, arg0->activeWindowId_488_, (short)var3, (short)var4, &var0, 0);
        if (var6 < 0)
            return 0;

        int var7 = 0;
#if defined(jpn)
        while (data_ov003_0217f484[var7] >= 0) {
#else
        for (;;) {
#endif
#if defined(jpn)
            short var8 = data_ov003_0217f484[var7++];
#else
            short var8 = data_ov003_0217f484[var7];
#endif
#if !defined(jpn)
            if (var8 < 0)
                break;
#endif
#if !defined(jpn)
            var7++;
#endif
            if (var8 > var6 || var6 > data_ov003_0217f484[var7++])
                continue;
            HighlightMenuLayoutText_02080558(var5, arg0->activeWindowId_488_, (short)(var6 + 4), 0, 0);
            HighlightMenuLayoutText_02080558(var5, arg0->activeWindowId_488_, (short)(var6 + 8), 0, 0);
#if !defined(jpn)
            short var9 = gLevelLabelTextFirstIds_ov003_0217f426[(var7 >> 1) - 1];
            if (var9 < 0)
                continue;
            HighlightMenuLayoutText_02080558(var5, arg0->activeWindowId_488_, (short)(var9 + (var6 - var8)), 0, 0);
#endif
        }

        *arg0->pCursorTextId_470_ = var6;
        short var10 = *arg0->pCursorTextId_470_;
        if (arg0->currentTextId_474_ != var10)
            var5->unknown_36_ = var10;
        OpenMenuLayoutWindow_020813ec(var5, arg0->activeWindowId_488_);
        SetNameTextSizes_ov003_02160794(arg0);
    }
    return var0;
}
