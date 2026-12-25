#include "GameState/GameState.h"
#include <globaldefs.h>
#include "Input/Input.h"

#if defined(jpn)
#define REGIONAL_OFFSET(jp, us) jp
#else
#define REGIONAL_OFFSET(jp, us) us
#endif

struct MenuLayout_0207fdcc_2;
struct MenuLayout_0207fdf0_2;
struct SoundEffectManager_02108760;
struct KeyRepeat_02081f20_2;
struct ItemTable_0201099c_10;
struct Struct_ov003_02179e18;
struct ItemInfoPanel_ov003_02178910;

extern "C" void *GetParty_02010828(GameState *gameState);

extern "C" int CountShopSellListItems_ov003_02179f34(char *shop);
extern "C" short GetMenuLayoutWindowFirstSelectableTextId_02080468(void *menuLayout, int windowId);
extern "C" int func_ov003_02175f20(void *arg0);
extern "C" void ShowShopSellList_ov003_02177dd4(void *shop);
extern "C" void ShowShopEquipComparison_ov003_021769ec(void *shop);
extern "C" void SetMenuLayoutWindowCursorMark_02081ea4(struct MenuLayout_0207fdcc_2 *menuLayout, int windowId, int hasCursorMark);
extern "C" void SetMenuLayoutWindowPalette_02080c68(void *menuLayout, int windowId, int palette);
extern "C" void ResetKeyRepeat_0208203c(struct KeyRepeat_02081f20_2 *keyRepeat);
extern "C" void func_ov003_021748c4(unsigned char *arg0);
extern "C" void func_ov003_0217a14c(void *arg0);
extern "C" void SetItemInfoPanelItem_ov023_021dcae0(struct ItemInfoPanel_ov003_02178910 *panel, int itemId);
extern "C" int IsShopConfirmPressed_ov003_021765b4(void *shop);
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760 *manager, int soundEffectIndex, int handle);
struct ItemData_0201099c_9 {
    char unknown_0_[8];
    unsigned int unknown_8_;
};
extern "C" struct ItemData_0201099c_9 *FindItemData_020dedd0(struct ItemTable_0201099c_10 *itemTable, int itemId);
extern "C" void CloseMenuLayoutWindowsExcept_0207fdf0(struct MenuLayout_0207fdf0_2 *menuLayout, int windowId);
extern "C" int func_ov003_02179da8(void *arg0, int arg1);
extern "C" int IsShopCancelPressed_ov003_021766e8(void *shop);
extern "C" void func_ov003_02177208(char *arg0);
extern "C" void func_ov003_0217726c(char *arg0);
extern "C" int func_ov003_02178218(void *arg0);
extern "C" int UpdateKeyRepeat_02081f20(void *keyRepeat, int elapsedFrames);
extern "C" unsigned short func_ov003_0217b200(void **arg0);
extern "C" int GetEquipmentBagItemCount_0207c7a0(void *bag, int itemId, int category);
extern "C" unsigned int func_ov003_02179e18(struct Struct_ov003_02179e18 *arg0);
extern "C" int func_ov003_021782a0(struct MenuLayout_0207fdcc_2 *arg0);
extern "C" void CloseMenuLayoutWindow_0207fdcc(struct MenuLayout_0207fdcc_2 *menuLayout, int windowId);
extern "C" void func_ov003_02176468(unsigned char *arg0);
extern "C" int func_ov003_021764f4(unsigned char *arg0);
extern "C" void func_ov003_02175d78(char *arg0);
extern "C" void func_ov003_02175df4(void *arg0);

extern struct SoundEffectManager_02108760 gSoundEffectManager_02108760;

static inline int inline_ov003_0217b430(struct ItemData_0201099c_9 *arg0) {
    unsigned int var0 = arg0->unknown_8_;
    return (int) ((var0 << 18) >> 30);
}

