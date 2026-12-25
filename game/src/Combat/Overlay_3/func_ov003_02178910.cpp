#include <globaldefs.h>
#include "Combat/Main/BattleList.h"
#include "Memory/SafeAllocator.h"
#include "GameState/GameState.h"
#include "Input/Input.h"

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif


#if defined(jpn)
enum { Enum_ov003_02178910_0 = 0x84, Enum_ov003_02178910_54 = 0x2a };
#else
enum { Enum_ov003_02178910_0 = 0, Enum_ov003_02178910_54 = 0x36 };
#endif

struct Struct_0203d028_2 {
    int unknown_0_;
    int unknown_4_;
    struct Struct_0203d028_3* unknown_8_[0xe9];
};
struct Struct_0203d028_3 {
    unsigned short unknown_0_;
    char unknown_2_[0x132];
    struct BaseCombatStats* unknown_134_;
    struct ModifiableCombatStats* unknown_138_;
};
struct GameState;
extern "C" void* GetParty_02010828(GameState*);

struct MenuLayout_0207fdcc_2;
struct MenuLayout_0207fdf0_2;
struct SoundEffectManager_02108760;
struct KeyRepeat_02081f20_2;
struct ItemTable_0201099c_10;
struct ItemData_0201099c_9 { char unknown_0_[8]; unsigned int category_8_0_ : 4; };
struct ItemInfoPanel_ov003_02178910;
struct ItemBag_0207cf30_3 { short* pItemIds_0_; signed char* pCounts_4_; short slotCount_8_; };

extern "C" unsigned char* func_02053c6c(unsigned char* arg0);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState*);

extern "C" short GetMenuLayoutWindowFirstSelectableTextId_02080468(void* menuLayout, int windowId);
extern "C" void SetMenuLayoutWindowPalette_02080c68(void* menuLayout, int windowId, int palette);
extern "C" void SetMenuLayoutWindowCursorMark_02081ea4(struct MenuLayout_0207fdcc_2* menuLayout, int windowId, int hasCursorMark);
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" void ResetKeyRepeat_0208203c(struct KeyRepeat_02081f20_2* keyRepeat);
extern "C" struct ItemData_0201099c_9* FindItemData_020dedd0(struct ItemTable_0201099c_10* itemTable, int itemId);
extern "C" void CloseMenuLayoutWindow_0207fdcc(struct MenuLayout_0207fdcc_2* menuLayout, int windowId);
extern "C" void CloseMenuLayoutWindowsExcept_0207fdf0(struct MenuLayout_0207fdf0_2* menuLayout, int windowId);
extern "C" signed char GetBagItemCount_020a0b3c(struct ItemBag_0207cf30_3* bag, int itemId);
extern "C" unsigned int GetShopItemPrice_ov003_02175898(char* shop, void* item);
extern "C" int func_ov003_021758cc(char* arg0, int arg1);
extern "C" void func_ov003_02175924(char* arg0);
extern "C" int GetItemBuyPrice_020de194(void* item);
extern "C" int GetMessageWindow_020421a0();
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void SetFlag_0206df6c(void* flagManager, unsigned char* flags, int flagIndex, int isSet);
extern "C" void InitItemTable_020de824(void* itemTable);
extern "C" void ResetItemContext_0207cbe8(char* itemContext);
extern "C" unsigned int _u32_div_f(unsigned int arg0, unsigned int arg1);

extern "C" void func_ov003_02178548(void* arg0);
extern "C" void ShowShopItemList_ov003_021767ec(void* shop);
extern "C" void ShowShopEquipComparison_ov003_021769ec(void* shop);
extern "C" void func_ov003_02176ed4(void* arg0);
extern "C" void ShowShopMemberHeldCounts_ov003_02176f94(void* shop);
extern "C" void func_ov003_021748c4(unsigned char* arg0);
extern "C" void func_ov003_021785d4(unsigned char* arg0);
extern "C" void SetItemInfoPanelItem_ov023_021dcae0(struct ItemInfoPanel_ov003_02178910* panel, int itemId);
extern "C" void DrawItemInfoPanelStats_ov023_021ddf5c(void* panel);
extern "C" int IsShopConfirmPressed_ov003_021765b4(void* shop);
extern "C" int IsShopCancelPressed_ov003_021766e8(void* shop);
extern "C" ARM int func_ov003_021764f4(unsigned char* arg0);
extern "C" int func_ov003_021784bc(void* arg0, int arg1, unsigned int arg2, int arg3);
extern "C" void func_ov003_02176468(unsigned char* arg0);
extern "C" void func_ov003_02177208(char* arg0);
extern "C" void func_ov003_0217726c(char* arg0);
extern "C" void func_ov003_02177300(char* arg0);
extern "C" void func_ov003_02177410(void* arg0);
extern "C" void ShowShopMemberEquipComparison_ov003_02177550(void* shop);
extern "C" void ShowShopMemberList_ov003_02177820(char* shop);
extern "C" int func_ov003_02178218(void* arg0);
extern "C" int func_ov003_021782a0(struct MenuLayout_0207fdcc_2* arg0);
extern "C" void func_ov003_02175cb0(char* arg0, int arg1);
extern "C" void EquipBoughtItem_ov003_0217599c(void* shop);
extern "C" int GetEquipRestrictions_020dd4c4(int memberIndex, void* item);
extern "C" int func_ov003_0217839c(int arg0, void* arg1);
extern "C" void* func_ov003_02179cfc(char* arg0, int arg1, void* arg2);
extern "C" void* func_0205ec34(void);
extern "C" int UpdateKeyRepeat_02081f20(void* keyRepeat, int elapsedFrames);
extern "C" void AddItemToPartyMember_0207ccf0(void* itemContext, int itemId, int count, int memberIndex, int isBagAllowed, int isOverflowToHeldItems, int arg6);

