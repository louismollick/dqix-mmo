#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" int IsConsumableItem_020ddb20(unsigned int* item);
extern "C" void* GetParty_02010828(GameState* gameState);

struct ItemBag_02061c04_23;
extern "C" int RemoveItemFromBag_020a0a08(struct ItemBag_02061c04_23* bag, int itemId, int count);

extern "C" int GetBattleRecords_020ac4c0(void* records);

struct Struct_020a0504;
extern "C" void AddItemUseCount_020a0504(struct Struct_020a0504* records, unsigned int count);

extern "C" int SetBattleRecords_020ac494(void* records);

// USA: func_020dddcc
extern "C" ARM int func_020dddcc(void* arg0) {
    char var0[0xb0];
    if (!IsConsumableItem_020ddb20((unsigned int*)arg0)) {
        return 0;
    }
    GameState* var1 = GameState::GetInstance();
    void* var2 = GetParty_02010828(var1);
    short var3 = *(short*)((char*)arg0 + 0x18);
    if (!RemoveItemFromBag_020a0a08((struct ItemBag_02061c04_23*)var2, var3, 1)) {
        return 0;
    }
    int var4 = *(int*)((char*)arg0 + 0x8);
    if ((unsigned int)var4 >> 31) {
        GetBattleRecords_020ac4c0(var0);
        AddItemUseCount_020a0504((struct Struct_020a0504*)var0, 1);
        SetBattleRecords_020ac494(var0);
    }
    return 1;
}
