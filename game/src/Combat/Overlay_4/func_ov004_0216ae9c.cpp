#include <globaldefs.h>

extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" void* FindMenuObjectById_ov023_021f6880(void*, int);
extern "C" unsigned int func_ov023_021f6f10(void* arg0);

// USA: FindMenuWindowById_ov004_0216ae9c
extern "C" ARM void* FindMenuWindowById_ov004_0216ae9c(void* menu, int id) {
    void* window = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), id);
    if (!window) return NULL;
    if (func_ov023_021f6f10(window) != 6) return NULL;
    return window;
}
