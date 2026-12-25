#include <globaldefs.h>
#include "Input/Input.h"

struct Struct_ov003_0215f000_2 {
    short x_0_;
    short y_2_;
    char unknown_4_[0xc - 4];
    unsigned char layoutMask_c_;
    unsigned char unknown_d_;
    unsigned char sizeType_e_;
    char unknown_f_;
    short keyId_10_;
    char unknown_12_[0x14 - 0x12];
};

struct Struct_ov003_0215f000 {
    struct Struct_ov003_0215f000_2* pKeys_0_;
    char unknown_4_[2];
    short keyCount_6_;
};

struct Struct_ov003_0215e8f4 {
    struct Struct_ov003_0215f000_2* pSelectedKey_0_;
    struct Struct_ov003_0215f000* pKeyList_4_;
    char unknown_8_[0x18 - 8];
    int repeatTimer_18_;
    unsigned short repeatedKey_1c_;
    unsigned char activeLayout_1e_;
    char unknown_1f_[0x22 - 0x1f];
    unsigned char isLButtonEnabled_22_;
    unsigned char isBButtonDeleteEnabled_23_;
    unsigned char isKeyRepeatEnabled_24_;
};

struct Struct_ov003_0215e930;

extern "C" struct Struct_ov003_0215e930* func_ov003_0215e8f4(struct Struct_ov003_0215e8f4* arg0);
extern "C" int func_ov003_0215e930(struct Struct_ov003_0215e930* arg0, short arg1, signed char* arg2, signed char* arg3);
extern "C" void func_ov003_0215e9ec(struct Struct_ov003_0215e8f4* arg0, int arg1, int arg2);
extern "C" int func_ov003_0215ef54(struct Struct_ov003_0215e8f4* arg0);
extern "C" int func_ov003_0215eeb8(struct Struct_ov003_0215e8f4* arg0);
extern "C" void GetButtonSize_ov003_0215ec68(int sizeType, short* width, short* height);

