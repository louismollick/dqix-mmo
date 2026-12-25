#define R(j,u) (u)
#include <globaldefs.h>

extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" void* FindMenuObjectById_ov023_021f6880(void*, int);
extern "C" int func_ov023_021f6f10(void* arg0);
extern "C" void SetMenuGridCursorRow_ov023_021f9ba8(void*, int);
extern "C" void MoveMenuCursorToSelection_ov023_021f98e0(void*, void*);

// USA: func_ov004_0216b338
extern "C" ARM void func_ov004_0216b338(void* arg0, int arg1, int arg2) {
    void* var0 = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(arg0), arg1);
    if (!var0) return;
    int var1 = func_ov023_021f6f10(var0);
    if (var1 != 7) return;
    if (!var0) return;
    SetMenuGridCursorRow_ov023_021f9ba8(var0, (unsigned short)arg2);
    MoveMenuCursorToSelection_ov023_021f98e0(var0, arg0);
}
