#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
enum { Enum_ov003_0217a764_0 = 0x84, Enum_ov003_0217a764_54 = 0x2a };
#else
enum { Enum_ov003_0217a764_0 = 0, Enum_ov003_0217a764_54 = 0x36 };
#endif

struct MenuLayout_0207fdcc_2;
struct MenuLayout_0207fdf0_2;
struct SoundEffectManager_02108760;
struct KeyRepeat_02081f20_2;
struct ItemTable_0201099c_10;
struct ItemInfoPanel_ov003_02178910;
struct ItemData_0201099c_9;

struct Struct_ov003_0217a764 {
    char unknown_0_[8];
    unsigned int unknown_8_0_ : 12;
    unsigned int sellability_9_4_ : 2;
};

struct GameState;
extern "C" void* GetParty_02010828(GameState*);
extern "C" void func_ov003_0217a220(unsigned char* arg0);

extern "C" short GetMenuLayoutWindowFirstSelectableTextId_02080468(void* menuLayout, int windowId);
extern "C" void SetMenuLayoutWindowPalette_02080c68(void* menuLayout, int windowId, int palette);
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" void ResetKeyRepeat_0208203c(struct KeyRepeat_02081f20_2* keyRepeat);
extern "C" struct ItemData_0201099c_9* FindItemData_020dedd0(struct ItemTable_0201099c_10* itemTable, int itemId);
extern "C" void CloseMenuLayoutWindowsExcept_0207fdf0(struct MenuLayout_0207fdf0_2* menuLayout, int windowId);
extern "C" ARM int func_ov003_02175d78(char* arg0);

extern "C" void ShowShopMemberList_ov003_02177820(char* shop);
extern "C" void ShowShopSellFirstItems_ov003_02177938(void* shop);
extern "C" void func_ov003_021748c4(unsigned char* arg0);
extern "C" int IsShopConfirmPressed_ov003_021765b4(void* shop);
extern "C" int IsShopCancelPressed_ov003_021766e8(void* shop);
extern "C" int func_ov003_021764f4(unsigned char* arg0);
extern "C" void func_ov003_02176468(unsigned char* arg0);
extern "C" int func_ov003_02175df4(void* arg0);
extern "C" int func_ov003_02179da8(void* arg0, int arg1);
extern "C" void SetItemInfoPanelItem_ov023_021dcae0(struct ItemInfoPanel_ov003_02178910* panel, int itemId);

extern struct SoundEffectManager_02108760 gSoundEffectManager_02108760;

