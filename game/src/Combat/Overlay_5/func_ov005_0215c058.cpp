#include <globaldefs.h>
#include "Input/Input.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define data_ov005_0215cd10 data_ov005_0215e0f0
#endif

struct GameState;
struct SoundEffectManager_02108760;

struct Struct_ov005_0215c058
{
#if defined(jpn)
    char unknown_0_[0x34f8];
#else
    char unknown1_0_[0x3708];
#endif
    int* pEquipMenuTask_3708_;
};

struct Struct_ov005_0215c058_2
{
#if defined(jpn)
    char unknown_0_[0x4f8];
#else
    char unknown1_0_[0x4fc];
#endif
    int memberIndex_4fc_;
#if defined(jpn)
    char unknown1_4fc_[0x56c - 0x4fc];
#else
    char unknown_500_[0x634 - 0x500];
#endif
    unsigned short flags_634_;
};

struct Struct_ov005_0215c058_3
{
    void* pCorners_0_;
    int cornerSize_4_;
    int leftOffset_8_;
    int rightOffset_c_;
    int topOffset_10_;
    int bottomOffset_14_;
    int unknown_18_[8];
    int depth_38_;
};

struct Struct_ov005_0215c058_4
{
#if defined(jpn)
    char unknown_0_[0x196c];
#else
    char unknown1_0_[0x19f4];
#endif
    char keyCursor_19f4_[0x1a34 - 0x19f4];
    void* pCorners_1a34_;
    char unknown_1a38_[0x3daa - 0x1a38];
    unsigned char bagIconStep_3daa_;
    char unknown_3dab_[0x3db8 - 0x3dab];
    unsigned char mode_3db8_;
    char unknown_3db9_;
    unsigned char modeStep_3dba_;
    signed char selectionIndex_3dbb_;
    unsigned char categoryIndex_3dbc_;
    signed char page_3dbd_;
    char unknown_3dbe_[0x3dcc - 0x3dbe];
    struct { unsigned int unknown_0_0_ : 2; unsigned int unknown_0_2_ : 1; unsigned int unknown_0_3_ : 1; unsigned int unknown_0_4_ : 2; unsigned int unknown_0_6_ : 1; unsigned int unknown_0_7_ : 25; } flags_3dcc_;
    char unknown_3dd0_[0x3de0 - 0x3dd0];
    short movedSlot_3de0_;
};

extern "C" Struct_ov005_0215c058_2* GetEquipMenu_ov017_021a193c(int*);
extern "C" void ShowSelectedEquipItemInfo_ov005_021551fc(char*, int, int);
extern "C" GameState* _ZN9GameState11GetInstanceEv();
extern "C" void func_ov005_02156658(Struct_ov005_0215c058_4* arg0, int arg1, int arg2);
extern "C" int GetTouchedEquipmentBagCell_ov005_02155670(Struct_ov005_0215c058_4* equipMenuUI, int touchX, int touchY);
extern "C" void SetMenuCursorIndex_0205bb04(void* cursor, int index);
extern "C" void PlaceEquipMenuSelectionFrame_ov005_021579ec(Struct_ov005_0215c058_4* equipMenuUI, unsigned int mode, unsigned char selectionIndex);
extern "C" unsigned int _ZNK9GameState12GetTickCountEv(GameState* arg0);
extern "C" int UpdateKeyMenuCursor_0205bf58(void* cursor, int ticks);
extern "C" int ChangeEquipMenuPage_ov005_021585fc(Struct_ov005_0215c058_4* equipMenuUI, int pageStep);
extern "C" void FillEquipMenuItemGrid_ov005_021555c0(Struct_ov005_0215c058_4* equipMenuUI);
extern "C" void InitSelectionFrame_ov005_021536e0(Struct_ov005_0215c058_3* frame);
extern "C" void func_ov005_021553b4(Struct_ov005_0215c058_4* arg0, int arg1, int* arg2, int* arg3);
extern "C" void SetSelectionFrameTargetPosition_ov005_02154d18(Struct_ov005_0215c058_3* frame, int x, int y);
extern "C" void SetSelectionFramePosition_ov005_02154d34(Struct_ov005_0215c058_3* frame, int x, int y);
extern "C" void SetSelectionFrameTargetSize_ov005_02154d50(Struct_ov005_0215c058_3* frame, int width, int height);
extern "C" void SetSelectionFrameSize_ov005_02154d7c(Struct_ov005_0215c058_3* frame, int width, int height);
extern "C" void DrawSelectionFrame_ov005_021537bc(Struct_ov005_0215c058_3* frame, int cornerKind, unsigned short tint);
struct MenuCursor_0205bb84;
extern "C" int GetMenuCursorIndex_0205bb84(MenuCursor_0205bb84*);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760*, int, int);
extern "C" int IsEquipMenuConfirmPressed_ov005_02157190(void* arg0);
extern "C" unsigned char* GetParty_02010828(GameState*);
extern "C" short* GetEquipmentBagItemIds_0207c5f8(unsigned char*, unsigned int);
extern "C" signed char* GetEquipmentBagCounts_0207c60c(void*, unsigned int);
extern "C" void SetEquipMenuMode_ov005_0215792c(Struct_ov005_0215c058_4* equipMenuUI, int mode);

