#include <globaldefs.h>

#if defined(jpn)
enum { Enum_0209d8a8_1816 = 0x508 };
#else
enum { Enum_0209d8a8_1816 = 0x718 };
#endif

#include "Memory/SafeAllocator.h"
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_ov017_021b8468 func_ov017_021b8978
#endif

extern "C" void* GetParty_02010828(GameState* gameState);
extern "C" void* GetQuestBattleScript_0209dccc();
extern "C" int GetScriptValueAsInt_ov017_021d60f4(void* value);
extern "C" void* func_ov017_021b8468(int arg0);
extern "C" void* GetBattleUI_ov000_02160f08(void* battleScene);
extern "C" void* InitItemTable_020de824(void* itemTable);
extern "C" void ResetItemContext_0207cbe8(char* itemContext);

struct ItemTable_0201099c_10;
extern "C" struct ItemData_0201099c_9* FindItemData_020dedd0(struct ItemTable_0201099c_10* itemTable, int itemId);

struct Struct_0207ccf0_4;
extern "C" int AddItemToImportantBag_0207d200(struct Struct_0207ccf0_4* itemContext, short itemId, int count);

struct Struct_0209d8a8 {
    char unknown_0_[0x2c];
    struct ItemTable_0201099c_10* pItemTable_2c_;
    void* unknown_30_;
    char unknown_34_[4];
};

struct Struct_0209d8a8_2 {
    char unknown_0_[0x90];
    int addedItemId_90_;
    int addedItemCount_94_;
};

// USA: RunAddItemScriptCommand_0209d8a8
extern "C" ARM int RunAddItemScriptCommand_0209d8a8(void* args) {
    Struct_0209d8a8 itemContext;
    int itemId;
    int count;
    GetParty_02010828(GameState::GetInstance());
    Struct_0209d8a8_2* script = (Struct_0209d8a8_2*)GetQuestBattleScript_0209dccc();
    if (script == NULL) {
        return 0;
    }
    itemId = GetScriptValueAsInt_ov017_021d60f4(args);
    count = GetScriptValueAsInt_ov017_021d60f4((char*)args + 8);
    void* gameResources = GetGameResources();
    int battleManager = *(int*)((char*)gameResources + 0x3000 + Enum_0209d8a8_1816);
    void* battleScene = func_ov017_021b8468(battleManager);
    if (battleScene == NULL) {
        return 1;
    }
    void* battleUI = GetBattleUI_ov000_02160f08(battleScene);
    if (battleUI == NULL) {
        return 1;
    }
    struct ItemTable_0201099c_10* itemTable = (struct ItemTable_0201099c_10*)((char*)battleUI + 0xd0);
    ((SafeAllocator*)&itemContext)->ResetAllocatorPointer();
    InitItemTable_020de824(itemContext.unknown_0_ + 0x14);
    ResetItemContext_0207cbe8(itemContext.unknown_0_);
    if (FindItemData_020dedd0(itemTable, (short)itemId) != NULL) {
        itemContext.pItemTable_2c_ = itemTable;
        AddItemToImportantBag_0207d200((struct Struct_0207ccf0_4*)&itemContext, itemId, (char)count);
    }
    script->addedItemId_90_ = itemId;
    script->addedItemCount_94_ = count;
    return 1;
}