// USA: UpdateShopSellEquipment_ov003_0217b430
extern "C" ARM void UpdateShopSellEquipment_ov003_0217b430(unsigned char *shop) {
    GameState *gameState = GameState::GetInstance();
    char *party   = (char *) GetParty_02010828(gameState);
    void *menuLayout     = *(void **) (shop + REGIONAL_OFFSET(0x818, 0x89c));
    int step         = *(unsigned char *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x3f);

    if (step == 0) {
        int itemCount               = CountShopSellListItems_ov003_02179f34((char *) shop);
        unsigned short *shopFlags = (unsigned short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x46);
        *shopFlags                = (unsigned short) (*shopFlags & ~0x400);
        if (itemCount > 5) {
            *shopFlags = (unsigned short) (*shopFlags | 0x400);
        }
        *(short *) (shop + 0xf00 + REGIONAL_OFFSET(0x7a, 0xfe)) = 0x1e;
        if (*(short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0xe) < 0) {
            *(short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0xe) = GetMenuLayoutWindowFirstSelectableTextId_02080468(menuLayout, *(short *) (shop + 0xf00 + REGIONAL_OFFSET(0x7a, 0xfe)));
        }
        *(short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x3a)         = (short) func_ov003_02175f20(shop);
        *(unsigned char *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x3c) = 1;
        ShowShopSellList_ov003_02177dd4(shop);
        ShowShopEquipComparison_ov003_021769ec(shop);
        SetMenuLayoutWindowCursorMark_02081ea4((struct MenuLayout_0207fdcc_2 *) menuLayout, *(short *) (shop + 0xf00 + REGIONAL_OFFSET(0x7a, 0xfe)), 0);
        SetMenuLayoutWindowPalette_02080c68(menuLayout, *(short *) (shop + 0xf00 + REGIONAL_OFFSET(0x7a, 0xfe)), 0);
        ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2 *) (shop + REGIONAL_OFFSET(0x808, 0x88c)));
        *(void **) (shop + REGIONAL_OFFSET(0xf74, 0xff8))                 = 0;
        *(unsigned char *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x3f) = 1;
        func_ov003_021748c4(shop);
        return;
    }

    if (step == 1) {
        short previousItemId               = *(short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x3a);
        *(void **) (shop + REGIONAL_OFFSET(0xf74, 0xff8)) = shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0xe;
        func_ov003_0217a14c(shop);
        SetItemInfoPanelItem_ov023_021dcae0((struct ItemInfoPanel_ov003_02178910 *) (shop + 0x3c), *(short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x3a));
        if (IsShopConfirmPressed_ov003_021765b4(shop) != 0 && previousItemId == *(short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x3a)) {
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
            ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2 *) (shop + REGIONAL_OFFSET(0x808, 0x88c)));
            *(void **) (shop + REGIONAL_OFFSET(0xf74, 0xff8)) = 0;
            *(void **) (shop + 8) =
                FindItemData_020dedd0((struct ItemTable_0201099c_10 *) (shop + REGIONAL_OFFSET(0x7f0, 0x874)), *(short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x3a));
            if (*(void **) (shop + 8) == 0) return;
            *(short *) (shop + 0xf00 + REGIONAL_OFFSET(0x78, 0xfc)) = *(short *) (shop + 0xf00 + REGIONAL_OFFSET(0x7a, 0xfe));
            SetMenuLayoutWindowPalette_02080c68(menuLayout, *(short *) (shop + 0xf00 + REGIONAL_OFFSET(0x7a, 0xfe)), 1);
            SetMenuLayoutWindowPalette_02080c68(menuLayout, 4, 1);
            SetMenuLayoutWindowPalette_02080c68(menuLayout, 5, 1);
            SetMenuLayoutWindowPalette_02080c68(menuLayout, 6, 1);
            SetMenuLayoutWindowPalette_02080c68(menuLayout, 7, 1);
            *(unsigned char *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x3f) = 2;
            if (inline_ov003_0217b430(*(struct ItemData_0201099c_9 **) (shop + 8)) == 0) {
                CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2 *) menuLayout, 0);
                *(short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x36)          = 0x12;
                *(unsigned char *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x3f)  = 0;
                unsigned short newFlags                           = *(unsigned short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x46);
#if defined(jpn)
                newFlags = (unsigned short) (newFlags | 0x20);
#else
                newFlags                                          = (unsigned short) ((newFlags | 0x20) & ~0x2000);
