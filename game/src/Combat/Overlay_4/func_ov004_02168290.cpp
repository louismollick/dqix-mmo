#define R(j,u) (u)
#include <globaldefs.h>

extern "C" void* GetMenuObjectList_ov011_021849c8(void* menu);
extern "C" void* FindMenuObjectById_ov023_021f6880(void* objectList, int id);
extern "C" int func_ov023_021f6f10(void* arg0);
extern "C" int GetMenuGridCursorIndex_ov023_021f9bc8(char* grid);
extern "C" void func_ov023_021fbdcc(void*, int);
extern "C" void QueueMenuScriptEntry_ov011_021848a0(void* menu, int entryId);

extern char data_ov004_0216fffa;

// USA: func_ov004_02168290
extern "C" ARM int func_ov004_02168290(void* arg0) {
    void* var0 = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(arg0), 7);
    if (var0 && func_ov023_021f6f10(var0) == 0x10) {
        void* var1 = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(arg0), 0xe);
        if (!var1) {
            return 0;
        }
        if (func_ov023_021f6f10(var1) != 7) {
            return 0;
        }
        int var2 = GetMenuGridCursorIndex_ov023_021f9bc8((char*)var1);
        short var3 = *(short*)(&data_ov004_0216fffa + var2 * 4);
        func_ov023_021fbdcc(var0, var3);
    }
    QueueMenuScriptEntry_ov011_021848a0(arg0, 0x68);
    return 0;
}
