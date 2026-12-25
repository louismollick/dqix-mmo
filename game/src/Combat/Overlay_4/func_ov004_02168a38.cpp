#include <globaldefs.h>

extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" void* FindMenuObjectById_ov023_021f6880(void*, int);
extern "C" unsigned int func_ov023_021f6f10(void* arg0);

// USA: FindMenuNumber_ov004_02168a38
extern "C" ARM void* FindMenuNumber_ov004_02168a38(void* menu, int id) {
    void* object = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), id);
    if (object) {
        if (func_ov023_021f6f10(object) == 15) return object;
    }
    return NULL;
}
