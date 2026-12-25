#define R(j,u) (u)
#include <globaldefs.h>

extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" void* FindMenuObjectById_ov023_021f6880(void*, int);
extern "C" int func_ov023_021f6f10(void* arg0);

// USA: FindMenuQuestDisplay_ov004_02165e70
extern "C" ARM void* FindMenuQuestDisplay_ov004_02165e70(void* menu, int id) {
    void* object = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), id);
    if (!object) return NULL;
    if (func_ov023_021f6f10(object) != 0x15) return NULL;
    return object;
}
