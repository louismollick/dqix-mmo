#include <globaldefs.h>

extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" void* FindMenuObjectById_ov023_021f6880(void*, int);
#if defined(jpn)
#define func_ov024_021f6f10 func_ov023_021f6f10
extern "C" int func_ov023_021f6f10(void* arg0);
#else
extern "C" int func_ov024_021f6f10(void* arg0);
#endif
extern "C" int GetMenuObjectStringList_ov023_021fa598(void*);

// USA: FindMenuStringList_ov004_02157018
extern "C" ARM int FindMenuStringList_ov004_02157018(void* menu, int id) {
    void* object = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), id);
    if (!object) goto ret0;
    if (func_ov024_021f6f10(object) != 0x4) goto ret0;
    return GetMenuObjectStringList_ov023_021fa598(object);
ret0:
    return 0;
}
