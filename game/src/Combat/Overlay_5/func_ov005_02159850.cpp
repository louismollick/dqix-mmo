#if defined(jpn)
#define R(j,u) (j)
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "Resource/GameResources.h"

struct Struct_ov005_02153954 {
    char unknown_0_[R(0xee0, 0xee4)];
    char unknown_ee4_[R(0x3d33 - 0xee0, 0x3dbb - 0xee4)];
    signed char selectionIndex_3dbb_;
    char unknown_3dbc_[0x3dcc - 0x3dbc];
    unsigned int flags_3dcc_;
    char unknown_3dd0_[0x3ddc - 0x3dd0];
    unsigned char itemCommandStep_3ddc_;
    unsigned char cursorChange_3ddd_;
    signed char cursorIndex_3dde_;
    unsigned char itemCommandState_3ddf_;
};

struct Struct_ov005_02153ba4_2 {
    char unknown_0_[R(0x56c, 0x634)];
    unsigned short flags_634_;
};

struct Struct_ov005_02159850 {
    char unknown_0_[R(0x34f8, 0x3708)];
    int* pEquipMenuTask_3708_;
};

struct TextWindowManager_0205d6a0;

extern "C" Struct_ov005_02153ba4_2* GetEquipMenu_ov017_021a193c(int* equipMenuTask);
extern "C" void CloseTextWindows_0205d6a0(TextWindowManager_0205d6a0* windowManager, int isAll);
extern "C" void SetEquipMenuMode_ov005_0215792c(Struct_ov005_02153954* equipMenuUI, unsigned char mode);

// USA: CloseEquipMenuItemCommand_ov005_02159850
extern "C" ARM void CloseEquipMenuItemCommand_ov005_02159850(Struct_ov005_02153954* equipMenuUI) {
    if (equipMenuUI->itemCommandStep_3ddc_ != 0)
        return;
    CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)equipMenuUI->unknown_ee4_, 1);
    if (equipMenuUI->selectionIndex_3dbb_ >= 0 && equipMenuUI->selectionIndex_3dbb_ < 8)
        SetEquipMenuMode_ov005_0215792c(equipMenuUI, 3);
    else if (equipMenuUI->selectionIndex_3dbb_ >= 8 && equipMenuUI->selectionIndex_3dbb_ < 24)
        SetEquipMenuMode_ov005_0215792c(equipMenuUI, 4);
    equipMenuUI->itemCommandStep_3ddc_ = 0;
    equipMenuUI->cursorIndex_3dde_ = 0;
    equipMenuUI->itemCommandState_3ddf_ = 0;
    Struct_ov005_02153ba4_2* equipMenu = GetEquipMenu_ov017_021a193c(((Struct_ov005_02159850*)GetGameResources())->pEquipMenuTask_3708_);
    equipMenu->flags_634_ |= 0x81;
    equipMenuUI->flags_3dcc_ |= 0xc;
}
