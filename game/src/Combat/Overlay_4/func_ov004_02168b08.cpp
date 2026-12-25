#include <globaldefs.h>


extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" void* FindMenuObjectById_ov023_021f6880(void*, int);
extern "C" int func_ov023_021f6f10(void* arg0);
struct StringList_02072a68_2;
extern "C" void* GetMenuObjectStringList_ov023_021fa598(void*);

// USA: FindMenuStringList_ov004_02168b08
extern "C" ARM StringList_02072a68_2* FindMenuStringList_ov004_02168b08(void* menu, int id) {
    void* object = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(menu), id);
    if (!object) goto ret0;
    if (func_ov023_021f6f10(object) != 0x4) goto ret0;
    return (StringList_02072a68_2*)GetMenuObjectStringList_ov023_021fa598(object);
ret0:
    return 0;
}
