#if defined(jpn)
#define R(j,u) (j)
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include <GameState/GameState.h>
#include "Input/Input.h"
#include "Resource/GameResources.h"

struct SoundEffectManager_02108760;
struct MenuCursor_0205bb84;

struct Struct_ov005_02153ba4_2 {
    char unknown_0_[R(0x56c, 0x634)];
    unsigned short flags_634_;
};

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
extern "C" Struct_ov005_02153ba4_2* GetEquipMenu_ov017_021a193c(int* equipMenuTask);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" int UpdateKeyMenuCursor_0205bf58(void* cursor, int ticks);
extern "C" int GetMenuCursorIndex_0205bb84(MenuCursor_0205bb84* cursor);
extern "C" void func_ov005_0215742c(Struct_ov005_02153954* arg0);
extern "C" void UpdateEquipMenuEquippedItemSelection_ov005_0215751c(Struct_ov005_02153954* equipMenuUI);
extern "C" void func_ov005_0215771c(Struct_ov005_02153954* arg0);

// USA: UpdateEquipMenuItemSelection_ov005_0215730c
extern "C" ARM void UpdateEquipMenuItemSelection_ov005_0215730c(Struct_ov005_02153954* equipMenuUI) {
    if (g_keyManager.TestKeysPressed(2)) {
        SetEquipMenuMode_ov005_0215792c(equipMenuUI, 1);
        Struct_ov005_02153ba4_2* equipMenu = GetEquipMenu_ov017_021a193c((int*)GetGameResources()->unknown_ptr_array_36fc[3]);
        equipMenu->flags_634_ |= 0x800;
        PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 0x1b, 0);
        return;
    }
    if (g_keyManager.TestKeysPressed(4)) {
        if (equipMenuUI->unknown_3db8_ == 2 || equipMenuUI->unknown_3db8_ == 3 || equipMenuUI->unknown_3db8_ == 4) {
            SetEquipMenuMode_ov005_0215792c(equipMenuUI, 7);
            equipMenuUI->flags_3dcc_ |= 0x80000;
            return;
        }
    }
    int tickCount = GameState::GetInstance()->GetTickCount();
    if (tickCount == 0)
        tickCount = 1;
    UpdateKeyMenuCursor_0205bf58(equipMenuUI->unknown_19f4_, tickCount);
    GetMenuCursorIndex_0205bb84((MenuCursor_0205bb84*)equipMenuUI->unknown_19f4_);
    switch (equipMenuUI->unknown_3db8_) {
    case 2:
        func_ov005_0215742c(equipMenuUI);
        return;
    case 3:
        UpdateEquipMenuEquippedItemSelection_ov005_0215751c(equipMenuUI);
        return;
    case 4:
        func_ov005_0215771c(equipMenuUI);
        return;
    }
}
