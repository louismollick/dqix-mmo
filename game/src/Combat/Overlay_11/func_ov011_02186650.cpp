#include <globaldefs.h>

struct ScriptValue_ov011_02184c30;
extern "C" int func_ov011_02184c30(ScriptValue_ov011_02184c30*);
struct Struct_ov011_02184c4c;
extern "C" float GetScriptValueAsFloat_ov011_02184c4c(Struct_ov011_02184c4c*);

extern "C" void* GetCurrentMenu_ov017_021b2164(void);
extern "C" void* GetMenuObjectList_ov011_021849c8(void*);

struct Struct_ov011_02186650 { char unknown_0_[0xc8]; void (*unknown_c8_)(void*, int*); };
struct Struct_ov011_02186650_2 { struct Struct_ov011_02186650* unknown_0_; };
extern "C" struct Struct_ov011_02186650_2* FindMenuObjectById_ov023_021f6880(void*, int);

// USA: func_ov011_02186650
extern "C" ARM int func_ov011_02186650(ScriptValue_ov011_02184c30* arg0) {
    int var0 = func_ov011_02184c30(arg0);
    int var1[3];
    var1[0] = (int)(4096.0f * GetScriptValueAsFloat_ov011_02184c4c((Struct_ov011_02184c4c*)((char*)arg0 + 8)));
    var1[1] = (int)(4096.0f * GetScriptValueAsFloat_ov011_02184c4c((Struct_ov011_02184c4c*)((char*)arg0 + 0x10)));
    var1[2] = 0;
    struct Struct_ov011_02186650_2* var2 = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8((void*)GetCurrentMenu_ov017_021b2164()), var0);
    if (!var2) return 0;
    var2->unknown_0_->unknown_c8_(var2, var1);
    return 1;
}