#endif
                *(unsigned short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x46) = newFlags;
                return;
            }
            int sellLimit = func_ov003_02179da8(*(void **) (shop + 8), 1);
            switch (sellLimit) {
                case 1:
                    CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2 *) menuLayout, 0);
                    *(short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x36)         = 0xd;
                    *(unsigned char *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x3f) = 6;
                    *(unsigned short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x46) =
                        (unsigned short) (*(unsigned short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x46) | 0x2000);
                    if (inline_ov003_0217b430(*(struct ItemData_0201099c_9 **) (shop + 8)) != 2) return;
                    *(short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x36)         = 0x11;
                    *(unsigned char *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x3f) = 4;
                    return;
                case 2:
                    CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2 *) menuLayout, 0);
                    *(short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x36)         = 0x1c;
                    *(unsigned char *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x3e) = 1;
                    *(unsigned char *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x3f) = 0;
                    *(unsigned short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x46) =
                        (unsigned short) (*(unsigned short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x46) | 0x2000);
                    return;
                default: return;
            }
        }
        if (IsShopCancelPressed_ov003_021766e8(shop) == 0) return;
        ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2 *) (shop + REGIONAL_OFFSET(0x808, 0x88c)));
        *(void **) (shop + REGIONAL_OFFSET(0xf74, 0xff8)) = 0;
        CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2 *) menuLayout, 0);
        *(unsigned char *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x3e)  = 7;
        *(unsigned char *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x3f)  = 1;
        *(unsigned short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x46) = (unsigned short) (*(unsigned short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x46) | 0x2000);
        return;
    }

    if (step == 2) {
        func_ov003_02177208((char *) shop);
        func_ov003_0217726c((char *) shop);
        ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2 *) (shop + REGIONAL_OFFSET(0x808, 0x88c)));
        *(unsigned char *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x3f) = 3;
        *(unsigned char *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x4a) = 0;
        return;
    }

    if (step == 3) {
        int quantityDelta             = 0;
        unsigned char touchRepeatTimer = *(unsigned char *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x4a);
        if (touchRepeatTimer < 5) {
            *(unsigned char *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x4a) = (unsigned char) (touchRepeatTimer + 1);
        } else {
            quantityDelta = func_ov003_02178218(shop);
            if (quantityDelta != 0) {
                *(unsigned char *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x4a) = 0;
            }
        }
        GameState *currentGameState = GameState::GetInstance();
        int elapsedFrames     = (int) currentGameState->GetTickCount();
        int keyEvent     = UpdateKeyRepeat_02081f20(shop + REGIONAL_OFFSET(0x808, 0x88c), elapsedFrames);
        if ((unsigned short) (keyEvent + 0xffff) <= 1) {
            unsigned short repeatedKey = func_ov003_0217b200((void **) (shop + REGIONAL_OFFSET(0x808, 0x88c)));
            if (repeatedKey == 0x40)
                quantityDelta = 1;
            else if (repeatedKey == 0x80)
                quantityDelta = -1;
            else if (repeatedKey == 0x20)
                quantityDelta = 0x63;
            else if (repeatedKey == 0x10)
                quantityDelta = ~0x62;
        }
        if (quantityDelta != 0) {
            int newQuantity          = *(unsigned char *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x3c) + quantityDelta;
            int maxQuantity           = GetEquipmentBagItemCount_0207c7a0(party + 0x1d4, *(short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x3a), 9);
            unsigned int sellableCount = func_ov003_02179e18(*(struct Struct_ov003_02179e18 **) (shop + 8));
            if ((int) sellableCount < maxQuantity) maxQuantity = (int) sellableCount;
            if (maxQuantity < newQuantity) newQuantity = maxQuantity;
            if (newQuantity <= 1) newQuantity = 1;
            *(unsigned char *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x4b) = (*(unsigned char *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x3c) < newQuantity) ? 1 : 0;
            *(unsigned char *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x4c) = (newQuantity < *(unsigned char *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x3c)) ? 1 : 0;
            *(unsigned char *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x3c) = (unsigned char) newQuantity;
            func_ov003_02177208((char *) shop);
            func_ov003_0217726c((char *) shop);
        }
        int touchChoice = func_ov003_021782a0((struct MenuLayout_0207fdcc_2 *) shop);
        if (g_keyManager.TestKeysPressed(0x401) != 0 || touchChoice == 1) {
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
            CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2 *) menuLayout, 0);
            *(short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x36) = 0xd;
            if (*(unsigned char *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x3c) > 1) {
                *(short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x36) = 0x20;
            }
            *(unsigned char *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x3f) = 6;
            *(unsigned short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x46) =
                (unsigned short) (*(unsigned short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x46) | 0x2000);
            ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2 *) (shop + REGIONAL_OFFSET(0x808, 0x88c)));
            if (inline_ov003_0217b430(*(struct ItemData_0201099c_9 **) (shop + 8)) != 2) return;
            *(short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x36)         = 0x11;
            *(unsigned char *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x3f) = 4;
            return;
        }
        if (g_keyManager.TestKeysPressed(2) != 0 || touchChoice == -1) {
            CloseMenuLayoutWindow_0207fdcc((struct MenuLayout_0207fdcc_2 *) menuLayout, 9);
            CloseMenuLayoutWindow_0207fdcc((struct MenuLayout_0207fdcc_2 *) menuLayout, 0xa);
            ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2 *) (shop + REGIONAL_OFFSET(0x808, 0x88c)));
            *(unsigned char *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x3f) = 0;
        }
        return;
    }

    if (step == 4) {
        func_ov003_02176468(shop);
        *(unsigned char *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x3f) = 5;
        return;
    }

    if (step == 5) {
        int choice = func_ov003_021764f4(shop);
        if (choice == -1) goto fail5;
        if (choice != 1) return;
        *(short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x36)         = 0x10;
        *(unsigned char *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x3f) = 6;
        return;
    fail5:
        *(short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x36)          = 0x30;
        *(unsigned char *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x3f)  = 0;
        *(unsigned short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x46) = (unsigned short) (*(unsigned short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x46) | 0x20);
        return;
    }

    if (step == 6) {
        func_ov003_02176468(shop);
        *(unsigned char *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x3f) = 7;
        return;
    }

    if (step == 7) {
        int choice = func_ov003_021764f4(shop);
        if (choice == -1) goto fail7;
        if (choice != 1) return;
        func_ov003_02175d78((char *) shop);
        func_ov003_02175df4(shop);
        *(short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x36)          = 0xe;
        *(unsigned char *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x3e)  = 7;
        *(unsigned char *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x3f)  = 1;
        *(unsigned short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x46) = (unsigned short) (*(unsigned short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x46) | 0x20);
        return;
    fail7:
        *(short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x36)          = 0x30;
        *(unsigned char *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x3e)  = 8;
        *(unsigned char *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x3f)  = 0;
        *(unsigned short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x46) = (unsigned short) (*(unsigned short *) (shop + REGIONAL_OFFSET(0xf7c, 0x1000) + 0x46) | 0x20);
        return;
    }
}
