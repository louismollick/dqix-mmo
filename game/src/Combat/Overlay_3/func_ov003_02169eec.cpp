#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Input/Input.h"

#if defined(jpn)
enum { Enum_ov003_02169eec_228 = 0xe0, Enum_ov003_02169eec_8 = 12, Enum_ov003_02169eec_0 = 1, Enum_ov003_02169eec_312 = 0x134 };
#else
enum { Enum_ov003_02169eec_228 = 0xe4, Enum_ov003_02169eec_8 = 8, Enum_ov003_02169eec_0 = 0, Enum_ov003_02169eec_312 = 0x138 };
#endif

struct Struct_0205bbcc;
struct MenuCursor_0205ba68;
struct MenuCursor_0205bacc;
struct MenuCursor_0205bcdc;
struct Struct_0205bd58;
struct Struct_ov003_02169eec_2;
struct TextWindowManager_0205d81c;
struct Struct_0205bc2c;
struct MenuCursor_0205bd04;
struct Struct_0205bc10;
struct Struct_0205c570;
struct KeyMenuCursor_0205bf3c;
struct MenuCursor_0205bb84;
struct Struct_02000c9c_8;
struct SoundEffectManager_02108760;
struct TextWindowManager_0205cf1c;

extern "C" void func_ov003_02169594(void* arg0);
extern "C" void func_ov003_021696f4(void* arg0, int arg1);
extern "C" int func_ov003_02169674(void* arg0, int arg1, int arg2, void* arg3);
extern "C" void SetMenuCursorIndex_0205bb04(void* cursor, int index);
extern "C" int UpdateKeyMenuCursor_0205bf58(void* cursor, int ticks);

extern "C" void EnableTouchMenuCursor_0205cef8(void* windowManager);
extern "C" void EnableKeyMenuCursor_0205cf04(void* windowManager);
extern "C" void InitTouchMenuCursor_0205bbcc(Struct_0205bbcc* cursor);
extern "C" void SetMenuCursorGrid_0205ba68(MenuCursor_0205ba68* cursor, int columnCount, int rowCount, int isRowMajor);
extern "C" void SetMenuCursorItemCount_0205bacc(MenuCursor_0205bacc* cursor, int itemCount);
extern "C" void SetTouchMenuCursorIndex_0205bcdc(MenuCursor_0205bcdc* cursor, int index);
extern "C" void func_0205bd58(Struct_0205bd58* arg0, int arg1, int arg2, int arg3, int arg4, int arg5);
extern "C" void func_ov003_0216a85c(Struct_ov003_02169eec_2* arg0);
extern "C" unsigned char* GetCursorTextWindow_0205d8c4(TextWindowManager_0205d81c* windowManager);
extern "C" void GetTextWindowEntryRectArrays_0204f138(unsigned char* textWindow, unsigned char** outXs, unsigned char** outYs, unsigned char** outWidths,
                              unsigned char** outHeights);
extern "C" void SetMenuCursorTouchedIndex_0205bc24(void* cursor, int index);
extern "C" int UpdateTouchMenuCursor_0205bc2c(Struct_0205bc2c*, int);
extern "C" int GetTouchedMenuCursorIndex_0205bd04(MenuCursor_0205bd04* cursor);
extern "C" int GetMenuCursorItemCount_0205bafc(void* cursor);
extern "C" void func_ov003_02169658(void* arg0);
extern "C" void ResetTouchMenuCursorInput_0205bc10(Struct_0205bc10* cursor);
extern "C" int GetCursorIndex_0205d794(Struct_0205c570* windowManager);
extern "C" void func_ov003_021694b8(void* arg0, int arg1);
extern "C" void ResetKeyMenuCursorInput_0205bf3c(KeyMenuCursor_0205bf3c* cursor);
extern "C" int GetMenuCursorIndex_0205bb84(MenuCursor_0205bb84* cursor);
extern "C" int func_0200fb08(Struct_02000c9c_8* arg0);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" void DisableTouchMenuCursor_0205cf10(void* windowManager);
extern "C" void DisableKeyMenuCursor_0205cf1c(TextWindowManager_0205cf1c* windowManager);

