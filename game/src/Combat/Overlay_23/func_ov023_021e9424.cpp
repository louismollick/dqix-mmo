#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" GameObject* GetScriptPartyMember_ov023_021e8f28(int memberRef);
extern "C" int GetScriptValueAsInt_ov017_021d60f4(void* value);
extern "C" void SetScriptRefInt_ov017_021d6134(void* value, int number);

// USA: SetScriptRefToMemberEquipped_ov023_021e9424
extern "C" ARM int SetScriptRefToMemberEquipped_ov023_021e9424(char* arg0, int paramCount) {
#if defined(jpn)
 enum {Enum_ov023_021e9424_336=0x144};
#else
 enum {Enum_ov023_021e9424_336=0x150};
#endif
    GameState::GetInstance();
    int memberRef = GetScriptValueAsInt_ov017_021d60f4(arg0);
    arg0 += 8;
    GameObject* member = GetScriptPartyMember_ov023_021e8f28(memberRef);
    if (!member) return 0;

    int isAllEquipped = 1;
    int i;
    for (i = 0; i < paramCount - 2; i += 2) {
        int var4 = GetScriptValueAsInt_ov017_021d60f4(arg0);
        char* itemIdParam = arg0 + 8;
        arg0 += 0x10;
        int itemId = GetScriptValueAsInt_ov017_021d60f4(itemIdParam);
        int equipment = *(int*)((char*)member + Enum_ov023_021e9424_336) + 0x194;
        unsigned char var8 = (unsigned char)var4;
        int equippedItem = equipment + (var8 << 5);
        short equippedItemId = *(short*)(equippedItem + 0x18);
        if (equippedItemId != itemId) isAllEquipped = 0;
    }

    if (isAllEquipped != 0) {
        SetScriptRefInt_ov017_021d6134(arg0, 1);
    } else {
        SetScriptRefInt_ov017_021d6134(arg0, 0);
    }
    return 1;
}
