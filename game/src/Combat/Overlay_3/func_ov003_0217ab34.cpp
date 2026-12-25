#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Input/Input.h"

struct MenuLayout_0207fdcc_2;
struct MenuLayout_0207fdf0_2;
struct SoundEffectManager_02108760;
struct KeyRepeat_02081f20_2;
struct ItemTable_0201099c_10;
struct ItemInfoPanel_ov003_02178910;
struct Struct_ov003_02179e18;

struct Struct_ov003_02179e18 {
    char unknown_0_[8];
    unsigned int unknown_8_0_ : 12;
    unsigned int sellability_9_4_ : 2;
};

struct Struct_ov003_0217ab34 {
    char unknown_0_[0xc];
    short itemIds_c_[1];
};

struct Struct_ov003_0217ab34_2 {
    char unknown_0_[8];
    struct Struct_ov003_02179e18* pSelectedItem_8_;
    char unknown_c_[0x30];
#if defined(jpn)
    char itemInfoPanel_3c_[0x7f0 - 0x3c];
#else
    char itemInfoPanel_3c_[0x874 - 0x3c];
#endif
    char itemTable_874_[0x88c - 0x874];
    char keyRepeat_88c_[0x89c - 0x88c];
    struct MenuLayout_0207fdcc_2* pMenuLayout_89c_;
    char unknown_8a0_[0xff8 - 0x8a0];
    short* pCursorTextId_ff8_;
    short cursorMarkWindowId_ffc_;
    short windowId_ffe_;
    char unknown_1000_[0xe];
    short itemCursorTextId_100e_;
    char unknown_1010_[4];
    short page_1014_;
    char unknown_1016_[0x1036 - 0x1016];
    short messageId_1036_;
    char unknown_1038_[2];
    short itemId_103a_;
    unsigned char quantity_103c_;
    char unknown_103d_;
    unsigned char state_103e_;
    unsigned char step_103f_;
    char unknown_1040_[6];
    unsigned short flags_1046_;
    char unknown_1048_[2];
    unsigned char touchRepeatTimer_104a_;
    unsigned char isQuantityRaised_104b_;
    unsigned char isQuantityLowered_104c_;
};

extern "C" void* GetParty_02010828(GameState* gameState);
extern "C" short GetMenuLayoutWindowFirstSelectableTextId_02080468(void* menuLayout, int windowId);
extern "C" void SetMenuLayoutWindowCursorMark_02081ea4(struct MenuLayout_0207fdcc_2* menuLayout, int windowId, int hasCursorMark);
extern "C" void SetMenuLayoutWindowPalette_02080c68(void* menuLayout, int windowId, int palette);
extern "C" void ResetKeyRepeat_0208203c(struct KeyRepeat_02081f20_2* keyRepeat);
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" struct Struct_ov003_02179e18* FindItemData_020dedd0(struct ItemTable_0201099c_10* itemTable, int itemId);
extern "C" void CloseMenuLayoutWindowsExcept_0207fdf0(struct MenuLayout_0207fdf0_2* menuLayout, int windowId);
extern "C" void CloseMenuLayoutWindow_0207fdcc(struct MenuLayout_0207fdcc_2* menuLayout, int windowId);
extern "C" unsigned short func_ov003_0217b200(void** arg0);
extern "C" int CountItemInBags_02086bf4(char* party, int itemId);
extern "C" int func_ov003_02179e18(struct Struct_ov003_02179e18* arg0);
extern "C" void func_ov003_02175d78(char* arg0);

extern "C" int CountShopSellListItems_ov003_02179f34(void* shop);
extern "C" void ShowShopSellList_ov003_02177dd4(void* shop);
extern "C" void func_ov003_021748c4(void* arg0);
extern "C" void func_ov003_0217a14c(void* arg0);
extern "C" void SetItemInfoPanelItem_ov023_021dcae0(struct ItemInfoPanel_ov003_02178910* panel, int itemId);
extern "C" int IsShopConfirmPressed_ov003_021765b4(void* shop);
extern "C" int func_ov003_02179da8(void* arg0, int arg1);
extern "C" int IsShopCancelPressed_ov003_021766e8(void* shop);
extern "C" void func_ov003_02177208(void* arg0);
extern "C" void func_ov003_0217726c(void* arg0);
extern "C" int func_ov003_02178218(void* arg0);
extern "C" int UpdateKeyRepeat_02081f20(void* keyRepeat, unsigned int elapsedFrames);
extern "C" int func_ov003_021782a0(void* arg0);
extern "C" void func_ov003_02176468(void* arg0);
extern "C" int func_ov003_021764f4(void* arg0);
extern "C" void func_ov003_02175df4(void* arg0);

