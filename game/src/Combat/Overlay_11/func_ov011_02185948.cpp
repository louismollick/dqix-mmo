#include <globaldefs.h>

struct ScriptValue_ov011_02184c30;
extern "C" int func_ov011_02184c30(struct ScriptValue_ov011_02184c30* arg0);

extern "C" void* GetCurrentMenu_ov017_021b2164(void);
extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" void* FindMenuObjectById_ov023_021f6880(void*, int);
extern "C" void SetMenuCursorObjectId_ov011_02184a0c(void*, unsigned short);

// USA: SetCurrentMenuCursorObject_ov011_02185948
extern "C" ARM int SetCurrentMenuCursorObject_ov011_02185948(struct ScriptValue_ov011_02184c30* params) {
    int objectId = func_ov011_02184c30(params);
    void* menu = GetCurrentMenu_ov017_021b2164();
    void* objectList = GetMenuObjectList_ov011_021849c8(menu);
    void* object = FindMenuObjectById_ov023_021f6880(objectList, objectId);
    if (!object) return 0;
    SetMenuCursorObjectId_ov011_02184a0c(menu, (unsigned short)objectId);
    return 1;
}
