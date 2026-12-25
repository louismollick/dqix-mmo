#define R(j,u) (u)
#include <globaldefs.h>

extern "C" void* GetMenuObjectList_ov011_021849c8(void* menu);
extern "C" void* FindMenuObjectById_ov023_021f6880(void* objectList, int id);
extern "C" int func_ov023_021f6f10(void* arg0);
extern "C" int GetMenuGridCursorIndex_ov023_021f9bc8(char* grid);
extern "C" int func_ov004_02167a0c(void* arg0, int arg1);
extern "C" int func_ov004_02167a6c(void* arg0, void* arg1);
extern "C" void QueueMenuScriptEntry_ov011_021848a0(void* menu, int entryId);

extern char data_ov004_0216fff8;
extern char data_ov004_0216fffa;

// USA: func_ov004_02168400
#pragma opt_common_subs off
extern "C" ARM int func_ov004_02168400(void* arg0) {
    void* var0 = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(arg0), 0xe);
    if (!var0) {
        return 0;
    }
    if (func_ov023_021f6f10(var0) != 7) {
        return 0;
    }
    int var1 = GetMenuGridCursorIndex_ov023_021f9bc8((char*)var0);
    if (var1 >= 0 && var1 < 6) {
        func_ov004_02167a0c(arg0, *(short*)(&data_ov004_0216fff8 + var1 * 4));
        func_ov004_02167a6c(arg0, (void*)(int)*(short*)(&data_ov004_0216fffa + var1 * 4));
    }
    QueueMenuScriptEntry_ov011_021848a0(arg0, 0x8c);
    return 0;
}
