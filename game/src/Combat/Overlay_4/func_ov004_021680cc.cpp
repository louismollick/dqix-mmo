#include <globaldefs.h>
#include "GameState/GameState.h"

struct Party_02053f7c;
extern "C" short CountOwnedItem_02086aec(struct Party_02053f7c* party, int itemId);
extern "C" void SetMenuNumberLabelValue_ov023_021f64a8(void* menu, int id, int value, int colorIndex);
extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" void* FindMenuObjectById_ov023_021f6880(void*, int);
extern "C" int func_ov023_021f6f10(void* arg0);
extern "C" int FindMenuItemTable_ov004_02167908(void* menu, int id);
struct ItemTable_0201099c_10;
struct ItemData_0201099c_9 { char unknown_0_[4]; int pName_4_; };
extern "C" struct ItemData_0201099c_9* FindItemData_020dedd0(struct ItemTable_0201099c_10* itemTable, int itemId);
extern "C" void RedrawMenuWindow_ov023_021f809c(void* window, void* menu);

extern short data_ov004_0216fffa;
extern short data_ov004_0216fff8;

// USA: func_ov004_021680cc
extern "C" ARM int func_ov004_021680cc(void* arg0) {
    short var0 = CountOwnedItem_02086aec((struct Party_02053f7c*)GetParty_02010828(GameState::GetInstance()), 0x5617);
    SetMenuNumberLabelValue_ov023_021f64a8(arg0, 0x2b, var0, 0xf);

    unsigned char* var2;
    void* var3;
    unsigned char* var4;
    var3 = GetMenuObjectList_ov011_021849c8(arg0);
    var2 = (unsigned char*)FindMenuObjectById_ov023_021f6880(var3, 0xc);
    if (!var2) return 0;
    if (func_ov023_021f6f10(var2) != 6) return 0;

    var4 = (unsigned char*)FindMenuObjectById_ov023_021f6880(var3, 0xd);
    if (!var4) return 0;
    if (func_ov023_021f6f10(var4) != 6) return 0;

    for (int var5 = 0; var5 < 6; var5++) {
        unsigned char* var6 = (unsigned char*)FindMenuObjectById_ov023_021f6880(var3, var5 + 0x15);
        if (!var6) continue;
        if (func_ov023_021f6f10(var6) != 8) continue;

        short var7 = *(short*)((char*)&data_ov004_0216fffa + var5 * 4);
        short var8 = *(short*)((char*)&data_ov004_0216fff8 + var5 * 4);

        void* var9 = (void*)FindMenuItemTable_ov004_02167908(arg0, 5);
        if (!var9) continue;

        *(int*)(var6 + 0x20) = 0;
        var6[0xc] |= 8;

        struct ItemData_0201099c_9* var10 = FindItemData_020dedd0((struct ItemTable_0201099c_10*)var9, var7);
        if (!var10) continue;

        *(int*)(var6 + 0x20) = var10->pName_4_;
        var6[0xc] &= ~8;
        SetMenuNumberLabelValue_ov023_021f64a8(arg0, var5 + 0x21, var8, 0xf);
    }

    *(short*)(var2 + 0x104) = 0;
    *(short*)(var2 + 0x106) = 0;
    RedrawMenuWindow_ov023_021f809c(var2, arg0);

    *(short*)(var4 + 0x104) = 0;
    *(short*)(var4 + 0x106) = 0;
    RedrawMenuWindow_ov023_021f809c(var4, arg0);

    return 0;
}
