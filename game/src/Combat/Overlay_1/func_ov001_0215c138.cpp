#include <globaldefs.h>
#include "Combat/Overlay_1/EventArgs.h"

extern "C" float GetScriptValueAsFloat_ov017_021d6110(void*);
extern "C" void* GetScriptValueAsInt_ov017_021d60f4(void*);
extern "C" void* GetEventActorState_ov001_0215ab20(void*);
extern "C" void* func_ov001_0215a44c(void* arg0, Struct_ov001_02158efc arg1);

// USA: func_ov001_0215c138
extern "C" ARM int func_ov001_0215c138(void* arg0) {
    void* var0 = GetScriptValueAsInt_ov017_021d60f4(arg0);
    Struct_ov001_02158efc var1;
    var1.x_0_ = (int)(4096.0f * GetScriptValueAsFloat_ov017_021d6110((char*)arg0 + 0x8));
    var1.y_4_ = (int)(4096.0f * GetScriptValueAsFloat_ov017_021d6110((char*)arg0 + 0x10));
    var1.z_8_ = (int)(4096.0f * GetScriptValueAsFloat_ov017_021d6110((char*)arg0 + 0x18));
    void* var2 = GetEventActorState_ov001_0215ab20(var0);
    if (var2 != NULL) {
        func_ov001_0215a44c(var2, var1);
        return 1;
    }
    return 0;
}
