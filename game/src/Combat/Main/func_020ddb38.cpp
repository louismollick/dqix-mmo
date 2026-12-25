#include <globaldefs.h>

#if defined(jpn)
enum { Enum_020ddb38_336 = 0x144 };
#else
enum { Enum_020ddb38_336 = 0x150 };
#endif
#include "GameState/GameState.h"
#include "Util/Random.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct Struct_020ddb38 { unsigned int unknown_0_[8]; };
struct Struct_020ddb38_2 {
    unsigned int category_0_0_ : 4;
    unsigned int : 27;
    unsigned int isUseCounted_3_7_ : 1;
};
struct Struct_020ddb38_3 {
    char unknown_0_[0x2c];
    short itemId_2c_;
};
struct PartyMemberData_02061c04_22 { unsigned char unknown_0_[0x454]; short heldItems_454_[8]; };
struct Struct_020a0504;

extern "C" int IsConsumableItem_020ddb20(unsigned int* item);
extern "C" void RemoveHeldItemByIndex_0208386c(struct PartyMemberData_02061c04_22* memberData, int index);
extern "C" void* GetPanelItem_ov000_02171b9c(void* panel, int itemIndex);
extern "C" int func_02053c6c(unsigned char* arg0);
extern "C" int GetBattleRecords_020ac4c0(void* records);
extern "C" void AddItemUseCount_020a0504(struct Struct_020a0504* records, unsigned int count);
extern "C" int SetBattleRecords_020ac494(void* records);
extern "C" void UnequipCategory_02083738(void* memberData, int category);

// USA: ConsumeBattleItem_020ddb38
extern "C" ARM int ConsumeBattleItem_020ddb38(int memberIndex, int itemIndex, struct Struct_020ddb38_3* panel, struct Random* random) {
    int isPartyMemberIndex;
    GameObject* partyMember;
    struct Struct_020ddb38* item;
    char records[0xb0];

    partyMember = GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), memberIndex);
    isPartyMemberIndex = (memberIndex >= 0 && memberIndex <= 3);
    if (!isPartyMemberIndex) return 0;
    if (partyMember == 0) return 0;
    if (panel == 0) return 0;
    if (panel->itemId_2c_ != 0x4667) {
        if (itemIndex < 0) goto fail;
        if (itemIndex < 0x10) goto ok;
    fail:
        return 0;
    ok:
        item = (struct Struct_020ddb38*)GetPanelItem_ov000_02171b9c(panel, itemIndex);
    } else {
        item = (struct Struct_020ddb38*)((char*)(*(struct PartyMemberData_02061c04_22**)((char*)partyMember + Enum_020ddb38_336)) + 0x2d4);
    }
    if (item == 0) return 0;
    if (!IsConsumableItem_020ddb20(item->unknown_0_)) return 0;
    switch (((struct Struct_020ddb38_2*)&item->unknown_0_[2])->category_0_0_) {
    case 8:
    case 9:
    case 0xa:
        RemoveHeldItemByIndex_0208386c(*(struct PartyMemberData_02061c04_22**)((char*)partyMember + Enum_020ddb38_336), (signed char)itemIndex);
        break;
    default:
        if (*(short*)((char*)item + 0x18) == 0x4667) {
            if (random == 0) random = GetBTRandom();
            if (NextRandomMax(random, 100) < 0x19) {
                UnequipCategory_02083738((void*)(int)func_02053c6c((unsigned char*)partyMember), 7);
                return 2;
            }
        }
        return 0;
    }
    if (((struct Struct_020ddb38_2*)&item->unknown_0_[2])->isUseCounted_3_7_) {
        GetBattleRecords_020ac4c0(records);
        AddItemUseCount_020a0504((struct Struct_020a0504*)records, 1);
        SetBattleRecords_020ac494(records);
    }
    return 1;
}
