#include <globaldefs.h>

struct ScriptValue_ov011_02184c30;
extern "C" int func_ov011_02184c30(ScriptValue_ov011_02184c30*);

extern "C" int GetCurrentMenu_ov017_021b2164(void);
extern "C" void* GetMenuObjectList_ov011_021849c8(void*);

struct Struct_ov011_02188284 {
    char unknown_0_[0xa4];
    void (*callbackIndexSetter_a4_)(void*, int);
};
struct Struct_ov011_02188284_2 {
    struct Struct_ov011_02188284* pVtable_0_;
};
extern "C" struct Struct_ov011_02188284_2* FindMenuObjectById_ov023_021f6880(void*, int);

// USA: SetCurrentMenuObjectCallback_ov011_02188284
extern "C" ARM int SetCurrentMenuObjectCallback_ov011_02188284(ScriptValue_ov011_02184c30* params) {
    int id = func_ov011_02184c30(params);
    int callbackIndex = func_ov011_02184c30((ScriptValue_ov011_02184c30*)((char*)params + 8));
    struct Struct_ov011_02188284_2* object = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8((void*)GetCurrentMenu_ov017_021b2164()), id);
    if (!object) return 0;
    object->pVtable_0_->callbackIndexSetter_a4_(object, callbackIndex);
    return 1;
}
