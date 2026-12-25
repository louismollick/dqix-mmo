#include <globaldefs.h>
#if defined(jpn)
enum { Enum_ov003_02179cfc_2164 = 0x7f0 };
enum { Enum_ov003_02179cfc_4168 = 0xfc4 };
#else
enum { Enum_ov003_02179cfc_2164 = 0x874 };
enum { Enum_ov003_02179cfc_4168 = 0x1048 };
#endif

#include "GameState/GameState.h"

struct Struct_02052df8;
struct ItemTable_0201099c_10;
struct ItemData_0201099c_9;

extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState* gameState, int index);
extern "C" int GetEquippedItem_02052df8(struct Struct_02052df8* gameObject, int slot);
extern "C" struct ItemData_0201099c_9* FindItemData_020dedd0(struct ItemTable_0201099c_10* itemTable, int itemId);

struct Struct_ov003_0217fb68 { unsigned int unknown_0_[9]; };
extern struct Struct_ov003_0217fb68 gItemCategoryEquipmentSlots_ov003_0217fb68;

struct Struct_ov003_02179cfc {
    char unknown_0_[8];
    unsigned int unknown_8_0_ : 4;
    unsigned int unknown_8_4_ : 28;
};

// USA: func_ov003_02179cfc
extern "C" ARM void* func_ov003_02179cfc(char* arg0, int arg1, struct Struct_ov003_02179cfc* arg2) {
    GameObject* var0 = GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), arg1);
    if (var0 == NULL) return arg2;

    struct Struct_ov003_0217fb68 var1 = gItemCategoryEquipmentSlots_ov003_0217fb68;

    int var2 = GetEquippedItem_02052df8((struct Struct_02052df8*)var0, var1.unknown_0_[arg2->unknown_8_0_]);
    if (var2 == -1) return arg2;

    struct ItemData_0201099c_9* var3 = FindItemData_020dedd0((struct ItemTable_0201099c_10*)(arg0 + Enum_ov003_02179cfc_2164), var2);
    if (var3 == NULL) return arg2;

    *(unsigned short*)(arg0 + Enum_ov003_02179cfc_4168) = var2;
    return var3;
}