extern struct SoundEffectManager_02108760 gSoundEffectManager_02108760;

// USA: UpdateShopSellBagItem_ov003_0217ab34
extern "C" ARM void UpdateShopSellBagItem_ov003_0217ab34(struct Struct_ov003_0217ab34_2* shop) {
    char* party = (char*)GetParty_02010828(GameState::GetInstance());
    struct MenuLayout_0207fdcc_2* menuLayout = shop->pMenuLayout_89c_;

    if (shop->step_103f_ == 0) {
        int itemCount = CountShopSellListItems_ov003_02179f34(shop);
        shop->flags_1046_ &= ~0x400;
        if (itemCount > 8) {
            shop->flags_1046_ |= 0x400;
        }
        shop->windowId_ffe_ = 0x16;
        if (shop->itemCursorTextId_100e_ < 0) {
            shop->itemCursorTextId_100e_ = GetMenuLayoutWindowFirstSelectableTextId_02080468(menuLayout, shop->windowId_ffe_);
        }
        short firstSelectableTextId = GetMenuLayoutWindowFirstSelectableTextId_02080468(menuLayout, shop->windowId_ffe_);
        short rowIndex = (short)(shop->itemCursorTextId_100e_ - firstSelectableTextId);
        struct Struct_ov003_0217ab34* bag = (struct Struct_ov003_0217ab34*)party;
        shop->itemId_103a_ = bag->itemIds_c_[(short)(shop->page_1014_ * 8 + rowIndex)];
        shop->quantity_103c_ = 1;
        ShowShopSellList_ov003_02177dd4(shop);
        SetMenuLayoutWindowCursorMark_02081ea4(menuLayout, shop->windowId_ffe_, 0);
        SetMenuLayoutWindowPalette_02080c68(menuLayout, shop->windowId_ffe_, 0);
        ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2*)shop->keyRepeat_88c_);
        shop->pCursorTextId_ff8_ = 0;
        shop->step_103f_ = 1;
        func_ov003_021748c4(shop);
        return;
    }

    if (shop->step_103f_ == 1) {
        short previousItemId = shop->itemId_103a_;
        shop->pCursorTextId_ff8_ = &shop->itemCursorTextId_100e_;
        func_ov003_0217a14c(shop);
        SetItemInfoPanelItem_ov023_021dcae0((struct ItemInfoPanel_ov003_02178910*)shop->itemInfoPanel_3c_, shop->itemId_103a_);
        if (IsShopConfirmPressed_ov003_021765b4(shop) && previousItemId == shop->itemId_103a_) {
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
            ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2*)shop->keyRepeat_88c_);
            shop->pCursorTextId_ff8_ = 0;
            shop->pSelectedItem_8_ = FindItemData_020dedd0((struct ItemTable_0201099c_10*)shop->itemTable_874_, shop->itemId_103a_);
            if (shop->pSelectedItem_8_ == 0) {
                return;
            }
            shop->cursorMarkWindowId_ffc_ = shop->windowId_ffe_;
            SetMenuLayoutWindowPalette_02080c68(menuLayout, shop->windowId_ffe_, 1);
            shop->step_103f_ = 2;
            if (shop->pSelectedItem_8_->sellability_9_4_ == 0) {
                CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2*)menuLayout, 0);
                shop->messageId_1036_ = 0x12;
                shop->step_103f_ = 0;
                shop->flags_1046_ |= 0x20;
#if !defined(jpn)
                shop->flags_1046_ &= ~0x2000;