extern unsigned char gConfirmCancelTouchSpansByLanguage_ov003_0217f544[];
extern unsigned char data_ov003_0217f545[];
extern unsigned char data_ov003_0217f546[];
extern unsigned char data_ov003_0217f547[];
extern unsigned char data_ov003_0217f548[];
extern SoundEffectManager_02108760 gSoundEffectManager_02108760;

struct Struct_ov003_02169674 {
    short originX_0_;
    short originY_2_;
    signed char entryCount_4_;
    char unknown_5_;
    short* pEntryXs_8_;
    short* pEntryYs_c_;
    short* pEntryWidths_10_;
    short* pEntryHeights_14_;
};

struct Struct_ov003_02169eec {
    char unknown_0_[Enum_ov003_02169eec_228];
    char windowManager_e4_[0x179 - 0xe4];
    unsigned char isKeyMenuCursorEnabled_179_;
    char unknown_17a_[0x4e9 - 0x17a];
    unsigned char inputStep_4e9_;
    unsigned char cursorChange_4ea_;
    char unknown_4eb_[3];
    signed char digitCursorIndex_4ee_;
    signed char digits_4ef_[4];
    signed char maxDigits_4f3_[4];
    char unknown_4f7_;
    unsigned int maxGoldAmount_4f8_;
    char digitKeyCursor_4fc_[0x53c - 0x4fc];
    char arrowTouchCursor_53c_[4];
    int arrowPageCount_540_;
    char unknown_544_[0x574 - 0x544];
    short arrowCursorOriginX_574_;
    short arrowCursorOriginY_576_;
    char unknown_578_[0x588 - 0x578];
    unsigned char isArrowTouchedAgain_588_;
    char unknown_589_[3];
    short arrowRects_58c_[8];
    signed char digitStep_59c_;
    unsigned char isArrowHeld_59d_;
    signed char repeatTimer_59e_;
    char unknown_59f_;
    unsigned int goldAmount_5a0_;
    char unknown_5a4_[2];
    unsigned char isUpArrowPressed_5a6_;
    unsigned char isDownArrowPressed_5a7_;
    Struct_ov003_02169674 arrowTouchArea_5a8_;
    Struct_ov003_02169674 digitTouchArea_5c0_;
};

static inline short inline_ov003_02169eec(Struct_ov003_02169eec* arg0) {
    return arg0->digitTouchArea_5c0_.originX_0_;
}
static inline short inline_ov003_02169eec_2(Struct_ov003_02169eec* arg0) {
    return arg0->digitTouchArea_5c0_.originY_2_;
}
static inline short* inline_02000c9c_11(Struct_ov003_02169eec* arg0) {
    return arg0->digitTouchArea_5c0_.pEntryYs_c_;
}

static inline short inline_ov003_02169eec_3(unsigned char* arg0) {
    return *(short*)(arg0 + 0xac);
}
static inline short inline_ov003_02169eec_4(unsigned char* arg0) {
    return *(short*)(arg0 + 0xae);
}

