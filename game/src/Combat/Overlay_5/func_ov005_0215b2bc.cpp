#include <globaldefs.h>
#include <GameState/GameState.h>
#include <Resource/Brightness.h>
#include "Resource/GameResources.h"
#include "Input/Input.h"

struct Struct_ov005_0215b2bc_2 {
#if defined(jpn)
    char unknown_0_[0x4f8];
#else
    char unknown1_0_[0x4fc];
#endif
    int memberIndex_4fc_;
};

struct SoundEffectManager_02108760;
extern SoundEffectManager_02108760 gSoundEffectManager_02108760;

struct Struct_ov005_02156ecc_2;
struct Struct_ov005_02156ecc;
extern "C" void func_ov005_02157174(Struct_ov005_02156ecc*, Struct_ov005_02156ecc_2*);

struct MenuCursor_0205bb84;
extern "C" int GetMenuCursorIndex_0205bb84(MenuCursor_0205bb84*);
extern "C" int UpdateKeyMenuCursor_0205bf58(void*, int);
extern "C" int IsEquipMenuConfirmPressed_ov005_02157190(void*);
extern "C" char* GetEquipMenu_ov017_021a193c(int*);
extern "C" void ShowSelectedEquipItemInfo_ov005_021551fc(char*, int, int);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760*, int, int);
extern "C" void FillEquipMenuItemGrid_ov005_021555c0(void*);
extern "C" void SetEquipMenuMode_ov005_0215792c(void*, unsigned char);
extern "C" unsigned char FindEquipMenuRowByModelTouch_ov005_021586c4(void*, int, int);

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

struct Struct_ov005_0215b2bc {
    int unknown_0_;
    int y_4_;
    int unknown_8_;
};

struct Struct_ov000_0217ab8c {
    char unknown_0_[0xd90];
#if defined(jpn)
    char unknown_d90_[0x196c - 0xd90];
#else
    char unknown1_d90_[0x19f4 - 0xd90];
#endif
    char keyCursor_19f4_[0x2d90 - 0x19f4];
    Struct_ov005_02153ba4 itemSlots_2d90_[24];
    char unknown_3030_[0x3d78 - 0x2d90 - sizeof(Struct_ov005_02153ba4) * 24];
    short draggedCell_3d78_;
    char unknown_3d7a_[0x3daa - 0x3d7a];
    unsigned char bagIconStep_3daa_;
    char unknown_3dab_[0x3db8 - 0x3dab];
    unsigned char unknown_3db8_;
    char unknown_3db9_[0x3dba - 0x3db9];
    unsigned char modeStep_3dba_;
    unsigned char selectionIndex_3dbb_;
    unsigned char categoryIndex_3dbc_;
    signed char page_3dbd_;
    unsigned char previousCategoryIndex_3dbe_;
    unsigned char previousPage_3dbf_;
    char unknown_3dc0_[0x3dcc - 0x3dc0];
    unsigned int flags_3dcc_;
    char unknown_3dd0_[0x3dfc - 0x3dd0];
    unsigned char pagesByCategory_3dfc_[8];
};

// USA: UpdateEquipMenuCategorySelectMode_ov005_0215b2bc
extern "C" ARM void UpdateEquipMenuCategorySelectMode_ov005_0215b2bc(Struct_ov000_0217ab8c* equipMenuUI) {
    if (equipMenuUI->modeStep_3dba_ == 0) {
        if (!IsBrightnessTransitionActive(GetGameResources())) {
            equipMenuUI->modeStep_3dba_++;
        }
    } else if (equipMenuUI->modeStep_3dba_ == 1) {
        int isRowPicked = 0;
        int isConfirmed = 0;
        unsigned char row = 255;
        int isTouchPressed = 0;
        int touchX;
        int touchY;
        if (g_touchInput.pressed_ != 0) {
            isTouchPressed = 1;
            g_touchInput.GetTouchPoint(&touchX, &touchY);
            row = FindEquipMenuRowByModelTouch_ov005_021586c4(equipMenuUI, touchX, touchY);
            if (row != 255) {
                isRowPicked = isTouchPressed;
                isConfirmed = isRowPicked;
            } else if (touchX > 0x80) {
                for (int i = isRowPicked; i < 8; i++) {
                    int rowTop = i * 0x18;
                    int rowBottom = rowTop + 0x18;
                    if (touchY > rowTop && touchY < rowBottom) {
                        isRowPicked = 1;
                        isConfirmed = isRowPicked;
                        row = i;
                        break;
                    }
                }
            }
        }
        if (isTouchPressed == 0) {
            isRowPicked = 1;
            unsigned int tickCount = GameState::GetInstance()->GetTickCount();
            UpdateKeyMenuCursor_0205bf58(equipMenuUI->keyCursor_19f4_, tickCount ? tickCount : isRowPicked);
            row = GetMenuCursorIndex_0205bb84((MenuCursor_0205bb84*)&equipMenuUI->keyCursor_19f4_[0]);
            if (IsEquipMenuConfirmPressed_ov005_02157190(equipMenuUI)) isConfirmed = 1;
        }
        if (isRowPicked != 0 && equipMenuUI->categoryIndex_3dbc_ != row) {
            equipMenuUI->previousCategoryIndex_3dbe_ = equipMenuUI->categoryIndex_3dbc_;
            equipMenuUI->previousPage_3dbf_ = equipMenuUI->page_3dbd_;
            equipMenuUI->pagesByCategory_3dfc_[equipMenuUI->categoryIndex_3dbc_] = equipMenuUI->page_3dbd_;
            equipMenuUI->categoryIndex_3dbc_ = row;
            equipMenuUI->page_3dbd_ = equipMenuUI->pagesByCategory_3dfc_[row & 0xff];
        }
        equipMenuUI->selectionIndex_3dbb_ = equipMenuUI->categoryIndex_3dbc_;
        Struct_ov005_0215b2bc_2* equipMenu = (Struct_ov005_0215b2bc_2*)GetEquipMenu_ov017_021a193c((int*)GetGameResources()->unknown_ptr_array_36fc[3]);
        ShowSelectedEquipItemInfo_ov005_021551fc((char*)equipMenuUI, equipMenu->memberIndex_4fc_, 0);
        if (isConfirmed == 0) return;
        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
        FillEquipMenuItemGrid_ov005_021555c0(equipMenuUI);
        equipMenuUI->flags_3dcc_ |= 0x40;
        equipMenuUI->bagIconStep_3daa_ = 0;
        SetEquipMenuMode_ov005_0215792c(equipMenuUI, 1);
        Struct_ov005_02153ba4* itemSlots;
        int cellIndex = 0;
        for (; cellIndex < 8; cellIndex++) {
            itemSlots = equipMenuUI->itemSlots_2d90_;
            Struct_ov005_02153ba4* cell = &itemSlots[cellIndex];
            if (cellIndex == equipMenuUI->draggedCell_3d78_) continue;
            if (cell->itemId_0_ < 0) continue;
            Struct_ov005_02156ecc_2* itemSprite = (Struct_ov005_02156ecc_2*)cell->pItemSprite_8_;
            Struct_ov005_0215b2bc iconPosition = *(Struct_ov005_0215b2bc*)((char*)itemSprite + 0x1c);
            iconPosition.y_4_ = 0x17000;
            func_ov005_02157174((Struct_ov005_02156ecc*)itemSprite, (Struct_ov005_02156ecc_2*)&iconPosition);
        }
    }
}
