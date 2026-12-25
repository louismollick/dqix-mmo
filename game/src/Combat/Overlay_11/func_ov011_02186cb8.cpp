#include <globaldefs.h>

struct ScriptValue_ov011_02184c30 {
    int type_0_;
    union { int unknown_0_; float unknown1_0_; } value_4_;
};
extern "C" int func_ov011_02184c30(struct ScriptValue_ov011_02184c30* arg0);

extern "C" void* GetCurrentMenu_ov017_021b2164(void);
extern "C" void* GetMenuObjectList_ov011_021849c8(void* menu);
extern "C" void* FindMenuObjectById_ov023_021f6880(void* objectList, int id);
#if defined(jpn)
#define func_ov024_021f6f10 func_ov023_021f6f10
extern "C" int func_ov023_021f6f10(void* arg0);
#else
extern "C" int func_ov024_021f6f10(void* arg0);
#endif
struct MenuGrid_ov011_02186cb8;
extern "C" void SetMenuGridCancelScriptEntry_ov023_021f9c58(MenuGrid_ov011_02186cb8*, unsigned short);

// USA: SetCurrentMenuGridCancelScriptEntry_ov011_02186cb8
extern "C" ARM int SetCurrentMenuGridCancelScriptEntry_ov011_02186cb8(struct ScriptValue_ov011_02184c30* params) {
    int gridId = func_ov011_02184c30(params);
    int entryId = func_ov011_02184c30((struct ScriptValue_ov011_02184c30*)((char*)params + 8));
    void* grid = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(GetCurrentMenu_ov017_021b2164()), gridId);
    if (!grid) return 0;
    if (func_ov024_021f6f10(grid) != 7) return 0;
    SetMenuGridCancelScriptEntry_ov023_021f9c58((MenuGrid_ov011_02186cb8*)grid, entryId);
    return 1;
}
