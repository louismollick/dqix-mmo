#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

extern "C" void* GetMenuObjectList_ov011_021849c8(void* menu);
extern "C" void* FindMenuObjectById_ov023_021f6880(void* objectList, int id);
extern "C" int func_ov023_021f6f10(void* arg0);
struct MenuGrid_ov004_021549e4_2;
extern "C" unsigned int GetMenuGridCursorRow_ov023_021f9bb0(struct MenuGrid_ov004_021549e4_2* grid);
extern "C" int GetSelectedTreasureMapIndex_ov004_021634dc(void* menu);
extern "C" void func_02011a24(char* arg0, void* arg1);
extern "C" void QueueMenuScriptEntry_ov011_021848a0(void* menu, int entryId);
extern "C" void QueueInnReceptionTask_ov017_0218d77c(GameResources* gameResources, int entryMode);

extern char* gTreasureMapScreen_ov004_02171010;

// USA: func_ov004_02165a1c
extern "C" ARM int func_ov004_02165a1c(void* arg0) {
#if defined(jpn)
    enum { Enum_ov004_02165a1c_452 = 0x1e4 };
#else
    enum { Enum_ov004_02165a1c_452 = 0x1c4 };
#endif
    void* var0 = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(arg0), 0xa);
    if (var0 == NULL) return 0;
    if (func_ov023_021f6f10(var0) != 7) return 0;

    unsigned int var1 = GetMenuGridCursorRow_ov023_021f9bb0((struct MenuGrid_ov004_021549e4_2*)var0);
    int var2 = GetSelectedTreasureMapIndex_ov004_021634dc(arg0);
    GameState* var3 = GameState::GetInstance();
    char* var4 = gTreasureMapScreen_ov004_02171010;
    unsigned char var5 = *(unsigned char*)((int)(var4 + 0xad5) + var1 * Enum_ov004_02165a1c_452);
    if (var5 == 1) {
        func_02011a24((char*)var3, var4 + var2 * 0x1c);
    } else if (var5 == 2) {
        func_02011a24((char*)var3, var4 + var2 * 0x1c);
    }
    QueueMenuScriptEntry_ov011_021848a0(arg0, 0x73);
    QueueInnReceptionTask_ov017_0218d77c(GetGameResources(), 2);
    return 0;
}
