// USA: UpdatePanelItemMenu_ov000_0217b8a4
#include <globaldefs.h>
#include "Input/Input.h"

struct Struct_0205c570;
struct MenuCursor_0205bcdc;
struct TextWindowManager_0205def8;
struct TextWindowManager_0205da38;
struct SoundEffectManager_02108760;
extern "C" int GetCursorIndex_0205d794(Struct_0205c570*);
extern "C" int abs(int);
extern "C" void SetTouchMenuCursorIndex_0205bcdc(MenuCursor_0205bcdc*, int);
extern "C" void SetMenuCursorIndex_0205bb04(void*, int);
extern "C" void SetTextWindowVisible_0205def8(TextWindowManager_0205def8*, int, int);
extern "C" int IsEntryTouchedAgain_0205da38(struct TextWindowManager_0205da38* windowManager, int arg1);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760*, int, int);
#if defined(jpn)
extern "C" void ChoosePanelItem_ov000_02171e60(void*);
#else
extern "C" void ChoosePanelItem_ov000_02171e60(void*);
#endif
extern "C" int IsPanelMenuCancelPressed_ov000_0217ab48(void*);
extern "C" void ClosePanelMenuWindow_ov000_0217629c(void*);
extern "C" void ConfigurePanelMenuCursors_ov000_0217ab8c(void*, int, int);
extern "C" void RebuildBattleMenuWindowText_ov000_02176e3c(void*, void*, int, int, int, int);
struct Struct_ov000_0217b8a4_4 {
    char unknown_0_[0x188];
#if defined(jpn)
    char windowManager_188_[0x1faa - 0x188];
#else
    char windowManager_188_[0x1d72 - 0x188];
#endif
    unsigned short flags_1d72_;
};
struct Struct_ov000_02184294_6 {
#if defined(jpn)
    Struct_ov000_0217b8a4_4* pBattleUI_8_;
    int enemyTargetCount_0_;
    int panelCount_4_;
#else
    int enemyTargetCount_0_;
    int panelCount_4_;
    Struct_ov000_0217b8a4_4* pBattleUI_8_;
#endif
};
struct Struct_ov000_0217b8a4 {
    char unknown_0_[4];
    char touchCursor_4_[0x54 - 4];
    char keyCursor_54_[0x68 - 0x54];
    int page_68_;
    char unknown_6c_[0xb8 - 0x6c];
    unsigned char cursorMarkWindowId_b8_;
};
struct Struct_ov000_0217b8a4_2 { char unknown_0_[0x18]; short itemId_18_; };
struct Struct_ov000_0217b8a4_3 {
    char unknown_0_[0x10];
    signed char windowStack_10_[8];
    signed char windowStackTop_18_;
    char unknown_19_[0x22 - 0x19];
    signed char itemIndex_22_;
    char unknown_23_[0x2c - 0x23];
    short itemId_2c_;
    char unknown_2e_[0x38 - 0x2e];
    Struct_ov000_0217b8a4* pWindowManager_38_;
#if defined(jpn)
    char unknown_3c_[0x430 - 0x3c];
#else
    char unknown1_3c_[0x3f0 - 0x3c];
#endif
    Struct_ov000_0217b8a4_2* items_3f0_[21];
    unsigned char isTargetListReopening_444_;
};
extern Struct_ov000_02184294_6 data_ov000_02184294;
extern SoundEffectManager_02108760 gSoundEffectManager_02108760;

// USA: UpdatePanelItemMenu_ov000_0217b8a4
extern "C" ARM int UpdatePanelItemMenu_ov000_0217b8a4(Struct_ov000_0217b8a4_3* panel, int panelCount, int enemyTargetCount) {
    signed char page;
    data_ov000_02184294.pBattleUI_8_->flags_1d72_ |= 0x100;
    Struct_ov000_0217b8a4* windowManager = panel->pWindowManager_38_;
    signed char previousIndex = panel->itemIndex_22_;
    signed char itemIndex = GetCursorIndex_0205d794((Struct_0205c570*)panel->pWindowManager_38_);
    page = windowManager->page_68_;
    signed char cursorIndex = itemIndex;
    signed char previousPageRow = panel->itemIndex_22_ & 3;
    signed char pageRow = itemIndex & 3;
    if ((signed char)abs(pageRow - previousPageRow) == 1 && previousPageRow < pageRow) {
        if (!panel->items_3f0_[itemIndex]) itemIndex = page * 4;
    }
    while (!panel->items_3f0_[itemIndex]) itemIndex--;
    while (panel->items_3f0_[itemIndex]) {
        if (panel->items_3f0_[itemIndex]->itemId_18_ > 0) break;
        itemIndex--;
    }
    if (cursorIndex != itemIndex) {
        SetTouchMenuCursorIndex_0205bcdc((MenuCursor_0205bcdc*)windowManager->touchCursor_4_, itemIndex);
        SetMenuCursorIndex_0205bb04(windowManager->keyCursor_54_, itemIndex);
    }
    panel->itemIndex_22_ = itemIndex;
    panel->itemId_2c_ = -1;
    Struct_ov000_0217b8a4_4* battleUI = data_ov000_02184294.pBattleUI_8_;
    SetTextWindowVisible_0205def8((TextWindowManager_0205def8*)battleUI->windowManager_188_, 1, 0x24);
    if (previousIndex != itemIndex) return -1;
    int isConfirmKeyPressed = g_keyManager.TestKeysPressed(0x601);
    int isConfirmed = (isConfirmKeyPressed | IsEntryTouchedAgain_0205da38((TextWindowManager_0205da38*)panel->pWindowManager_38_, 0x14)) != 0;
    if (isConfirmed || panel->isTargetListReopening_444_) {
        Struct_ov000_0217b8a4_2* item = panel->items_3f0_[itemIndex];
        if (!item) return -1;
        short itemId = item->itemId_18_;
        if (itemId <= 0) return -1;
        panel->itemId_2c_ = itemId;
        SetTextWindowVisible_0205def8((TextWindowManager_0205def8*)battleUI->windowManager_188_, 0, 0x24);
        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
#if defined(jpn)
        ChoosePanelItem_ov000_02171e60(panel);
#else
        ChoosePanelItem_ov000_02171e60(panel);
#endif
        if (panel->windowStack_10_[panel->windowStackTop_18_] != 100) panel->pWindowManager_38_->cursorMarkWindowId_b8_ = 0x11;
        return panel->windowStack_10_[panel->windowStackTop_18_];
    }
    if (IsPanelMenuCancelPressed_ov000_0217ab48(panel)) {
        ClosePanelMenuWindow_ov000_0217629c(panel);
        panel->windowStack_10_[panel->windowStackTop_18_] = 0;
        panel->windowStackTop_18_--;
        panel->itemIndex_22_ = -1;
        ConfigurePanelMenuCursors_ov000_0217ab8c(panel, panelCount, enemyTargetCount);
        RebuildBattleMenuWindowText_ov000_02176e3c(data_ov000_02184294.pBattleUI_8_, panel, panel->windowStack_10_[panel->windowStackTop_18_], data_ov000_02184294.panelCount_4_, data_ov000_02184294.enemyTargetCount_0_, 0);
    }
    return -1;
}