// USA: UpdateKeyboard_ov003_0215f000
extern "C" ARM int UpdateKeyboard_ov003_0215f000(struct Struct_ov003_0215e8f4* keyboard, int ticks) {
    struct Struct_ov003_0215f000_2* previousKey = keyboard->pSelectedKey_0_;
    int i;
    short keyCount;
    struct Struct_ov003_0215f000_2* touchedKey;
    unsigned char activeLayout;
    int keyboardEvent;

    if (keyboard->pSelectedKey_0_ == 0) {
        keyboardEvent = 0;
        keyboard->repeatTimer_18_ = 0;
        keyboard->repeatedKey_1c_ = 0;
    } else {
        if (g_keyManager.TestKeysPressed(0x40)) {
            func_ov003_0215e9ec(keyboard, 0, -1);
            keyboard->repeatTimer_18_ = 0x14;
            keyboard->repeatedKey_1c_ = 0x40;
        } else if (g_keyManager.TestKeysPressed(0x80)) {
            func_ov003_0215e9ec(keyboard, 0, 1);
            keyboard->repeatTimer_18_ = 0x14;
            keyboard->repeatedKey_1c_ = 0x80;
        } else if (g_keyManager.TestKeysPressed(0x20)) {
            func_ov003_0215e9ec(keyboard, -1, 0);
            keyboard->repeatTimer_18_ = 0x14;
            keyboard->repeatedKey_1c_ = 0x20;
        } else if (g_keyManager.TestKeysPressed(0x10)) {
            func_ov003_0215e9ec(keyboard, 1, 0);
            keyboard->repeatTimer_18_ = 0x14;
            keyboard->repeatedKey_1c_ = 0x10;
        }

        if (keyboard->isKeyRepeatEnabled_24_) {
            unsigned short repeatedKey = keyboard->repeatedKey_1c_;
            if (repeatedKey != 0 && g_keyManager.TestKeysHeld(0xf0)) {
                int remainingTicks = keyboard->repeatTimer_18_ - ticks;
                if (remainingTicks <= 0) {
                    remainingTicks = 10;
                    switch (repeatedKey) {
                    case 0x40:
                        func_ov003_0215e9ec(keyboard, 0, -1);
                        break;
                    case 0x80:
                        func_ov003_0215e9ec(keyboard, 0, 1);
                        break;
                    case 0x20:
                        func_ov003_0215e9ec(keyboard, -1, 0);
                        break;
                    case 0x10:
                        func_ov003_0215e9ec(keyboard, 1, 0);
                        break;
                    }
                    if (keyboard->isKeyRepeatEnabled_24_) {
                        signed char newRow;
                        signed char newColumn;
                        signed char previousRow;
                        signed char previousColumn;
                        struct Struct_ov003_0215e930* keyGrid = func_ov003_0215e8f4(keyboard);
                        struct Struct_ov003_0215f000_2* newKey = keyboard->pSelectedKey_0_;
                        if (func_ov003_0215e930(keyGrid, previousKey->keyId_10_, &previousColumn, &previousRow) == 0
                            && func_ov003_0215e930(keyGrid, newKey->keyId_10_, &newColumn, &newRow) == 0) {
                            switch (repeatedKey) {
                            case 0x40:
                                if (previousRow < newRow) keyboard->pSelectedKey_0_ = previousKey;
                                break;
                            case 0x80:
                                if (previousRow > newRow) keyboard->pSelectedKey_0_ = previousKey;
                                break;
                            case 0x20:
                                if (previousColumn < newColumn) keyboard->pSelectedKey_0_ = previousKey;
                                break;
                            case 0x10:
                                if (previousColumn > newColumn) keyboard->pSelectedKey_0_ = previousKey;
                                break;
                            }
                        }
                    }
                }
                keyboard->repeatTimer_18_ = remainingTicks;
            } else {
                keyboard->repeatTimer_18_ = 0;
                keyboard->repeatedKey_1c_ = 0;
            }
        }
        if (previousKey == keyboard->pSelectedKey_0_) {
            keyboardEvent = 0;
        } else {
            keyboardEvent = 1;
        }
    }

    if (keyboardEvent == 0) {
        unsigned char isLButtonEnabled = keyboard->isLButtonEnabled_22_;
        unsigned char isBButtonDeleteEnabled = keyboard->isBButtonDeleteEnabled_23_;
        if (g_keyManager.TestKeysPressed(1)
            || (isLButtonEnabled && g_keyManager.TestKeysPressed(0x200))) {
            keyboardEvent = func_ov003_0215ef54(keyboard);
        } else if (isBButtonDeleteEnabled && g_keyManager.TestKeysPressed(2)) {
            keyboardEvent = func_ov003_0215eeb8(keyboard);
        } else {
            keyboardEvent = 0;
        }

        if (keyboardEvent == 0) {
            activeLayout = keyboard->activeLayout_1e_;
            if (g_touchInput.pressed_) {
                int touchY;
                int touchX;
                g_touchInput.GetTouchPoint(&touchX, &touchY);
                struct Struct_ov003_0215f000* keyList = keyboard->pKeyList_4_;
                touchedKey = keyList->pKeys_0_;
                keyCount = keyList->keyCount_6_;
                for (i = 0; i < keyCount; i++, touchedKey++) {
                    if (touchedKey->layoutMask_c_ & activeLayout) {
                        short buttonHeight;
                        short buttonWidth;
                        GetButtonSize_ov003_0215ec68(touchedKey->sizeType_e_, &buttonWidth, &buttonHeight);
                        if (touchedKey->y_2_ <= touchY && touchY < touchedKey->y_2_ + buttonHeight && touchedKey->x_0_ <= touchX && touchX < touchedKey->x_0_ + buttonWidth) {
                            goto found;
                        }
                    }
                }
            }
            touchedKey = 0;
        found:
            if (touchedKey != 0) {
                keyboard->pSelectedKey_0_ = touchedKey;
                keyboardEvent = func_ov003_0215ef54(keyboard);
            }
        }
    }
    return keyboardEvent;
}