// USA: UpdateShopSellHeldItem_ov003_0217a764
extern "C" ARM void UpdateShopSellHeldItem_ov003_0217a764(unsigned char* shop) {
    void* gameState = GameState::GetInstance();
    GetParty_02010828((GameState*)gameState);
    struct MenuLayout_0207fdcc_2* menuLayout = *(struct MenuLayout_0207fdcc_2**)(shop + (0x89c - Enum_ov003_0217a764_0));
    int step = *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_0217a764_0));

    if (step == 0) {
        int ownerWindowId = 0x11;
        switch (*(int*)(shop + (0x1000 + 0x30 - Enum_ov003_0217a764_0))) {
        case 2: ownerWindowId = 0x12; break;
        case 3: ownerWindowId = 0x13; break;
        case 4: ownerWindowId = 0x14; break;
        }
        ShowShopMemberList_ov003_02177820((char*)shop);
        ShowShopSellFirstItems_ov003_02177938(shop);
        *(short*)((char*)menuLayout + Enum_ov003_0217a764_54) = *(short*)(shop + (0x1000 + 0x10 - Enum_ov003_0217a764_0));
        SetMenuLayoutWindowPalette_02080c68(menuLayout, ownerWindowId, 1);
        *(short*)(shop + (0xf00 + 0xfc - Enum_ov003_0217a764_0)) = *(short*)(shop + (0xf00 + 0xfe - Enum_ov003_0217a764_0));
        *(short*)(shop + (0xf00 + 0xfe - Enum_ov003_0217a764_0)) = 0x15;
        if (*(short*)(shop + (0x1000 + 0xe - Enum_ov003_0217a764_0)) < 0) {
            *(short*)(shop + (0x1000 + 0xe - Enum_ov003_0217a764_0)) = GetMenuLayoutWindowFirstSelectableTextId_02080468(menuLayout, *(short*)(shop + (0xf00 + 0xfe - Enum_ov003_0217a764_0)));
        }
        *(short*)((char*)menuLayout + Enum_ov003_0217a764_54) = *(short*)(shop + (0x1000 + 0xe - Enum_ov003_0217a764_0));
        ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2*)(shop + (0x88c - Enum_ov003_0217a764_0)));
        *(void**)(shop + (0xff8 - Enum_ov003_0217a764_0)) = 0;
        *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_0217a764_0)) = 1;
        func_ov003_0217a220(shop);
        func_ov003_021748c4(shop);
        return;
    }

    if (step == 1) {
        *(void**)(shop + (0xff8 - Enum_ov003_0217a764_0)) = shop + (0x1000 + 0xe - Enum_ov003_0217a764_0);
        func_ov003_0217a220(shop);
        SetItemInfoPanelItem_ov023_021dcae0((struct ItemInfoPanel_ov003_02178910*)(shop + 0x3c), *(short*)(shop + (0x1000 + 0x3a - Enum_ov003_0217a764_0)));
        if (IsShopConfirmPressed_ov003_021765b4(shop) != 0) {
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
            ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2*)(shop + (0x88c - Enum_ov003_0217a764_0)));
            *(void**)(shop + (0xff8 - Enum_ov003_0217a764_0)) = 0;
            void* item = (void*)FindItemData_020dedd0((struct ItemTable_0201099c_10*)(shop + (0x874 - Enum_ov003_0217a764_0)), *(short*)(shop + (0x1000 + 0x3a - Enum_ov003_0217a764_0)));
            *(void**)(shop + 8) = item;
            if (item == 0) return;
            int sellLimit = func_ov003_02179da8(item, 0);
            if (sellLimit == 2) {
                CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2*)menuLayout, 0);
                *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_0217a764_0)) = 0x1c;
                *(unsigned char*)(shop + (0x1000 + 0x3e - Enum_ov003_0217a764_0)) = 1;
                *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_0217a764_0)) = 0;
                *(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_0217a764_0)) |= 0x2000;
                return;
            }
            CloseMenuLayoutWindowsExcept_0207fdf0((struct MenuLayout_0207fdf0_2*)menuLayout, 0);
            int sellability = ((struct Struct_ov003_0217a764*)*(void**)(shop + 8))->sellability_9_4_;
            short messageId = -1;
            unsigned char nextStep = 0;
            switch (sellability) {
            case 0:
                *(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_0217a764_0)) |= 0x20;
                messageId = 0x12;
                break;
            case 1:
                messageId = 0xd;
                nextStep = 4;
                break;
            case 2:
                messageId = 0x11;
                nextStep = 2;
                break;
            }
            *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_0217a764_0)) = messageId;
            *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_0217a764_0)) = nextStep;
            *(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_0217a764_0)) |= 0x2000;
#if !defined(jpn)
            if (((struct Struct_ov003_0217a764*)*(void**)(shop + 8))->sellability_9_4_ == 0) {
                *(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_0217a764_0)) &= ~0x2000;
            }
#endif
            return;
        }
        if (IsShopCancelPressed_ov003_021766e8(shop) == 0) return;
        ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2*)(shop + (0x88c - Enum_ov003_0217a764_0)));
        *(void**)(shop + (0xff8 - Enum_ov003_0217a764_0)) = 0;
        *(unsigned char*)(shop + (0x1000 + 0x3e - Enum_ov003_0217a764_0)) = 4;
        *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_0217a764_0)) = 1;
        *(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_0217a764_0)) |= 0x2000;
        return;
    }

    if (step == 2) {
        func_ov003_02176468(shop);
        *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_0217a764_0)) = 3;
        return;
    }

    if (step == 3) {
        int choice = func_ov003_021764f4(shop);
        if (choice != -1) {
            if (choice != 1) return;
            *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_0217a764_0)) = 0x10;
            *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_0217a764_0)) = 4;
        } else {
            *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_0217a764_0)) = 0x30;
            *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_0217a764_0)) = 0;
            *(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_0217a764_0)) |= 0x20;
        }
        return;
    }

    if (step == 4) {
        func_ov003_02176468(shop);
        *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_0217a764_0)) = 5;
        return;
    }

    if (step == 5) {
        int choice = func_ov003_021764f4(shop);
        if (choice != -1) {
            if (choice != 1) return;
            func_ov003_02175d78((char*)shop);
            func_ov003_02175df4(shop);
            *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_0217a764_0)) = 0xe;
            *(unsigned char*)(shop + (0x1000 + 0x3e - Enum_ov003_0217a764_0)) = 4;
            *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_0217a764_0)) = 1;
            *(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_0217a764_0)) |= 0x20;
        } else {
            *(short*)(shop + (0x1000 + 0x36 - Enum_ov003_0217a764_0)) = 0x30;
            *(unsigned char*)(shop + (0x1000 + 0x3e - Enum_ov003_0217a764_0)) = 5;
            *(unsigned char*)(shop + (0x1000 + 0x3f - Enum_ov003_0217a764_0)) = 0;
            *(unsigned short*)(shop + (0x1000 + 0x46 - Enum_ov003_0217a764_0)) |= 0x20;
        }
        return;
    }
}