extern char gSoundEffectManager_02108760[];
extern unsigned char data_ov005_0215cd10[];

// USA: UpdateEquipMenuItemMoveMode_ov005_0215c058
extern "C" ARM void UpdateEquipMenuItemMoveMode_ov005_0215c058(Struct_ov005_0215c058_4* equipMenuUI)
{
    if (equipMenuUI->modeStep_3dba_ == 0)
    {
        equipMenuUI->movedSlot_3de0_ = equipMenuUI->selectionIndex_3dbb_ - 8 + equipMenuUI->page_3dbd_ * 16;
#if defined(jpn)
        equipMenuUI->pCorners_1a34_ = (char*)equipMenuUI + 0x29d8;
#else
        equipMenuUI->pCorners_1a34_ = (char*)equipMenuUI + 0x2a60;
#endif
        equipMenuUI->modeStep_3dba_++;
    }
    else if (equipMenuUI->modeStep_3dba_ == 1)
    {
        Struct_ov005_0215c058_2* equipMenu = GetEquipMenu_ov017_021a193c(((Struct_ov005_0215c058*)GetGameResources())->pEquipMenuTask_3708_);
        ShowSelectedEquipItemInfo_ov005_021551fc((char*)equipMenuUI, equipMenu->memberIndex_4fc_, 0);
        GameState* gameState = _ZN9GameState11GetInstanceEv();
        int isTouched = 0;
        int isCellTouched = 0;
        if (g_touchInput.pressed_)
        {
            int touchX;
            int touchY;
            isTouched = 1;
            g_touchInput.GetTouchPoint(&touchX, &touchY);
            equipMenuUI->flags_3dcc_.unknown_0_2_ = 0;
            equipMenuUI->flags_3dcc_.unknown_0_3_ = 1;
            func_ov005_02156658(equipMenuUI, touchX, touchY);
            int touchedCell = GetTouchedEquipmentBagCell_ov005_02155670(equipMenuUI, touchX, touchY);
            if (touchedCell >= 8 && touchedCell < 0x18)
            {
                equipMenuUI->selectionIndex_3dbb_ = touchedCell;
                isCellTouched = 1;
                SetMenuCursorIndex_0205bb04(equipMenuUI->keyCursor_19f4_, equipMenuUI->selectionIndex_3dbb_ - 8);
                PlaceEquipMenuSelectionFrame_ov005_021579ec(equipMenuUI, equipMenuUI->mode_3db8_, equipMenuUI->selectionIndex_3dbb_);
            }
        }
        else if (g_touchInput.isRepeatValid_ != 0 && g_touchInput.currentReading_.isHeld != 0)
        {
            isTouched = 1;
        }
        else if (g_touchInput.released_ != 0)
        {
            isTouched = 1;
        }

        if (!isTouched)
        {
            int tickCount = _ZNK9GameState12GetTickCountEv(gameState);
            if (tickCount == 0)
                tickCount = 1;
            UpdateKeyMenuCursor_0205bf58(equipMenuUI->keyCursor_19f4_, tickCount);
            int isPageChanged = 0;
            int column = (equipMenuUI->selectionIndex_3dbb_ - 8) % 4;
            if (column == 0)
            {
                if (g_keyManager.TestKeysPressed(0x20))
                    isPageChanged = ChangeEquipMenuPage_ov005_021585fc(equipMenuUI, -1);
            }
            else if (column == 3)
            {
                if (g_keyManager.TestKeysPressed(0x10))
                    isPageChanged = ChangeEquipMenuPage_ov005_021585fc(equipMenuUI, 1);
            }
            if (isPageChanged)
                FillEquipMenuItemGrid_ov005_021555c0(equipMenuUI);
        }

        short pageStartSlot = equipMenuUI->page_3dbd_ * 16;
        short pageEndSlot = pageStartSlot + 16;
        if (equipMenuUI->movedSlot_3de0_ >= pageStartSlot && equipMenuUI->movedSlot_3de0_ < pageEndSlot)
        {
            Struct_ov005_0215c058_3 movedItemFrame;
            int cellX;
            int cellY;
            InitSelectionFrame_ov005_021536e0(&movedItemFrame);
#if defined(jpn)
            movedItemFrame.pCorners_0_ = (char*)equipMenuUI + 0x27b8;
#else
            movedItemFrame.pCorners_0_ = (char*)equipMenuUI + 0x2840;
#endif
            movedItemFrame.cornerSize_4_ = 0x8000;
            movedItemFrame.leftOffset_8_ = -0x3000;
            movedItemFrame.rightOffset_c_ = 0x3000;
            movedItemFrame.bottomOffset_14_ = 0x3000;
            movedItemFrame.topOffset_10_ = -0x3000;
            func_ov005_021553b4(equipMenuUI, equipMenuUI->movedSlot_3de0_ % 16 + 8, &cellX, &cellY);
            int frameX = cellX << 12;
            int frameY = cellY << 12;
            SetSelectionFrameTargetPosition_ov005_02154d18(&movedItemFrame, frameX, frameY);
            SetSelectionFramePosition_ov005_02154d34(&movedItemFrame, frameX, frameY);
            SetSelectionFrameTargetSize_ov005_02154d50(&movedItemFrame, 0x18000, 0x18000);
            SetSelectionFrameSize_ov005_02154d7c(&movedItemFrame, 0x18000, 0x18000);
            movedItemFrame.depth_38_ = 0x4800;
            DrawSelectionFrame_ov005_021537bc(&movedItemFrame, 0, 0x7fff);
        }

        int cursorSelectionIndex = GetMenuCursorIndex_0205bb84((MenuCursor_0205bb84*)equipMenuUI->keyCursor_19f4_) + 8;
        if (cursorSelectionIndex != equipMenuUI->selectionIndex_3dbb_)
        {
            equipMenuUI->selectionIndex_3dbb_ = cursorSelectionIndex;
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 2, 0);
            PlaceEquipMenuSelectionFrame_ov005_021579ec(equipMenuUI, equipMenuUI->mode_3db8_, equipMenuUI->selectionIndex_3dbb_);
        }
        else if (cursorSelectionIndex == equipMenuUI->selectionIndex_3dbb_)
        {
        if (IsEquipMenuConfirmPressed_ov005_02157190(equipMenuUI) != 0 || isCellTouched)
        {
            short targetSlot = equipMenuUI->selectionIndex_3dbb_ - 8 + equipMenuUI->page_3dbd_ * 16;
            unsigned char* party = GetParty_02010828(gameState);
            short* itemIds = GetEquipmentBagItemIds_0207c5f8(party + 0x1d4, data_ov005_0215cd10[equipMenuUI->categoryIndex_3dbc_]);
            signed char* counts = GetEquipmentBagCounts_0207c60c(party + 0x1d4, data_ov005_0215cd10[equipMenuUI->categoryIndex_3dbc_]);
            short movedItemId = itemIds[equipMenuUI->movedSlot_3de0_];
            signed char movedItemCount = counts[equipMenuUI->movedSlot_3de0_];
            itemIds[equipMenuUI->movedSlot_3de0_] = itemIds[targetSlot];
            counts[equipMenuUI->movedSlot_3de0_] = counts[targetSlot];
            itemIds[targetSlot] = movedItemId;
            counts[targetSlot] = movedItemCount;
            FillEquipMenuItemGrid_ov005_021555c0(equipMenuUI);
            equipMenuUI->flags_3dcc_.unknown_0_6_ = 1;
            equipMenuUI->bagIconStep_3daa_ = 0;
            equipMenuUI->movedSlot_3de0_ = -1;
            SetEquipMenuMode_ov005_0215792c(equipMenuUI, 4);
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
            equipMenu->flags_634_ |= 0x81;
#if defined(jpn)
            equipMenuUI->pCorners_1a34_ = (char*)equipMenuUI + 0x19e8;
#else
            equipMenuUI->pCorners_1a34_ = (char*)equipMenuUI + 0x1a70;
#endif
            equipMenuUI->flags_3dcc_.unknown_0_2_ = 1;
            equipMenuUI->flags_3dcc_.unknown_0_3_ = 1;
        }
        else if (g_keyManager.TestKeysPressed(2))
        {
            equipMenuUI->movedSlot_3de0_ = -1;
            SetEquipMenuMode_ov005_0215792c(equipMenuUI, 4);
            equipMenu->flags_634_ |= 0x81;
#if defined(jpn)
            equipMenuUI->pCorners_1a34_ = (char*)equipMenuUI + 0x19e8;
#else
            equipMenuUI->pCorners_1a34_ = (char*)equipMenuUI + 0x1a70;
#endif
            equipMenuUI->flags_3dcc_.unknown_0_2_ = 1;
            equipMenuUI->flags_3dcc_.unknown_0_3_ = 1;
        }
        }
    }
}

#if defined(jpn)
#undef data_ov005_0215cd10
#endif
