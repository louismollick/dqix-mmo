#include <globaldefs.h>
#include "Input/Input.h"

struct Struct_020e1e4c {
    char unknown_0_[8];
    unsigned char unknown_8_;
};

extern "C" int GetTouchedCanvasEntry_020e1e4c(struct Struct_020e1e4c* canvasWindow);
extern "C" long long _s32_div_f(int arg0, int arg1);

struct YesNoWindow_020e269c {
    char unknown_0_[0x10];
    struct Struct_020e1e4c* pWindow_10_;
    signed char cursorIndex_14_;
    unsigned char choice_15_;
    char unknown_16_;
    unsigned char isTouchSelected_17_;
};

// USA: UpdateYesNoWindowSelection_020e269c
extern "C" ARM void UpdateYesNoWindowSelection_020e269c(struct YesNoWindow_020e269c* yesNoWindow) {
    struct Struct_020e1e4c* var0 = yesNoWindow->pWindow_10_;
    int var1 = var0->unknown_8_;
    int var2 = GetTouchedCanvasEntry_020e1e4c(var0);
    if (var2 >= 0) {
        signed char cursorIndex = yesNoWindow->cursorIndex_14_;
        if (cursorIndex == var2 && yesNoWindow->isTouchSelected_17_) {
            yesNoWindow->choice_15_ = cursorIndex;
        }
        yesNoWindow->isTouchSelected_17_ = 1;
        yesNoWindow->cursorIndex_14_ = var2;
        return;
    }
    if (g_keyManager.TestKeysPressed(0x80)) {
        yesNoWindow->cursorIndex_14_ = (int)(_s32_div_f(yesNoWindow->cursorIndex_14_ + 1, var1) >> 32);
        yesNoWindow->isTouchSelected_17_ = 0;
        return;
    }
    if (g_keyManager.TestKeysPressed(0x40)) {
        signed char cursorIndex = yesNoWindow->cursorIndex_14_;
        yesNoWindow->cursorIndex_14_ = (cursorIndex > 0) ? cursorIndex - 1 : var1 - 1;
        yesNoWindow->isTouchSelected_17_ = 0;
        return;
    }
    if (g_keyManager.TestKeysPressed(1) ||
        g_keyManager.TestKeysPressed(0x400) ||
        g_keyManager.TestKeysPressed(0x200)) {
        yesNoWindow->choice_15_ = yesNoWindow->cursorIndex_14_;
    }
}
