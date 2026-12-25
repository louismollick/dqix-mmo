#include <globaldefs.h>
#if defined(jpn)
enum { Enum_ov003_02177820_4144 = 0xfac };
enum { Enum_ov003_02177820_4124 = 0xf98 };
enum { Enum_ov003_02177820_2204 = 0x818 };
#else
enum { Enum_ov003_02177820_4144 = 0x1030 };
enum { Enum_ov003_02177820_4124 = 0x101c };
enum { Enum_ov003_02177820_2204 = 0x89c };
#endif

#include "GameState/GameState.h"

struct MenuLayout_0207fdcc_2;
extern "C" void ShowMenuLayoutWindow_02080c20(struct MenuLayout_0207fdcc_2* menuLayout, int windowId);
extern "C" void SetMenuLayoutWindowPalette_02080c68(void* menuLayout, int windowId, int palette);
extern "C" void ShowMenuLayoutWindowTexts_02080bac(void* menuLayout, int windowId);
struct MenuLayout_02080f8c;
extern "C" void SetMenuLayoutTextString_02080f8c(struct MenuLayout_02080f8c* menuLayout, int textId, int text);
struct MenuLayout_02080cc0;
extern "C" void SetMenuLayoutTextColor_02080cc0(struct MenuLayout_02080cc0* menuLayout, int textId, int color);
extern "C" int GetPartyMemberHPColor_020dcc98(int partyMemberIndex);
extern "C" void OpenMenuLayoutWindow_020813ec(void* menuLayout, int windowId);
extern "C" void* GetParty_02010828(GameState* gameState);

// USA: ShowShopMemberList_ov003_02177820
#pragma opt_common_subs off
extern "C" ARM void ShowShopMemberList_ov003_02177820(char* shop) {
    struct MenuLayout_0207fdcc_2* menuLayout = *(struct MenuLayout_0207fdcc_2**)(shop + Enum_ov003_02177820_2204);
    GameState* gameState = GameState::GetInstance();
    GetParty_02010828(gameState);

    int memberCount = *(int*)(shop + Enum_ov003_02177820_4144);
    int windowId = 0x11, nameTextId = 0x79;
    switch (memberCount) {
    case 2: windowId = 0x12; nameTextId = 0x7c; break;
    case 3: windowId = 0x13; nameTextId = 0x80; break;
    case 4: windowId = 0x14; nameTextId = 0x85; break;
    }

    ShowMenuLayoutWindow_02080c20(menuLayout, windowId);
    SetMenuLayoutWindowPalette_02080c68(menuLayout, windowId, 0);
    ShowMenuLayoutWindowTexts_02080bac(menuLayout, windowId);

    int name;
    unsigned char i;
    for (i = 0; i < *(int*)(shop + Enum_ov003_02177820_4144); i++) {
        name = 0;
        GameObject* partyMember = gameState->GetPartyMemberByIndex(*(int*)(shop + Enum_ov003_02177820_4124 + i * 4));
        if (partyMember != 0) {
            name = *(int*)((char*)partyMember + 0x134);
        }
        SetMenuLayoutTextString_02080f8c((struct MenuLayout_02080f8c*)menuLayout, nameTextId, name);

        int color = GetPartyMemberHPColor_020dcc98((signed char)*(int*)(shop + Enum_ov003_02177820_4124 + i * 4));
        SetMenuLayoutTextColor_02080cc0((struct MenuLayout_02080cc0*)menuLayout, nameTextId, color);

        nameTextId = (short)(nameTextId + 1);
    }

    OpenMenuLayoutWindow_020813ec(menuLayout, windowId);
}
