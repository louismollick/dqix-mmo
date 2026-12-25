#if defined(jpn)
#define LOW_REGION(j, u) (j)
#else
#define LOW_REGION(j, u) (u)
#endif
#include <globaldefs.h>
#include "Input/Input.h"

struct Struct_ov005_02153954 {
    char unknown_0_[LOW_REGION(0xee0, 0xee4)];
    char unknown_ee4_[LOW_REGION(0x3d33, 0x3dbb) - LOW_REGION(0xee0, 0xee4)];
    signed char selectionIndex_3dbb_;
    char unknown_3dbc_[LOW_REGION(0x3d54, 0x3ddc) - LOW_REGION(0x3d34, 0x3dbc)];
    unsigned char itemCommandStep_3ddc_;
    unsigned char cursorChange_3ddd_;
    signed char cursorIndex_3dde_;
    unsigned char itemCommandState_3ddf_;
};

struct SoundEffectManager_02108760;
struct Struct_0205c570;
struct TextWindowManager_0205cf1c;
struct TextWindowManager_0205d6a0;

extern "C" char gSoundEffectManager_02108760[];

extern "C" void func_ov005_02159904(Struct_ov005_02153954* arg0);
extern "C" void EnableTouchMenuCursor_0205cef8(void* windowManager);
extern "C" void EnableKeyMenuCursor_0205cf04(void* windowManager);
extern "C" int GetCursorIndex_0205d794(Struct_0205c570* windowManager);
extern "C" int IsEquipMenuConfirmPressed_ov005_02157190(void* arg0);
struct TextWindowManager_0205da38;
extern "C" int IsEntryTouchedAgain_0205da38(struct TextWindowManager_0205da38* windowManager, int arg1);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" void DisableTouchMenuCursor_0205cf10(void* windowManager);
extern "C" void DisableKeyMenuCursor_0205cf1c(TextWindowManager_0205cf1c* windowManager);
extern "C" void CloseTextWindows_0205d6a0(TextWindowManager_0205d6a0* windowManager, int isAll);

// USA: UpdateEquipMenuItemCommandSelection_ov005_02158f80
extern "C" ARM void UpdateEquipMenuItemCommandSelection_ov005_02158f80(Struct_ov005_02153954* equipMenuUI) {
    if (equipMenuUI->itemCommandStep_3ddc_ == 0) {
        func_ov005_02159904(equipMenuUI);
        EnableTouchMenuCursor_0205cef8(equipMenuUI->unknown_ee4_);
        EnableKeyMenuCursor_0205cf04(equipMenuUI->unknown_ee4_);
        equipMenuUI->itemCommandStep_3ddc_++;
    } else if (equipMenuUI->itemCommandStep_3ddc_ == 1) {
        equipMenuUI->cursorIndex_3dde_ = GetCursorIndex_0205d794((Struct_0205c570*)equipMenuUI->unknown_ee4_);
        if (IsEquipMenuConfirmPressed_ov005_02157190(equipMenuUI) | IsEntryTouchedAgain_0205da38((struct TextWindowManager_0205da38*)equipMenuUI->unknown_ee4_, 0x14)) {
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
            DisableTouchMenuCursor_0205cf10(equipMenuUI->unknown_ee4_);
            DisableKeyMenuCursor_0205cf1c((TextWindowManager_0205cf1c*)equipMenuUI->unknown_ee4_);
            CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)equipMenuUI->unknown_ee4_, 0);
            if (equipMenuUI->selectionIndex_3dbb_ >= 0 && equipMenuUI->selectionIndex_3dbb_ < 8) {
                switch (equipMenuUI->cursorIndex_3dde_) {
                case 0:
                    equipMenuUI->itemCommandState_3ddf_ = 1;
                    break;
                case 1:
                    equipMenuUI->itemCommandState_3ddf_ = 3;
                    break;
                case 2:
                    equipMenuUI->itemCommandState_3ddf_ = 4;
                    break;
                }
            } else {
                switch (equipMenuUI->cursorIndex_3dde_) {
                case 0:
                    equipMenuUI->itemCommandState_3ddf_ = 1;
                    break;
                case 1:
                    equipMenuUI->itemCommandState_3ddf_ = 2;
                    break;
                case 2:
                    equipMenuUI->itemCommandState_3ddf_ = 3;
                    break;
                case 3:
                    equipMenuUI->itemCommandState_3ddf_ = 4;
                    break;
                }
            }
            equipMenuUI->itemCommandStep_3ddc_ = 0;
            return;
        }
        if (!g_keyManager.TestKeysPressed(2))
            return;
        DisableTouchMenuCursor_0205cf10(equipMenuUI->unknown_ee4_);
        DisableKeyMenuCursor_0205cf1c((TextWindowManager_0205cf1c*)equipMenuUI->unknown_ee4_);
        CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)equipMenuUI->unknown_ee4_, 0);
        equipMenuUI->itemCommandState_3ddf_ = 4;
        equipMenuUI->itemCommandStep_3ddc_ = 0;
    }
}
