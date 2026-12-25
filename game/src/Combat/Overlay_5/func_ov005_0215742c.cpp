#define R(j,u) (u)
#include <globaldefs.h>
#include "Input/Input.h"

struct SoundEffectManager_02108760;
struct MenuCursor_0205bb84;

struct Struct_ov005_02153954 {
    char unknown_0_[R(0x196c, 0x19f4)];
    char unknown_19f4_[0x3db8 - 0x19f4];
    unsigned char unknown_3db8_;
    unsigned char unknown_3db9_;
    unsigned char unknown_3dba_;
    signed char selectionIndex_3dbb_;
    unsigned char unknown_3dbc_;
    signed char unknown_3dbd_;
    unsigned char unknown_3dbe_;
    signed char unknown_3dbf_;
    signed char unknown_3dc0_;
    char unknown_3dc1_[0x3dcc - 0x3dc1];
    unsigned int flags_3dcc_;
};

extern int gSoundEffectManager_02108760;

extern "C" void SetEquipMenuMode_ov005_0215792c(Struct_ov005_02153954* equipMenuUI, unsigned char mode);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" int IsEquipMenuConfirmPressed_ov005_02157190(void* arg0);
extern "C" void PlaceEquipMenuSelectionFrame_ov005_021579ec(Struct_ov005_02153954* equipMenuUI, unsigned int mode, unsigned char selectionIndex);
extern "C" int GetMenuCursorIndex_0205bb84(MenuCursor_0205bb84* cursor);
extern "C" int SelectEquipMenuCategory_ov005_02158560(Struct_ov005_02153954* equipMenuUI, unsigned char categoryIndex, int isSilent);
extern "C" void FillEquipMenuItemGrid_ov005_021555c0(Struct_ov005_02153954* equipMenuUI);

// USA: func_ov005_0215742c
extern "C" ARM void func_ov005_0215742c(Struct_ov005_02153954* arg0) {
    if (g_keyManager.TestKeysPressed(0x80)) {
        SetEquipMenuMode_ov005_0215792c(arg0, 3);
        arg0->selectionIndex_3dbb_ = arg0->unknown_3dbc_;
        if (g_keyManager.TestKeysPressed(0x80))
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 2, 0);
        else if (IsEquipMenuConfirmPressed_ov005_02157190(arg0))
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 1, 0);
        PlaceEquipMenuSelectionFrame_ov005_021579ec(arg0, arg0->unknown_3db8_, arg0->selectionIndex_3dbb_);
        return;
    }
    if (!SelectEquipMenuCategory_ov005_02158560(arg0, GetMenuCursorIndex_0205bb84((MenuCursor_0205bb84*)arg0->unknown_19f4_), 0))
        return;
    arg0->flags_3dcc_ |= 0x100;
    PlaceEquipMenuSelectionFrame_ov005_021579ec(arg0, arg0->unknown_3db8_, arg0->unknown_3dbc_);
    FillEquipMenuItemGrid_ov005_021555c0(arg0);
}