#endif
                return;
            }
            switch (func_ov003_02179da8(shop->pSelectedItem_8_, 1)) {
            case 1:
                CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2*)menuLayout, 0);
                shop->messageId_1036_ = 0xd;
                shop->step_103f_ = 6;
                shop->flags_1046_ |= 0x2000;
                if (shop->pSelectedItem_8_->sellability_9_4_ == 2) {
                    shop->messageId_1036_ = 0x11;
                    shop->step_103f_ = 4;
                }
                break;
            case 2:
                CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2*)menuLayout, 0);
                shop->messageId_1036_ = 0x1c;
                shop->state_103e_ = 1;
                shop->step_103f_ = 0;
                shop->flags_1046_ |= 0x2000;
                break;
            }
            return;
        }
        if (IsShopCancelPressed_ov003_021766e8(shop) == 0) {
            return;
        }
        ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2*)shop->keyRepeat_88c_);
        shop->pCursorTextId_ff8_ = 0;
        CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2*)menuLayout, 0);
        shop->state_103e_ = 4;
        shop->step_103f_ = 1;
        shop->flags_1046_ |= 0x2000;
        return;
    }

    if (shop->step_103f_ == 2) {
        func_ov003_02177208(shop);
        func_ov003_0217726c(shop);
        ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2*)shop->keyRepeat_88c_);
        shop->step_103f_ = 3;
        shop->touchRepeatTimer_104a_ = 0;
        return;
    }

    if (shop->step_103f_ == 3) {
        int quantityDelta = 0;
        if (shop->touchRepeatTimer_104a_ < 5) {
            shop->touchRepeatTimer_104a_++;
        } else {
            quantityDelta = func_ov003_02178218(shop);
            if (quantityDelta != 0) {
                shop->touchRepeatTimer_104a_ = 0;
            }
        }
        int keyEvent = UpdateKeyRepeat_02081f20(shop->keyRepeat_88c_, GameState::GetInstance()->GetTickCount());
        if ((unsigned short)(keyEvent + 0xffff) <= 1) {
            unsigned short repeatedKey = func_ov003_0217b200((void**)shop->keyRepeat_88c_);
            if (repeatedKey == 0x40) {
                quantityDelta = 1;
            } else if (repeatedKey == 0x80) {
                quantityDelta = -1;
            } else if (repeatedKey == 0x20) {
                quantityDelta = 0x83;
            } else if (repeatedKey == 0x10) {
                quantityDelta = -0x83;
            }
        }
        if (quantityDelta != 0) {
            int newQuantity = shop->quantity_103c_ + quantityDelta;
            int maxQuantity = CountItemInBags_02086bf4(party, shop->itemId_103a_);
            int sellableCount = func_ov003_02179e18(shop->pSelectedItem_8_);
            if (sellableCount < maxQuantity) {
                maxQuantity = sellableCount;
            }
            if (maxQuantity < newQuantity) {
                newQuantity = maxQuantity;
            }
            if (newQuantity <= 1) {
                newQuantity = 1;
            }
            shop->isQuantityRaised_104b_ = shop->quantity_103c_ < newQuantity;
            shop->isQuantityLowered_104c_ = newQuantity < shop->quantity_103c_;
            shop->quantity_103c_ = newQuantity;
            func_ov003_02177208(shop);
            func_ov003_0217726c(shop);
        }
        int touchChoice = func_ov003_021782a0(shop);
        if (g_keyManager.TestKeysPressed(0x401) != 0 || touchChoice == 1) {
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
            CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2*)menuLayout, 0);
            shop->messageId_1036_ = 0xd;
            if (shop->quantity_103c_ > 1) {
                shop->messageId_1036_ = 0x20;
            }
            shop->step_103f_ = 6;
            shop->flags_1046_ |= 0x2000;
            ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2*)shop->keyRepeat_88c_);
            if (shop->pSelectedItem_8_->sellability_9_4_ == 2) {
                shop->messageId_1036_ = 0x11;
                shop->step_103f_ = 4;
            }
        } else if (g_keyManager.TestKeysPressed(2) != 0 || touchChoice == -1) {
            CloseMenuLayoutWindow_0207fdcc(menuLayout, 9);
            CloseMenuLayoutWindow_0207fdcc(menuLayout, 10);
            ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2*)shop->keyRepeat_88c_);
            shop->step_103f_ = 0;
        }
        return;
    }

    if (shop->step_103f_ == 4) {
        func_ov003_02176468(shop);
        shop->step_103f_ = 5;
        return;
    }

    if (shop->step_103f_ == 5) {
        int choice = func_ov003_021764f4(shop);
        if (choice != -1) {
            if (choice != 1) {
                return;
            }
            shop->messageId_1036_ = 0x10;
            shop->step_103f_ = 6;
        } else {
            shop->messageId_1036_ = 0x30;
            shop->step_103f_ = 0;
            shop->flags_1046_ |= 0x20;
        }
        return;
    }

    if (shop->step_103f_ == 6) {
        func_ov003_02176468(shop);
        shop->step_103f_ = 7;
        return;
    }

    if (shop->step_103f_ == 7) {
        int choice = func_ov003_021764f4(shop);
        if (choice != -1) {
            if (choice != 1) {
                return;
            }
            func_ov003_02175d78((char*)shop);
            func_ov003_02175df4(shop);
            shop->messageId_1036_ = 0xe;
            shop->state_103e_ = 4;
            shop->step_103f_ = 1;
            shop->flags_1046_ |= 0x20;
        } else {
            shop->messageId_1036_ = 0x30;
            shop->state_103e_ = 6;
            shop->step_103f_ = 0;
            shop->flags_1046_ |= 0x20;
        }
    }
}
