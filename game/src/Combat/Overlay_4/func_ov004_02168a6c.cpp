#include <globaldefs.h>

extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" void* FindMenuObjectById_ov023_021f6880(void*, int);
extern "C" unsigned int func_ov023_021f6f10(void* arg0);

// USA: FindMenuTextLabel_ov004_02168a6c
extern "C" ARM void* FindMenuTextLabel_ov004_02168a6c(void* menu, int id) {
    void* object = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), id);
    if (object) {
        if (func_ov023_021f6f10(object) == 8) return object;
    }
    return NULL;
}
