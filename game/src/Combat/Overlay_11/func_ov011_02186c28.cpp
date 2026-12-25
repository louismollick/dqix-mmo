#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

struct ScriptValue_ov011_02184c30;
extern "C" int func_ov011_02184c30(struct ScriptValue_ov011_02184c30* arg0);

extern "C" void* GetCurrentMenu_ov017_021b2164(void);
extern "C" void* func_ov011_021845f8(void* arg0, int arg1);
extern "C" void* GetMenuObjectList_ov011_021849c8(void* menu);
extern "C" void RemoveMenuObjectsInHeap_ov023_021f6844(void* objectList, int heapId);

// USA: func_ov011_02186c28
extern "C" ARM int func_ov011_02186c28(struct ScriptValue_ov011_02184c30* arg0) {
    int var0 = func_ov011_02184c30(arg0);
    void* var1 = GetCurrentMenu_ov017_021b2164();
    void* var2 = func_ov011_021845f8(var1, var0);
    if (var2 == 0) return 0;
    RemoveMenuObjectsInHeap_ov023_021f6844(GetMenuObjectList_ov011_021849c8(var1), var0);
    ((SafeAllocator*)((char*)var2 + 4))->Reset();
    return 1;
}