extern struct SoundEffectManager_02108760 gSoundEffectManager_02108760;

static inline void inline_ov003_02178910(unsigned char* arg0, signed char arg1) {
    *(signed char*)(arg0 + (0x7b6 - Enum_ov003_02178910_0)) = arg1;
    DrawItemInfoPanelStats_ov023_021ddf5c(arg0 + 0x3c);
}

static inline int inline_ov003_02178910_2(struct ItemData_0201099c_9* arg0) { return arg0->category_8_0_ <= 7; }

// USA: UpdateShopBuy_ov003_02178910
extern "C" ARM void UpdateShopBuy_ov003_02178910(unsigned char* shop) {
    struct Struct_0203d028_2* gameState = (Struct_0203d028_2*)GameState::GetInstance();
    void* party = GetParty_02010828((GameState*)gameState);
    struct MenuLayout_0207fdcc_2* menuLayout = *(struct MenuLayout_0207fdcc_2**)(shop + (0x89c - Enum_ov003_02178910_0));
    int step = *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0));

    if (step == 0) {
        CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2*)menuLayout, 0);
        (*(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)))++;
        return;
    }

    if (step == 1) {
        *(short*)(shop + (0xf00 + 0xfe - Enum_ov003_02178910_0)) = 3;
        if (*(short*)(shop + (0x1000 + 6 - Enum_ov003_02178910_0)) < 0) {
            short cursorTextId = GetMenuLayoutWindowFirstSelectableTextId_02080468(menuLayout, *(short*)(shop + (0xf00 + 0xfe - Enum_ov003_02178910_0)));
            *(short*)(shop + (0x1000 + 6 - Enum_ov003_02178910_0)) = cursorTextId;
        }
        *(short*)((char*)menuLayout + Enum_ov003_02178910_54) = *(short*)(shop + (0x1000 + 6 - Enum_ov003_02178910_0));
        SetMenuLayoutWindowPalette_02080c68(menuLayout, *(short*)(shop + (0xf00 + 0xfe - Enum_ov003_02178910_0)), 0);
        SetMenuLayoutWindowCursorMark_02081ea4(menuLayout, *(short*)(shop + (0xf00 + 0xfe - Enum_ov003_02178910_0)), 0);
        func_ov003_02178548(shop);
        ShowShopItemList_ov003_021767ec(shop);
        ShowShopEquipComparison_ov003_021769ec(shop);
        func_ov003_02176ed4(shop);
        ShowShopMemberHeldCounts_ov003_02176f94(shop);
        ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2*)(shop + (0x88c - Enum_ov003_02178910_0)));
        *(void**)(shop + (0xff8 - Enum_ov003_02178910_0)) = 0;
        (*(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)))++;
        func_ov003_021748c4(shop);
        if (*(unsigned char*)(shop + (0x1000 + 0x4d - Enum_ov003_02178910_0)) != 0) {
            signed char memberIndex = -1;
            inline_ov003_02178910(shop, memberIndex);
            *(unsigned char*)(shop + (0x1000 + 0x4d - Enum_ov003_02178910_0)) = 0;
        }
        return;
    }

    if (step == 2) {
        short previousItemId = *(short*)(shop + (0x1000 + 0x3a - Enum_ov003_02178910_0));
        *(void**)(shop + (0xff8 - Enum_ov003_02178910_0)) = shop + (0x1000 + 6 - Enum_ov003_02178910_0);
        func_ov003_021785d4(shop);
        signed char memberIndex = -1;
        *(signed char*)(shop + (0x7b6 - Enum_ov003_02178910_0)) = memberIndex;
        SetItemInfoPanelItem_ov023_021dcae0((struct ItemInfoPanel_ov003_02178910*)(shop + 0x3c), *(short*)(shop + (0x1000 + 0x3a - Enum_ov003_02178910_0)));
        int isConfirmed = IsShopConfirmPressed_ov003_021765b4(shop);
        if (isConfirmed != 0 && previousItemId == *(short*)(shop + (0x1000 + 0x3a - Enum_ov003_02178910_0))) {
            *(unsigned char*)(shop + (0x1000 + 0x3c - Enum_ov003_02178910_0)) = 1;
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
            ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2*)(shop + (0x88c - Enum_ov003_02178910_0)));
            *(void**)(shop + (0xff8 - Enum_ov003_02178910_0)) = 0;
            struct ItemData_0201099c_9* item = FindItemData_020dedd0((struct ItemTable_0201099c_10*)(shop + (0x874 - Enum_ov003_02178910_0)), *(short*)(shop + (0x1000 + 0x3a - Enum_ov003_02178910_0)));
            *(void**)(shop + 8) = item;
            if (item == 0) return;
            int category = item->category_8_0_;
            int remainingCapacity = func_ov003_021784bc(party, *(short*)(shop + (0x1000 + 0x3a - Enum_ov003_02178910_0)), category, *(int*)(shop + (0x1000 + 0x30 - Enum_ov003_02178910_0)));
            if (remainingCapacity == 0) {
                CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2*)menuLayout, 0);
                *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 0x1b;
                *(short*)(shop + (0x1000 + 0x38 - Enum_ov003_02178910_0)) = 4;
                *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)) = 1;
                *(short*)(shop + (0x1000 + 0 - Enum_ov003_02178910_0)) = -1;
                *(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_02178910_0)) |= 0x20;
                return;
            }
            int isAffordable = func_ov003_021758cc((char*)shop, *(unsigned char*)(shop + (0x1000 + 0x3c - Enum_ov003_02178910_0)));
            if (isAffordable != 0) {
                struct ItemData_0201099c_9* item = *(struct ItemData_0201099c_9**)(shop + 8);
                unsigned short pricePercent = *(unsigned short*)(shop + (0x800 + 0x6c - Enum_ov003_02178910_0));
                int memberCount = *(int*)(shop + (0x1000 + 0x30 - Enum_ov003_02178910_0));
                int buyPrice = GetItemBuyPrice_020de194(item);
                int priceHundredths = pricePercent * buyPrice;
                void* party = GetParty_02010828((GameState*)(Struct_0203d028_2*)GameState::GetInstance());
                int category = item->category_8_0_;
                int remainingCapacity = func_ov003_021784bc(party, *(short*)((char*)item + 0x18), category, memberCount);
                int isOnlyOneBuyable;
                if (remainingCapacity == 1) {
                    isOnlyOneBuyable = 1;
                } else {
                    unsigned int unitPrice = _u32_div_f((unsigned int)priceHundredths, 100);
                    unsigned int gold = *(unsigned int*)((char*)party + 0xf6c);
                    isOnlyOneBuyable = (gold < (unitPrice << 1)) ? 1 : 0;
                }
                if (isOnlyOneBuyable != 0) {
                    CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2*)menuLayout, 0);
                    *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 2;
                    *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)) = 5;
                    return;
                }
                SetMenuLayoutWindowPalette_02080c68(menuLayout, 3, 1);
                SetMenuLayoutWindowPalette_02080c68(menuLayout, 4, 1);
                SetMenuLayoutWindowPalette_02080c68(menuLayout, 5, 1);
                SetMenuLayoutWindowPalette_02080c68(menuLayout, 6, 1);
                SetMenuLayoutWindowPalette_02080c68(menuLayout, 7, 1);
                SetMenuLayoutWindowPalette_02080c68(menuLayout, 8, 1);
                SetMenuLayoutWindowPalette_02080c68(menuLayout, 0x19, 1);
                SetMenuLayoutWindowPalette_02080c68(menuLayout, 0x1a, 1);
                SetMenuLayoutWindowPalette_02080c68(menuLayout, 0x1b, 1);
                SetMenuLayoutWindowPalette_02080c68(menuLayout, 0x1c, 1);
                *(short*)(shop + (0xf00 + 0xfc - Enum_ov003_02178910_0)) = *(short*)(shop + (0xf00 + 0xfe - Enum_ov003_02178910_0));
                (*(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)))++;
                return;
            }
            CloseMenuLayoutWindow_0207fdcc(menuLayout, 3);
            CloseMenuLayoutWindow_0207fdcc(menuLayout, 4);
            CloseMenuLayoutWindow_0207fdcc(menuLayout, 5);
            CloseMenuLayoutWindow_0207fdcc(menuLayout, 6);
            CloseMenuLayoutWindow_0207fdcc(menuLayout, 7);
            CloseMenuLayoutWindow_0207fdcc(menuLayout, 8);
            CloseMenuLayoutWindow_0207fdcc(menuLayout, 0x19);
            CloseMenuLayoutWindow_0207fdcc(menuLayout, 0x1a);
            CloseMenuLayoutWindow_0207fdcc(menuLayout, 0x1b);
            CloseMenuLayoutWindow_0207fdcc(menuLayout, 0x1c);
            *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 7;
            *(unsigned char*)(shop + (0x1000 + 0x3e - Enum_ov003_02178910_0)) = 1;
            *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)) = 0;
            *(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_02178910_0)) |= 0x2000;
            return;
        }
        int isCancelled = IsShopCancelPressed_ov003_021766e8(shop);
        if (isCancelled == 0) return;
        ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2*)(shop + (0x88c - Enum_ov003_02178910_0)));
        *(void**)(shop + (0xff8 - Enum_ov003_02178910_0)) = 0;
        *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 0xa;
        *(unsigned char*)(shop + (0x1000 + 0x3e - Enum_ov003_02178910_0)) = 1;
        *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)) = 0;
        CloseMenuLayoutWindow_0207fdcc(menuLayout, 3);
        CloseMenuLayoutWindow_0207fdcc(menuLayout, 4);
        CloseMenuLayoutWindow_0207fdcc(menuLayout, 5);
        CloseMenuLayoutWindow_0207fdcc(menuLayout, 6);
        CloseMenuLayoutWindow_0207fdcc(menuLayout, 7);
        CloseMenuLayoutWindow_0207fdcc(menuLayout, 8);
        CloseMenuLayoutWindow_0207fdcc(menuLayout, 0x19);
        CloseMenuLayoutWindow_0207fdcc(menuLayout, 0x1a);
        CloseMenuLayoutWindow_0207fdcc(menuLayout, 0x1b);
        CloseMenuLayoutWindow_0207fdcc(menuLayout, 0x1c);
        *(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_02178910_0)) |= 0x2000;
        return;
    }

    if (step == 3) {
        func_ov003_02177208((char*)shop);
        func_ov003_0217726c((char*)shop);
        ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2*)(shop + (0x88c - Enum_ov003_02178910_0)));
        (*(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)))++;
        *(unsigned char*)(shop + (0x1000 + 0x4a - Enum_ov003_02178910_0)) = 0;
        return;
    }

    if (step == 4) {
        unsigned char touchRepeatTimer = *(unsigned char*)(shop + (0x1000 + 0x4a - Enum_ov003_02178910_0));
        int quantityDelta = 0;
        if (touchRepeatTimer < 5) {
            *(unsigned char*)(shop + (0x1000 + 0x4a - Enum_ov003_02178910_0)) = touchRepeatTimer + 1;
        } else {
            quantityDelta = func_ov003_02178218(shop);
            if (quantityDelta != 0) {
                *(unsigned char*)(shop + (0x1000 + 0x4a - Enum_ov003_02178910_0)) = 0;
            }
        }

        struct Struct_0203d028_2* gameState = (Struct_0203d028_2*)GameState::GetInstance();
        int elapsedFrames = ((GameState*)gameState)->GetTickCount();
        int keyEvent = UpdateKeyRepeat_02081f20(shop + (0x8c + 0x800 - Enum_ov003_02178910_0), elapsedFrames);
        if ((unsigned short)(keyEvent + 0xffff) <= 1) {
            void* repeatedKey = *(void**)(shop + (0x88c - Enum_ov003_02178910_0));
            int key = (repeatedKey != 0) ? *(unsigned short*)repeatedKey : 0;
            if (key == 0x40) quantityDelta = 1;
            else if (key == 0x80) quantityDelta = -1;
            else if (key == 0x20) quantityDelta = 0x83;
            else if (key == 0x10) quantityDelta = ~0x82;
        }

        if (quantityDelta != 0) {
            int newQuantity = *(unsigned char*)(shop + (0x1000 + 0x3c - Enum_ov003_02178910_0)) + quantityDelta;
            int unitPrice = GetShopItemPrice_ov003_02175898((char*)shop, *(void**)(shop + 8));
            unsigned int priceDivisor = (unitPrice == 0) ? 1 : unitPrice;
            int affordableCount = _u32_div_f(*(unsigned int*)((char*)party + 0xf6c), priceDivisor);
            struct ItemData_0201099c_9* item = *(struct ItemData_0201099c_9**)(shop + 8);
            int category = 0xa;
            if (item != 0) category = item->category_8_0_;
            int maxQuantity = func_ov003_021784bc(party, *(short*)(shop + (0x1000 + 0x3a - Enum_ov003_02178910_0)), category, *(int*)(shop + (0x1000 + 0x30 - Enum_ov003_02178910_0)));
            if (affordableCount < maxQuantity) maxQuantity = affordableCount;
            if (maxQuantity < newQuantity) newQuantity = maxQuantity;
            if (newQuantity <= 1) newQuantity = 1;
            *(unsigned char*)(shop + (0x1000 + 0x4b - Enum_ov003_02178910_0)) = (*(unsigned char*)(shop + (0x1000 + 0x3c - Enum_ov003_02178910_0)) < newQuantity) ? 1 : 0;
            *(unsigned char*)(shop + (0x1000 + 0x4c - Enum_ov003_02178910_0)) = (newQuantity < *(unsigned char*)(shop + (0x1000 + 0x3c - Enum_ov003_02178910_0))) ? 1 : 0;
            *(unsigned char*)(shop + (0x1000 + 0x3c - Enum_ov003_02178910_0)) = newQuantity;
            func_ov003_02177208((char*)shop);
            func_ov003_0217726c((char*)shop);
        }

        int touchChoice = func_ov003_021782a0((struct MenuLayout_0207fdcc_2*)shop);
        int isConfirmPressed = g_keyManager.TestKeysPressed(0x401);
        if (isConfirmPressed != 0 || touchChoice == 1) {
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
            CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2*)menuLayout, 0);
            *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 0x1f;
            if (*(unsigned char*)(shop + (0x1000 + 0x3c - Enum_ov003_02178910_0)) == 1) {
                *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 2;
            }
            (*(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)))++;
            ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2*)(shop + (0x88c - Enum_ov003_02178910_0)));
            return;
        }

        int isCancelPressed = g_keyManager.TestKeysPressed(2);
        if (isCancelPressed != 0 || touchChoice == -1) {
            CloseMenuLayoutWindow_0207fdcc(menuLayout, 9);
            CloseMenuLayoutWindow_0207fdcc(menuLayout, 0xa);
            ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2*)(shop + (0x88c - Enum_ov003_02178910_0)));
            *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)) = 1;
        }
        return;
    }

    if (step == 5) {
        func_ov003_02176468(shop);
        (*(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)))++;
        return;
    }

    if (step == 6) {
        int choice = func_ov003_021764f4(shop);
        if (choice != -1) {
            if (choice != 1) return;

            *(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_02178910_0)) &= ~0x1000;
            func_ov003_02175924((char*)shop);
            CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2*)menuLayout, 0);
            struct ItemData_0201099c_9* item = *(struct ItemData_0201099c_9**)(shop + 8);
            if (inline_ov003_02178910_2(item)) {
                *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 3;
                (*(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)))++;
                if (*(int*)(shop + (0x1000 + 0x30 - Enum_ov003_02178910_0)) != 1) return;

                int protagonistObjectIndex = GetProtagonistObjectIndex_020100a8((GameState*)gameState);
                *(unsigned char*)(shop + (0x1000 + 0x43 - Enum_ov003_02178910_0)) = protagonistObjectIndex;
                int restrictions = GetEquipRestrictions_020dd4c4(*(signed char*)(shop + (0x1000 + 0x43 - Enum_ov003_02178910_0)), *(void**)(shop + 8));
                if (restrictions == 0) return;

                func_ov003_02175cb0((char*)shop, 0);
                *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 9;
                *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)) = 1;
                *(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_02178910_0)) |= 0x20;
                return;
            }

            *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 0x15;
            *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)) = 0xb;
            short shopId = *(short*)(shop + (0x1000 + 0x34 - Enum_ov003_02178910_0));
        short itemId = *(short*)(shop + (0x1000 + 0x3a - Enum_ov003_02178910_0));
        if (shopId == 0x20 && itemId == 0x55f0) {
                void* flagManager = func_0205ec34();
                SetFlag_0206df6c(flagManager, (unsigned char*)flagManager + 0x8c, 0x1139, 1);
            }
            return;
        }

        CloseMenuLayoutWindow_0207fdcc(menuLayout, 9);
        CloseMenuLayoutWindow_0207fdcc(menuLayout, 0xa);
        CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2*)menuLayout, 0);
        *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 0x2f;
        *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)) = 1;
        *(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_02178910_0)) |= 0x20;
        return;
    }

    if (step == 7) {
        func_ov003_02176468(shop);
        (*(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)))++;
        return;
    }

    if (step == 8) {
        int choice = func_ov003_021764f4(shop);
        if (choice != -1) {
            if (choice != 1) return;

            if (*(int*)(shop + (0x1000 + 0x30 - Enum_ov003_02178910_0)) == 1) {
                int protagonistObjectIndex = GetProtagonistObjectIndex_020100a8((GameState*)gameState);
                *(unsigned char*)(shop + (0x1000 + 0x43 - Enum_ov003_02178910_0)) = protagonistObjectIndex;
                void* equippedItem = func_ov003_02179cfc((char*)shop, *(signed char*)(shop + (0x1000 + 0x43 - Enum_ov003_02178910_0)), *(void**)(shop + 8));
                int isCursed = (*(unsigned int*)((char*)equippedItem + 8) << 0xd) >> 0x1f;
                if (isCursed != 0) {
                    func_ov003_02175cb0((char*)shop, 0);
                    *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 0x1e;
                    *(short*)(shop + (0x1000 + 0x38 - Enum_ov003_02178910_0)) = 9;
                } else {
                    int isWearWithAllAwardLost = func_ov003_0217839c(*(signed char*)(shop + (0x1000 + 0x43 - Enum_ov003_02178910_0)), *(void**)(shop + 8));
                    if (isWearWithAllAwardLost != 0) {
                        *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 0x2e;
                        *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)) = 0x32;
                        return;
                    }
                    EquipBoughtItem_ov003_0217599c(shop);
                    func_ov003_02175cb0((char*)shop, 0);
                    *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 8;
                    *(short*)(shop + (0x1000 + 0x38 - Enum_ov003_02178910_0)) = 4;
                }
                *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)) = 1;
                *(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_02178910_0)) |= 0x20;
                return;
            }

            ResetMessageWindow_02043204((char*)GetMessageWindow_020421a0());
            (*(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)))++;
            return;
        }

        func_ov003_02175cb0((char*)shop, 0);
        CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2*)menuLayout, 0);
        *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 9;
        *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)) = 1;
        *(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_02178910_0)) |= 0x20;
        if (*(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_02178910_0)) & 0x1000) {
            *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 0x23;
        }
        return;
    }

    if (step == 9) {
        int memberCount = *(int*)(shop + (0x1000 + 0x30 - Enum_ov003_02178910_0));
        switch (memberCount) {
        case 2:
            *(short*)(shop + (0xf00 + 0xfe - Enum_ov003_02178910_0)) = 0xb;
            break;
        case 3:
            *(short*)(shop + (0xf00 + 0xfe - Enum_ov003_02178910_0)) = 0xc;
            break;
        case 4:
            *(short*)(shop + (0xf00 + 0xfe - Enum_ov003_02178910_0)) = 0xd;
            break;
        }

        short cursorTextId = GetMenuLayoutWindowFirstSelectableTextId_02080468(menuLayout, *(short*)(shop + (0xf00 + 0xfe - Enum_ov003_02178910_0)));
        *(short*)(shop + (0x1000 + 8 - Enum_ov003_02178910_0)) = cursorTextId;
        *(short*)((char*)menuLayout + Enum_ov003_02178910_54) = *(short*)(shop + (0x1000 + 8 - Enum_ov003_02178910_0));
        short firstSelectableTextId = GetMenuLayoutWindowFirstSelectableTextId_02080468(menuLayout, *(short*)(shop + (0xf00 + 0xfe - Enum_ov003_02178910_0)));
        short rowIndex = *(short*)(shop + (0x1000 + 8 - Enum_ov003_02178910_0)) - firstSelectableTextId;
        int memberIndex = ((int*)(shop + (0x1000 + 0x1c - Enum_ov003_02178910_0)))[rowIndex];
        *(unsigned char*)(shop + (0x1000 + 0x43 - Enum_ov003_02178910_0)) = memberIndex;
        *(unsigned char*)(shop + (0x1000 + 0x44 - Enum_ov003_02178910_0)) = *(signed char*)(shop + (0x1000 + 0x43 - Enum_ov003_02178910_0));
        func_ov003_02177300((char*)shop);
        func_ov003_02177410(shop);
        ShowShopMemberEquipComparison_ov003_02177550(shop);
        ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2*)(shop + (0x88c - Enum_ov003_02178910_0)));
        *(void**)(shop + (0xff8 - Enum_ov003_02178910_0)) = 0;
        (*(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)))++;
        inline_ov003_02178910(shop, *(signed char*)(shop + (0x1000 + 0x43 - Enum_ov003_02178910_0)));
        *(unsigned char*)(shop + (0x1000 + 0x4d - Enum_ov003_02178910_0)) = 1;
        return;
    }

    if (step == 0xa) {
        *(void**)(shop + (0xff8 - Enum_ov003_02178910_0)) = shop + (0x1000 + 8 - Enum_ov003_02178910_0);
        short firstSelectableTextId = GetMenuLayoutWindowFirstSelectableTextId_02080468(menuLayout, *(short*)(shop + (0xf00 + 0xfe - Enum_ov003_02178910_0)));
        short rowIndex = *(short*)(shop + (0x1000 + 8 - Enum_ov003_02178910_0)) - firstSelectableTextId;
        int memberIndex = ((int*)(shop + (0x1000 + 0x1c - Enum_ov003_02178910_0)))[rowIndex];
        *(unsigned char*)(shop + (0x1000 + 0x43 - Enum_ov003_02178910_0)) = memberIndex;

        if (*(short*)(shop + (0x1000 + 0 - Enum_ov003_02178910_0)) == *(short*)(*(void**)(shop + (0xff8 - Enum_ov003_02178910_0))) &&
            *(signed char*)(shop + (0x1000 + 0x44 - Enum_ov003_02178910_0)) == *(signed char*)(shop + (0x1000 + 0x43 - Enum_ov003_02178910_0))) {
        } else {
            *(unsigned char*)(shop + (0x1000 + 0x44 - Enum_ov003_02178910_0)) = *(signed char*)(shop + (0x1000 + 0x43 - Enum_ov003_02178910_0));
            func_ov003_02177410(shop);
            ShowShopMemberEquipComparison_ov003_02177550(shop);
            inline_ov003_02178910(shop, *(signed char*)(shop + (0x1000 + 0x43 - Enum_ov003_02178910_0)));
        }

        int isConfirmed = IsShopConfirmPressed_ov003_021765b4(shop);
        if (isConfirmed != 0) {
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
            ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2*)(shop + (0x88c - Enum_ov003_02178910_0)));
            *(void**)(shop + (0xff8 - Enum_ov003_02178910_0)) = 0;
            CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2*)menuLayout, 0);
            int restrictions = GetEquipRestrictions_020dd4c4(*(signed char*)(shop + (0x1000 + 0x43 - Enum_ov003_02178910_0)), *(void**)(shop + 8));
            if (restrictions != 0) {
                *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 0x19;
                *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)) = 9;
                *(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_02178910_0)) |= 0x20;
                return;
            }
            void* equippedItem = func_ov003_02179cfc((char*)shop, *(signed char*)(shop + (0x1000 + 0x43 - Enum_ov003_02178910_0)), *(void**)(shop + 8));
            int isCursed = (*(unsigned int*)((char*)equippedItem + 8) << 0xd) >> 0x1f;
            if (isCursed != 0) {
                *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 0x1e;
                *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)) = 9;
                *(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_02178910_0)) |= 0x20;
                return;
            }
            int isWearWithAllAwardLost = func_ov003_0217839c(*(signed char*)(shop + (0x1000 + 0x43 - Enum_ov003_02178910_0)), *(void**)(shop + 8));
            if (isWearWithAllAwardLost != 0) {
                *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 0x2e;
                *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)) = 0x32;
                return;
            }
            EquipBoughtItem_ov003_0217599c(shop);
            *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 8;
            *(short*)(shop + (0x1000 + 0x38 - Enum_ov003_02178910_0)) = 0x1d;
            unsigned char nextStep = 7;
            *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)) = nextStep;
            *(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_02178910_0)) |= 0x1000;
            *(signed char*)(shop + (0x7b6 - Enum_ov003_02178910_0)) = nextStep - 8;
            DrawItemInfoPanelStats_ov023_021ddf5c(shop + 0x3c);
            if (*(unsigned char*)(shop + (0x1000 + 0x3c - Enum_ov003_02178910_0)) != 0) return;
            *(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_02178910_0)) &= ~0x1000;
            *(short*)(shop + (0x1000 + 0x38 - Enum_ov003_02178910_0)) = 4;
            *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)) = 1;
            *(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_02178910_0)) |= 0x20;
            return;
        }

        int isCancelled = IsShopCancelPressed_ov003_021766e8(shop);
        if (isCancelled == 0) return;
        ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2*)(shop + (0x88c - Enum_ov003_02178910_0)));
        *(void**)(shop + (0xff8 - Enum_ov003_02178910_0)) = 0;
        CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2*)menuLayout, 0);
        func_ov003_02175cb0((char*)shop, 0);
        *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 9;
        *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)) = 1;
        *(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_02178910_0)) |= 0x20;
        if (*(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_02178910_0)) & 0x1000) {
            *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 0x23;
        }
        return;
    }

    if (step == 0xb) {
        int memberCount = *(int*)(shop + (0x1000 + 0x30 - Enum_ov003_02178910_0));
        switch (memberCount) {
        case 1: *(short*)(shop + (0xf00 + 0xfe - Enum_ov003_02178910_0)) = 0x11; break;
        case 2: *(short*)(shop + (0xf00 + 0xfe - Enum_ov003_02178910_0)) = 0x12; break;
        case 3: *(short*)(shop + (0xf00 + 0xfe - Enum_ov003_02178910_0)) = 0x13; break;
        case 4: *(short*)(shop + (0xf00 + 0xfe - Enum_ov003_02178910_0)) = 0x14; break;
        default: break;
        }

        short cursorTextId = GetMenuLayoutWindowFirstSelectableTextId_02080468(menuLayout, *(short*)(shop + (0xf00 + 0xfe - Enum_ov003_02178910_0)));
        *(short*)(shop + (0x1000 + 0xa - Enum_ov003_02178910_0)) = cursorTextId;
        *(short*)((char*)menuLayout + Enum_ov003_02178910_54) = *(short*)(shop + (0x1000 + 0xa - Enum_ov003_02178910_0));
        SetMenuLayoutWindowCursorMark_02081ea4(menuLayout, *(short*)(shop + (0xf00 + 0xfe - Enum_ov003_02178910_0)), 0);
        SetMenuLayoutWindowPalette_02080c68(menuLayout, *(short*)(shop + (0xf00 + 0xfe - Enum_ov003_02178910_0)), 0);
        ShowShopMemberList_ov003_02177820((char*)shop);
        short firstSelectableTextId = GetMenuLayoutWindowFirstSelectableTextId_02080468(menuLayout, *(short*)(shop + (0xf00 + 0xfe - Enum_ov003_02178910_0)));
        short rowIndex = *(short*)(shop + (0x1000 + 0xa - Enum_ov003_02178910_0)) - firstSelectableTextId;
        int memberIndex = ((int*)(shop + (0x1000 + 0x1c - Enum_ov003_02178910_0)))[rowIndex];
        *(unsigned char*)(shop + (0x1000 + 0x43 - Enum_ov003_02178910_0)) = memberIndex;
        *(unsigned char*)(shop + (0x1000 + 0x44 - Enum_ov003_02178910_0)) = *(signed char*)(shop + (0x1000 + 0x43 - Enum_ov003_02178910_0));
        ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2*)(shop + (0x88c - Enum_ov003_02178910_0)));
        *(void**)(shop + (0xff8 - Enum_ov003_02178910_0)) = 0;
        (*(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)))++;
        return;
    }

    if (step == 0xc) {
        *(void**)(shop + (0xff8 - Enum_ov003_02178910_0)) = shop + (0x1000 + 0xa - Enum_ov003_02178910_0);
        int isConfirmed = IsShopConfirmPressed_ov003_021765b4(shop);
        if (isConfirmed != 0) {
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
            ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2*)(shop + (0x88c - Enum_ov003_02178910_0)));
            *(void**)(shop + (0xff8 - Enum_ov003_02178910_0)) = 0;
            short firstSelectableTextId = GetMenuLayoutWindowFirstSelectableTextId_02080468(menuLayout, *(short*)(shop + (0xf00 + 0xfe - Enum_ov003_02178910_0)));
            short rowIndex = *(short*)(shop + (0x1000 + 0xa - Enum_ov003_02178910_0)) - firstSelectableTextId;
            int memberIndex = ((int*)(shop + (0x1000 + 0x1c - Enum_ov003_02178910_0)))[rowIndex];
            *(unsigned char*)(shop + (0x1000 + 0x43 - Enum_ov003_02178910_0)) = memberIndex;
            CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2*)menuLayout, 0);

            struct Struct_0203d028_2* gameState = (Struct_0203d028_2*)GameState::GetInstance();
            struct Struct_0203d028_3* partyMember = (Struct_0203d028_3*)((GameState*)gameState)->GetPartyMemberByIndex(*(signed char*)(shop + (0x1000 + 0x43 - Enum_ov003_02178910_0)));
            if (partyMember != 0) {
                unsigned char* memberData = func_02053c6c((unsigned char*)partyMember);
                if (memberData == 0) return;

                short i, heldCount;
                for (heldCount = 0, i = 0; i < 8; i++) {
                    if (*(short*)(memberData + 0x400 + i * 2 + 0x54) <= 0) break;
                    heldCount++;
                }

                if (*(unsigned char*)(shop + (0x1000 + 0x3c - Enum_ov003_02178910_0)) <= (8 - heldCount)) {
                    *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 0x17;
                    *(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_02178910_0)) |= 0x20;
                    *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)) = 1;
                    int* status = *(int**)((char*)partyMember + 0x130);
                    if (*status & 1) {
                        *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 0x2d;
                    }
                } else {
                    *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 0x21;
                    *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)) = 1;
                    *(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_02178910_0)) |= 0x20;
                    void* bag = GetParty_02010828((GameState*)gameState);
                    int bagItemCount = GetBagItemCount_020a0b3c((struct ItemBag_0207cf30_3*)bag, *(short*)(shop + (0x1000 + 0x3a - Enum_ov003_02178910_0)));
                    if (bagItemCount == 0x63) {
                        *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 0x22;
                    } else {
                        int isItemHeld = 0;
                        short i;
                        for (i = 0; i < 8; i++) {
                            if (*(short*)(shop + (0x1000 + 0x3a - Enum_ov003_02178910_0)) == *(short*)(memberData + 0x400 + i * 2 + 0x54)) {
                                isItemHeld = 1;
                                break;
                            }
                        }
                        if (isItemHeld == 0) {
                            *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 0x16;
                        }
                    }
                }

                unsigned char itemContext[0x38];
                ((SafeAllocator*)itemContext)->ResetAllocatorPointer();
                InitItemTable_020de824(itemContext + 0x14);
                ResetItemContext_0207cbe8((char*)itemContext);
                ResetItemContext_0207cbe8((char*)itemContext);
                *(void**)(itemContext + 0x2c) = shop + (0x874 - Enum_ov003_02178910_0);
                AddItemToPartyMember_0207ccf0(itemContext, *(short*)(shop + (0x1000 + 0x3a - Enum_ov003_02178910_0)), *(unsigned char*)(shop + (0x1000 + 0x3c - Enum_ov003_02178910_0)),
                    *(signed char*)(shop + (0x1000 + 0x43 - Enum_ov003_02178910_0)), 1, 1, 0);
                *(unsigned char*)(shop + (0x1000 + 0x4f - Enum_ov003_02178910_0)) = 0;
                return;
            }

            CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2*)menuLayout, 0);
            *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 0x18;
            *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)) = 1;
            *(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_02178910_0)) |= 0x20;
            void* bag = GetParty_02010828((GameState*)gameState);
            int bagItemCount = GetBagItemCount_020a0b3c((struct ItemBag_0207cf30_3*)bag, *(short*)(shop + (0x1000 + 0x3a - Enum_ov003_02178910_0)));
            if (*(unsigned char*)(shop + (0x1000 + 0x3c - Enum_ov003_02178910_0)) > (0x63 - bagItemCount)) {
                *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 0x37;
            }
            func_ov003_02175cb0((char*)shop, 1);
            return;
        }

        int isCancelled = IsShopCancelPressed_ov003_021766e8(shop);
        if (isCancelled == 0) return;
        CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2*)menuLayout, 0);
        ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2*)(shop + (0x88c - Enum_ov003_02178910_0)));
        *(void**)(shop + (0xff8 - Enum_ov003_02178910_0)) = 0;
        *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 0x18;
        *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)) = 1;
        *(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_02178910_0)) |= 0x20;
        void* bag = GetParty_02010828((GameState*)gameState);
        int bagItemCount = GetBagItemCount_020a0b3c((struct ItemBag_0207cf30_3*)bag, *(short*)(shop + (0x1000 + 0x3a - Enum_ov003_02178910_0)));
        if (*(unsigned char*)(shop + (0x1000 + 0x3c - Enum_ov003_02178910_0)) > (0x63 - bagItemCount)) {
            *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 0x37;
        }
        func_ov003_02175cb0((char*)shop, 1);
        return;
    }

    if (step == 0x32) {
        func_ov003_02176468(shop);
        (*(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)))++;
        return;
    }

    if (step == 0x33) {
        int choice = func_ov003_021764f4(shop);
        if (choice != -1) {
            if (choice != 1) return;

            int memberCount = *(int*)(shop + (0x1000 + 0x30 - Enum_ov003_02178910_0));
            if (memberCount == 1) {
                EquipBoughtItem_ov003_0217599c(shop);
                func_ov003_02175cb0((char*)shop, 0);
                *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 8;
                *(short*)(shop + (0x1000 + 0x38 - Enum_ov003_02178910_0)) = 4;
                *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)) = 1;
                *(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_02178910_0)) |= 0x20;
                return;
            }

            EquipBoughtItem_ov003_0217599c(shop);
            *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 8;
            *(short*)(shop + (0x1000 + 0x38 - Enum_ov003_02178910_0)) = 0x1d;
            *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)) = 7;
            *(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_02178910_0)) |= 0x1000;
            if (*(unsigned char*)(shop + (0x1000 + 0x3c - Enum_ov003_02178910_0)) != 0) return;

            *(unsigned char*)(shop + (0x1000 + 0x4f - Enum_ov003_02178910_0)) = 0;
            *(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_02178910_0)) &= ~0x1000;
            *(short*)(shop + (0x1000 + 0x38 - Enum_ov003_02178910_0)) = 4;
            *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)) = 1;
            *(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_02178910_0)) |= 0x20;
            return;
        }

        int memberCount = *(int*)(shop + (0x1000 + 0x30 - Enum_ov003_02178910_0));
        if (memberCount == 1) {
            func_ov003_02175cb0((char*)shop, 0);
            *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 9;
            *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)) = 1;
            *(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_02178910_0)) |= 0x20;
            return;
        }
        CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2*)menuLayout, 0);
        func_ov003_02175cb0((char*)shop, 0);
        *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 9;
        *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_02178910_0)) = 1;
        *(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_02178910_0)) |= 0x20;
        if (*(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_02178910_0)) & 0x1000) {
            *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_02178910_0)) = 0x23;
        }
        return;
    }
}
