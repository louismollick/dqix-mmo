#include <globaldefs.h>

struct ScriptValue_ov011_02184c30;
extern "C" int func_ov011_02184c30(struct ScriptValue_ov011_02184c30* arg0);
struct Struct_ov011_02184c4c;
extern "C" float GetScriptValueAsFloat_ov011_02184c4c(struct Struct_ov011_02184c4c* value);

extern "C" void* GetCurrentMenu_ov017_021b2164(void);
extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" void* FindMenuObjectById_ov023_021f6880(void*, int);
extern "C" void StartMenuObjectMove_ov023_021fa078(void* objectMover, void* menu, unsigned short objectId, int* targetPosition, int maxSpeed, int acceleration);

// USA: func_ov011_02186018
extern "C" ARM int func_ov011_02186018(struct ScriptValue_ov011_02184c30* arg0) {
    int var0 = func_ov011_02184c30(arg0);
    int var1[3];
    var1[0] = (int)(4096.0f * GetScriptValueAsFloat_ov011_02184c4c((struct Struct_ov011_02184c4c*)((char*)arg0 + 8)));
    var1[1] = (int)(4096.0f * GetScriptValueAsFloat_ov011_02184c4c((struct Struct_ov011_02184c4c*)((char*)arg0 + 0x10)));
    var1[2] = (int)(4096.0f * GetScriptValueAsFloat_ov011_02184c4c((struct Struct_ov011_02184c4c*)((char*)arg0 + 0x18)));
    int var2 = (int)(4096.0f * GetScriptValueAsFloat_ov011_02184c4c((struct Struct_ov011_02184c4c*)((char*)arg0 + 0x20)));
    int var3 = (int)(4096.0f * GetScriptValueAsFloat_ov011_02184c4c((struct Struct_ov011_02184c4c*)((char*)arg0 + 0x28)));
    void* var4 = GetCurrentMenu_ov017_021b2164();
    void* var5 = GetMenuObjectList_ov011_021849c8(var4);
    if (!FindMenuObjectById_ov023_021f6880(var5, var0)) return 0;
    void* var6 = FindMenuObjectById_ov023_021f6880(var5, 0xffff);
    if (!var6) return 0;
    StartMenuObjectMove_ov023_021fa078(var6, var4, var0, var1, var2, var3);
    return 1;
}
