#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define RG(u, j) (j)
#else
#define RG(u, j) (u)
#endif

struct MenuLayout_0207fdcc_2 {
    char unknown_0_[RG(0x36, 0x2a)];
    short cursorTextId_36_;
};

struct MenuLayout_0207fdf0_2;
struct SoundEffectManager_02108760;
struct KeyRepeat_02081f20_2;

extern "C" void* GetParty_02010828(GameState* gameState);
extern "C" void CloseMenuLayoutWindowsExcept_0207fdf0(struct MenuLayout_0207fdf0_2* menuLayout, int windowId);
extern "C" void CloseShopItemInfoPanel_ov003_021749c0(char* shop);
extern "C" short GetMenuLayoutWindowFirstSelectableTextId_02080468(void* menuLayout, int windowId);
extern "C" void ShowShopMemberList_ov003_02177820(void* shop);
extern "C" void ShowShopSellFirstItems_ov003_02177938(void* shop);
extern "C" void SetMenuLayoutWindowCursorMark_02081ea4(struct MenuLayout_0207fdcc_2* menuLayout, int windowId, int hasCursorMark);
extern "C" void SetMenuLayoutWindowPalette_02080c68(void* menuLayout, int windowId, int palette);
extern "C" void ResetKeyRepeat_0208203c(struct KeyRepeat_02081f20_2* keyRepeat);
extern "C" int IsShopConfirmPressed_ov003_021765b4(void* shop);
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" int CountShopSellListItems_ov003_02179f34(void* shop);
extern "C" int IsShopCancelPressed_ov003_021766e8(void* shop);
extern struct SoundEffectManager_02108760 gSoundEffectManager_02108760;

struct Struct_ov003_0217a4ac {
    char unknown_0_[RG(0x88c, 0x808)];
    char keyRepeat_88c_[0x89c - 0x88c];
    struct MenuLayout_0207fdcc_2* pMenuLayout_89c_;
    char unknown_8a0_[0xff8 - 0x8a0];
    short* pCursorTextId_ff8_;
    short cursorMarkWindowId_ffc_;
    short windowId_ffe_;
    char unknown_1000_[4];
    short unknown_1004_;
    char unknown_1006_[6];
    short unknown_100c_;
    short itemCursorTextId_100e_;
    short ownerCursorTextId_1010_;
    short unknown_1012_;
    short page_1014_;
    short pageCount_1016_;
    char unknown_1018_[0x1030 - 0x1018];
    int memberCount_1030_;
    char unknown_1034_[2];
    short messageId_1036_;
    char unknown_1038_[4];
    unsigned char quantity_103c_;
    char unknown_103d_;
    unsigned char state_103e_;
    unsigned char step_103f_;
    char unknown_1040_[3];
    signed char memberIndex_1043_;
    char unknown_1044_[2];
    unsigned short flags_1046_;
};

// USA: UpdateShopSellOwnerSelect_ov003_0217a4ac
extern "C" ARM void UpdateShopSellOwnerSelect_ov003_0217a4ac(struct Struct_ov003_0217a4ac* shop) {
    GetParty_02010828(GameState::GetInstance());
    struct MenuLayout_0207fdcc_2* menuLayout = shop->pMenuLayout_89c_;
    if (shop->step_103f_ == 0) {
        shop->page_1014_ = 0;
        shop->pageCount_1016_ = 0;
        CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2*)menuLayout, 0);
        shop->step_103f_++;
        return;
    }
    if (shop->step_103f_ == 1) {
        CloseShopItemInfoPanel_ov003_021749c0((char*)shop);
        switch (shop->memberCount_1030_) {
        case 1:
            shop->windowId_ffe_ = 0x11;
            break;
        case 2:
            shop->windowId_ffe_ = 0x12;
            break;
        case 3:
            shop->windowId_ffe_ = 0x13;
            break;
        case 4:
            shop->windowId_ffe_ = 0x14;
            break;
        }
        if (shop->ownerCursorTextId_1010_ < 0) {
            shop->ownerCursorTextId_1010_ = GetMenuLayoutWindowFirstSelectableTextId_02080468(menuLayout, shop->windowId_ffe_);
        }
        menuLayout->cursorTextId_36_ = shop->ownerCursorTextId_1010_;
        ShowShopMemberList_ov003_02177820(shop);
        ShowShopSellFirstItems_ov003_02177938(shop);
        SetMenuLayoutWindowCursorMark_02081ea4(menuLayout, shop->windowId_ffe_, 0);
        SetMenuLayoutWindowPalette_02080c68(menuLayout, shop->windowId_ffe_, 0);
        ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2*)shop->keyRepeat_88c_);
        shop->pCursorTextId_ff8_ = 0;
        shop->step_103f_++;
        return;
    }
    if (shop->step_103f_ == 2) {
        shop->pCursorTextId_ff8_ = &shop->ownerCursorTextId_1010_;
        ShowShopSellFirstItems_ov003_02177938(shop);
        SetMenuLayoutWindowPalette_02080c68(shop->pMenuLayout_89c_, 0x15, 1);
        if (IsShopConfirmPressed_ov003_021765b4(shop)) {
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
            ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2*)shop->keyRepeat_88c_);
            shop->pCursorTextId_ff8_ = 0;
            if (CountShopSellListItems_ov003_02179f34(shop) == 0) {
                short messageId = 0x13;
                if (shop->memberIndex_1043_ < 0) {
                    messageId = 0x14;
                }
                shop->messageId_1036_ = messageId;
                CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2*)menuLayout, 0);
                shop->step_103f_ = 0;
                shop->flags_1046_ |= 0x20;
                return;
            }
            int nextState = 5;
            int isMemberChosen = 0;
            if (shop->memberIndex_1043_ >= 0 && shop->memberIndex_1043_ <= 3) {
                isMemberChosen = 1;
            }
            if (isMemberChosen == 0) {
                nextState = 6;
                CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2*)menuLayout, 0);
            }
            shop->state_103e_ = nextState;
            shop->step_103f_ = 0;
            SetMenuLayoutWindowPalette_02080c68(menuLayout, shop->windowId_ffe_, 1);
            shop->cursorMarkWindowId_ffc_ = shop->windowId_ffe_;
            shop->itemCursorTextId_100e_ = -1;
            shop->quantity_103c_ = 1;
            return;
        }
        if (!IsShopCancelPressed_ov003_021766e8(shop)) {
            return;
        }
#if !defined(jpn)
        shop->pCursorTextId_ff8_ = 0;
#endif
        CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2*)menuLayout, 0);
        shop->state_103e_ = 3;
        shop->step_103f_ = 0;
    }
}
