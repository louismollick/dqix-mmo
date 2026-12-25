#include <globaldefs.h>

extern "C" int GetMenuGridCursorCell_ov023_021f6558(void*, int);
extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" void* FindMenuObjectById_ov023_021f6880(void*, int);

// USA: GetMenuGridCursorObject_ov023_021f6590
extern "C" ARM void* GetMenuGridCursorObject_ov023_021f6590(void* menu, int gridId) {
    int id = GetMenuGridCursorCell_ov023_021f6558(menu, gridId);
    void* objectList = GetMenuObjectList_ov011_021849c8(menu);
    return FindMenuObjectById_ov023_021f6880(objectList, id);
}
