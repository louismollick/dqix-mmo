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
    char unknown_0_[R(0x4f8, 0x4fc)];
    int memberIndex_4fc_;
    char unknown_500_[R(0x56c - 0x4fc, 0x634 - 0x500)];
    unsigned short flags_634_;
};

struct Struct_ov005_02153ba4 {
    short itemId_0_;
    signed char unknown_2_;
    unsigned char unknown_3_;
    void* unknown_4_;
    void* pItemSprite_8_;
    int unknown_c_;
    int unknown_10_;
    int unknown_14_;
    short unknown_18_;
};

struct Struct_ov005_02153954 {
    char unknown_0_[R(0x196c, 0x19f4)];
    char unknown_19f4_[0x2d90 - 0x19f4];
    Struct_ov005_02153ba4 itemSlots_2d90_[24];
    char unknown_3030_[0x3db8 - 0x3030];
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
extern "C" int IsEquipMenuConfirmPressed_ov005_02157190(void* arg0);
extern "C" void PlaceEquipMenuSelectionFrame_ov005_021579ec(Struct_ov005_02153954* equipMenuUI, unsigned int mode, unsigned char selectionIndex);
extern "C" int GetMenuCursorIndex_0205bb84(MenuCursor_0205bb84* cursor);
extern "C" void FillEquipMenuItemGrid_ov005_021555c0(Struct_ov005_02153954* equipMenuUI);
extern "C" int CanChangeMemberEquipment_ov005_02157ae8(Struct_ov005_02153954* equipMenuUI, int memberIndex);
extern "C" int ChangeEquipMenuPage_ov005_021585fc(Struct_ov005_02153954* equipMenuUI, int pageStep);

// USA: func_ov005_0215771c
extern "C" ARM void func_ov005_0215771c(Struct_ov005_02153954* arg0) {
    signed char var0;
    int var1 = arg0->selectionIndex_3dbb_ - 8;
    int var2;
    if (var1 < 4 && g_keyManager.TestKeysPressed(0x40)) {
        SetEquipMenuMode_ov005_0215792c(arg0, 3);
        arg0->selectionIndex_3dbb_ = arg0->unknown_3dbc_;
        PlaceEquipMenuSelectionFrame_ov005_021579ec(arg0, arg0->unknown_3db8_, GetMenuCursorIndex_0205bb84((MenuCursor_0205bb84*)arg0->unknown_19f4_));
        return;
    }
    int var3 = var1 % 4;
    int var4 = 0;
    if (var3 == 0) {
        if (g_keyManager.TestKeysPressed(0x20)) {
            var4 = ChangeEquipMenuPage_ov005_021585fc(arg0, -1);
            arg0->flags_3dcc_ |= 0x20000;
        }
    } else if (var3 == 3 && g_keyManager.TestKeysPressed(0x10)) {
        var4 = ChangeEquipMenuPage_ov005_021585fc(arg0, 1);
        arg0->flags_3dcc_ |= 0x40000;
    }
    if (var4 != 0)
        FillEquipMenuItemGrid_ov005_021555c0(arg0);
    else {
        arg0->flags_3dcc_ &= ~0x20000;
        arg0->flags_3dcc_ &= ~0x40000;
    }
    var2 = GetMenuCursorIndex_0205bb84((MenuCursor_0205bb84*)arg0->unknown_19f4_) + 8;
    var0 = arg0->selectionIndex_3dbb_;
    if (var2 != var0) {
        arg0->selectionIndex_3dbb_ = var2;
        PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 2, 0);
        PlaceEquipMenuSelectionFrame_ov005_021579ec(arg0, arg0->unknown_3db8_, arg0->selectionIndex_3dbb_);
        return;
    }
    if (var2 != var0)
        return;
    GameState::GetInstance();
    Struct_ov005_02153ba4_2* var5 = GetEquipMenu_ov017_021a193c((int*)GetGameResources()->unknown_ptr_array_36fc[3]);
    if (!CanChangeMemberEquipment_ov005_02157ae8(arg0, var5->memberIndex_4fc_))
        return;
    if (!IsEquipMenuConfirmPressed_ov005_02157190(arg0))
        return;
    if (arg0->itemSlots_2d90_[arg0->selectionIndex_3dbb_].itemId_0_ < 0)
        return;
    SetEquipMenuMode_ov005_0215792c(arg0, 5);
    PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 1, 0);
    var5->flags_634_ &= ~1;
    var5->flags_634_ &= ~0x80;
}
