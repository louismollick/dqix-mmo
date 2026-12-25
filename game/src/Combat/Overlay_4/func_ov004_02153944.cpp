#include <globaldefs.h>

extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" void* FindMenuObjectById_ov023_021f6880(void*, int);
extern "C" unsigned short func_ov023_021f6f10(void*);

// USA: FindMenuWindowById_ov004_02153944
extern "C" ARM void* FindMenuWindowById_ov004_02153944(void* menu, int id) {
    void* objectList = GetMenuObjectList_ov011_021849c8(menu);
    void* object = FindMenuObjectById_ov023_021f6880(objectList, id);
    if (!object) return NULL;
    int type = func_ov023_021f6f10(object);
    void* window;
    if (type != 6) window = NULL;
    else window = object;
    return window;
}