// USA: RunBankAmountEntry_ov003_02169eec
extern "C" ARM int RunBankAmountEntry_ov003_02169eec(Struct_ov003_02169eec* bank, unsigned int ticks) {
    int touchX;
    int touchY;
    int buttonTouchX;
    int buttonTouchY;

    if (bank->inputStep_4e9_ == 0) {
        func_ov003_02169594(bank);
        EnableTouchMenuCursor_0205cef8(bank->windowManager_e4_);
        EnableKeyMenuCursor_0205cf04(bank->windowManager_e4_);
        func_ov003_021696f4(bank, bank->digitCursorIndex_4ee_);
        InitTouchMenuCursor_0205bbcc((Struct_0205bbcc*)bank->arrowTouchCursor_53c_);
        SetMenuCursorGrid_0205ba68((MenuCursor_0205ba68*)bank->arrowTouchCursor_53c_, 1, 2, 0);
        bank->arrowPageCount_540_ = 1;
        SetMenuCursorItemCount_0205bacc((MenuCursor_0205bacc*)bank->arrowTouchCursor_53c_, 2);
        SetTouchMenuCursorIndex_0205bcdc((MenuCursor_0205bcdc*)bank->arrowTouchCursor_53c_, 0);
        bank->arrowRects_58c_[0] = 0;
        bank->arrowRects_58c_[1] = 0;
        bank->arrowRects_58c_[2] = 0;
        bank->arrowRects_58c_[3] = 0x10;
        bank->arrowRects_58c_[4] = Enum_ov003_02169eec_8;
        bank->arrowRects_58c_[5] = Enum_ov003_02169eec_8;
        bank->arrowRects_58c_[6] = 0x10;
        bank->arrowRects_58c_[7] = 0x10;
        func_0205bd58((Struct_0205bd58*)bank->arrowTouchCursor_53c_, 2, (int)&bank->arrowRects_58c_[0], (int)&bank->arrowRects_58c_[2],
                          (int)&bank->arrowRects_58c_[4], (int)&bank->arrowRects_58c_[6]);
        func_ov003_0216a85c((Struct_ov003_02169eec_2*)&bank->arrowTouchArea_5a8_);
        bank->arrowTouchArea_5a8_.entryCount_4_ = 2;
        bank->arrowTouchArea_5a8_.pEntryXs_8_ = &bank->arrowRects_58c_[Enum_ov003_02169eec_0];
        bank->arrowTouchArea_5a8_.pEntryYs_c_ = &bank->arrowRects_58c_[2];
        bank->arrowTouchArea_5a8_.pEntryWidths_10_ = &bank->arrowRects_58c_[4];
        bank->arrowTouchArea_5a8_.pEntryHeights_14_ = &bank->arrowRects_58c_[6];
        func_ov003_0216a85c((Struct_ov003_02169eec_2*)&bank->digitTouchArea_5c0_);
        unsigned char* cursorWindow = GetCursorTextWindow_0205d8c4((TextWindowManager_0205d81c*)bank->windowManager_e4_);
        short tileX = inline_ov003_02169eec_3(cursorWindow);
        short tileY = inline_ov003_02169eec_4(cursorWindow);
        bank->digitTouchArea_5c0_.originX_0_ = tileX << 3;
        bank->digitTouchArea_5c0_.originY_2_ = tileY << 3;
        bank->digitTouchArea_5c0_.entryCount_4_ = 4;
        GetTextWindowEntryRectArrays_0204f138(cursorWindow, (unsigned char**)&bank->digitTouchArea_5c0_.pEntryXs_8_, (unsigned char**)&bank->digitTouchArea_5c0_.pEntryYs_c_,
                                 (unsigned char**)&bank->digitTouchArea_5c0_.pEntryWidths_10_, (unsigned char**)&bank->digitTouchArea_5c0_.pEntryHeights_14_);
        bank->inputStep_4e9_++;
    } else if (bank->inputStep_4e9_ == 1) {
        signed char digitCursorIndex;
        signed char* digits = bank->digits_4ef_;
        digitCursorIndex = bank->digitCursorIndex_4ee_;
        if (g_touchInput.pressed_ != 0 || (g_touchInput.isRepeatValid_ != 0 && g_touchInput.currentReading_.isHeld != 0) ||
            g_touchInput.released_ != 0) {
            g_touchInput.GetTouchPoint(&touchX, &touchY);
            int hasFrame = (GetCursorTextWindow_0205d8c4((TextWindowManager_0205d81c*)bank->windowManager_e4_)[0xc5] & 2) != 0;
            unsigned char isArrowTouched = 0;
            if (g_touchInput.pressed_ != 0) {
                short digitsX = inline_ov003_02169eec(bank);
                short digitsY = inline_ov003_02169eec_2(bank);
                int digitColumn = bank->digitCursorIndex_4ee_;
#if defined(jpn)
                short arrowsX = (short)(digitsX + bank->digitTouchArea_5c0_.pEntryXs_8_[digitColumn]);
                short arrowsY = (short)(digitsY + bank->digitTouchArea_5c0_.pEntryYs_c_[digitColumn]);
                if (hasFrame == 0) {
                    arrowsX = (short)(arrowsX - 1);
                    arrowsY = (short)(arrowsY - 10);
                }
#else
                short arrowsX = (short)(digitsX + (digitColumn * 8 + 0x24));
                short arrowsY = (short)(digitsY + bank->digitTouchArea_5c0_.pEntryYs_c_[digitColumn]);
                if (hasFrame == 0) {
                    arrowsY = (short)(arrowsY - 10);
                }
#endif
                bank->arrowCursorOriginX_574_ = arrowsX;
                bank->arrowCursorOriginY_576_ = arrowsY;
                bank->arrowTouchArea_5a8_.originX_0_ = arrowsX;
                bank->arrowTouchArea_5a8_.originY_2_ = arrowsY;
                SetMenuCursorTouchedIndex_0205bc24(bank->arrowTouchCursor_53c_, func_ov003_02169674(bank, touchX, touchY, &bank->arrowTouchArea_5a8_));
                if (func_ov003_02169674(bank, touchX, touchY, &bank->arrowTouchArea_5a8_) >= 0) {
                    isArrowTouched = 1;
                    if (UpdateTouchMenuCursor_0205bc2c((Struct_0205bc2c*)bank->arrowTouchCursor_53c_, ticks) != 0) {
                        bank->isArrowHeld_59d_ = isArrowTouched;
                        bank->cursorChange_4ea_ = 2;
                        bank->repeatTimer_59e_ = 0x14;
                        int touchedArrowIndex = GetTouchedMenuCursorIndex_0205bd04((MenuCursor_0205bd04*)bank->arrowTouchCursor_53c_);
                        int digitValueCount = (signed char)GetMenuCursorItemCount_0205bafc(bank->digitKeyCursor_4fc_);
                        if (touchedArrowIndex == 0) {
                            digits[digitCursorIndex]++;
                            signed char raisedDigit = digits[digitCursorIndex];
                            if (raisedDigit == digitValueCount) {
                                digits[digitCursorIndex] = 0;
                            }
                            bank->digitStep_59c_ = 1;
                            bank->isUpArrowPressed_5a6_ = 1;
                            bank->isDownArrowPressed_5a7_ = 0;
                        } else if (touchedArrowIndex == 1) {
                            digits[digitCursorIndex]--;
                            if (digits[digitCursorIndex] == -1) {
                                digits[digitCursorIndex] = digitValueCount - 1;
                            }
                            bank->digitStep_59c_ = -1;
                            bank->isUpArrowPressed_5a6_ = 0;
                            bank->isDownArrowPressed_5a7_ = 1;
                        }
                    }
                }
            } else {
                int isTouchHeld = (g_touchInput.isRepeatValid_ != 0 && g_touchInput.currentReading_.isHeld != 0);
                unsigned char isRepeatValid = g_touchInput.isRepeatValid_;
                if (!(isTouchHeld == 0 && g_touchInput.released_ == 0)) {
                    if (bank->isArrowHeld_59d_ != 0) {
                        isArrowTouched = 1;
                        if (isRepeatValid != 0 && g_touchInput.currentReading_.isHeld != 0) {
                            if (ticks < (unsigned int)bank->repeatTimer_59e_) {
                                bank->repeatTimer_59e_ -= ticks;
                            } else {
                                bank->repeatTimer_59e_ = 10;
                                digits[digitCursorIndex] += bank->digitStep_59c_;
                                signed char repeatValueCount = GetMenuCursorItemCount_0205bafc(bank->digitKeyCursor_4fc_);
                                if (digits[digitCursorIndex] > repeatValueCount - 1) {
                                    digits[digitCursorIndex] = repeatValueCount - 1;
                                }
                                if (digits[digitCursorIndex] < 0) {
                                    digits[digitCursorIndex] = 0;
                                }
                                bank->cursorChange_4ea_ = 2;
                            }
                        }
                        if (g_touchInput.released_ != 0) {
                            if (bank->isArrowTouchedAgain_588_ != 0) {
                                bank->cursorChange_4ea_ = 4;
                            } else {
                                bank->cursorChange_4ea_ = 3;
                            }
                            func_ov003_02169658(bank);
                            ResetTouchMenuCursorInput_0205bc10((Struct_0205bc10*)bank->arrowTouchCursor_53c_);
                        }
                    }
                }
            }
            if (isArrowTouched == 0) {
                int previousTouchCursorIndex = GetCursorIndex_0205d794((Struct_0205c570*)bank->windowManager_e4_);
                bank->isKeyMenuCursorEnabled_179_ = 0;
                func_ov003_021694b8(bank, ticks);
                bank->isKeyMenuCursorEnabled_179_ = 1;
                int touchCursorIndex = GetCursorIndex_0205d794((Struct_0205c570*)bank->windowManager_e4_);
                if (previousTouchCursorIndex != touchCursorIndex) {
                    func_ov003_021696f4(bank, touchCursorIndex);
                }
            }
            if (hasFrame != 0 && g_touchInput.released_ != 0) {
                if (func_ov003_02169674(bank, touchX, touchY, &bank->digitTouchArea_5c0_) < 0) {
                    bank->cursorChange_4ea_ = 3;
                }
            }
        } else {
            if (g_keyManager.TestKeysHeld(0x40) || g_keyManager.TestKeysPressed(0x40) ||
                g_keyManager.TestKeysReleased(0x40) || g_keyManager.TestKeysHeld(0x80) ||
                g_keyManager.TestKeysPressed(0x80) ||
                g_keyManager.TestKeysReleased(0x80)) {
                ResetKeyMenuCursorInput_0205bf3c((KeyMenuCursor_0205bf3c*)((char*)bank + Enum_ov003_02169eec_312));
                int previousDigit = digits[digitCursorIndex];
                int keyValueCount = GetMenuCursorItemCount_0205bafc(bank->digitKeyCursor_4fc_);
                SetMenuCursorIndex_0205bb04(bank->digitKeyCursor_4fc_, keyValueCount - 1 - digits[digitCursorIndex]);
                if (UpdateKeyMenuCursor_0205bf58(bank->digitKeyCursor_4fc_, ticks) != 0) {
                    digits[digitCursorIndex] = keyValueCount - 1 - GetMenuCursorIndex_0205bb84((MenuCursor_0205bb84*)bank->digitKeyCursor_4fc_);
                    if (previousDigit != digits[digitCursorIndex]) {
                        bank->cursorChange_4ea_ = 1;
                    }
                }
            } else {
                int previousKeyCursorIndex = GetCursorIndex_0205d794((Struct_0205c570*)bank->windowManager_e4_);
                func_ov003_021694b8(bank, ticks);
                int keyCursorIndex = GetCursorIndex_0205d794((Struct_0205c570*)bank->windowManager_e4_);
                if (previousKeyCursorIndex != keyCursorIndex) {
                    func_ov003_021696f4(bank, keyCursorIndex);
                }
                if (g_keyManager.TestKeysPressed(0x10) && bank->digitCursorIndex_4ee_ == 3) {
                    for (int i = 0; i < 4; i++) {
                        bank->digits_4ef_[i] = 0;
                    }
                    bank->cursorChange_4ea_ = 1;
                } else if (g_keyManager.TestKeysPressed(0x20) && bank->digitCursorIndex_4ee_ == 0) {
                    for (int i = 0; i < 4; i++) {
                        bank->digits_4ef_[i] = bank->maxDigits_4f3_[i];
                    }
                    bank->cursorChange_4ea_ = 1;
                }
            }
        }

        bank->digitCursorIndex_4ee_ = GetCursorIndex_0205d794((Struct_0205c570*)bank->windowManager_e4_);
        unsigned int enteredAmount = 0;
        unsigned int placeValue = 1000;
        for (int i = 3; i >= 0; i--) {
            enteredAmount += placeValue * bank->digits_4ef_[i];
            placeValue *= 10;
        }
        if (enteredAmount > bank->maxGoldAmount_4f8_) {
            for (int i = 0; i < 4; i++) {
                bank->digits_4ef_[i] = bank->maxDigits_4f3_[i];
            }
        }

        int isConfirmed = 0;
        int isCancelled = 0;
        if (g_touchInput.pressed_ != 0) {
            g_touchInput.GetTouchPoint(&buttonTouchX, &buttonTouchY);
            if (buttonTouchY >= 0x60 && buttonTouchY < 0x6b) {
#if defined(jpn)
                short confirmLeft = 0x8f;
                short confirmRight = 0xbb;
                short cancelLeft = 0xc8;
                short cancelRight = 0xec;
#else
                int language = func_0200fb08((Struct_02000c9c_8*)GameState::GetInstance());
                short confirmLeft = 0x8f;
                short confirmRight = 0xba;
                short cancelLeft = 0xc5;
                short cancelRight = 0xed;
                for (int i = 0; i < 5; i++) {
                    if (language == gConfirmCancelTouchSpansByLanguage_ov003_0217f544[i * 5]) {
                        confirmLeft = data_ov003_0217f545[i * 5] - 1;
                        confirmRight = data_ov003_0217f546[i * 5] + confirmLeft + 2;
                        cancelLeft = data_ov003_0217f547[i * 5] - 1;
                        cancelRight = data_ov003_0217f548[i * 5] + cancelLeft + 2;
                        break;
                    }
                }
#endif
                if (buttonTouchX >= confirmLeft && buttonTouchX < confirmRight) {
                    isConfirmed = 1;
                } else if (buttonTouchX >= cancelLeft && buttonTouchX < cancelRight) {
                    isCancelled = 1;
                    PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, isCancelled, 0);
                }
            }
        }
        int isAPressed = g_keyManager.TestKeysPressed(1);
        int isXPressed = g_keyManager.TestKeysPressed(0x400);
        if ((isAPressed | isXPressed) != 0) {
            isConfirmed = 1;
        } else if (g_keyManager.TestKeysPressed(2) != 0) {
            isCancelled = 1;
        }
        if (isConfirmed != 0) {
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
            unsigned int confirmedPlaceValue = 1000;
            for (int i = 3; i >= 0; i--) {
                bank->goldAmount_5a0_ += confirmedPlaceValue * bank->digits_4ef_[i];
                confirmedPlaceValue *= 10;
            }
            DisableTouchMenuCursor_0205cf10(bank->windowManager_e4_);
            DisableKeyMenuCursor_0205cf1c((TextWindowManager_0205cf1c*)bank->windowManager_e4_);
            bank->inputStep_4e9_ = 0;
            return bank->goldAmount_5a0_ == 0 ? -2 : 0;
        }
        if (isCancelled != 0) {
            DisableTouchMenuCursor_0205cf10(bank->windowManager_e4_);
            DisableKeyMenuCursor_0205cf1c((TextWindowManager_0205cf1c*)bank->windowManager_e4_);
            bank->inputStep_4e9_ = 0;
            return -2;
        }
    }
    return -1;
}
