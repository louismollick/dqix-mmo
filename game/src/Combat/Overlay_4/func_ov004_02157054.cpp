#define R(j,u) (u)
#include <globaldefs.h>

extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" void* FindMenuObjectById_ov023_021f6880(void*, int);
extern "C" int func_ov023_021f6f10(void* arg0);

// USA: func_ov004_02157054
extern "C" ARM void* func_ov004_02157054(void* arg0, int arg1) {
    void* var0 = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(arg0), arg1);
    if (!var0) goto ret0;
    if (func_ov023_021f6f10(var0) == 0x10) return var0;
ret0:
    return 0;
}
