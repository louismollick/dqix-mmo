#include <globaldefs.h>
#include "Combat/Overlay_1/EventArgs.h"

extern "C" float GetScriptValueAsFloat_ov017_021d6110(void*);
extern "C" void* GetScriptValueAsInt_ov017_021d60f4(void*);
extern "C" void* GetEventActorState_ov001_0215ab20(void*);
extern "C" void* func_ov001_0215a3f8(void* arg0, Struct_ov001_02158efc arg1);

// USA: func_ov001_0215c468
extern "C" ARM int func_ov001_0215c468(void* arg0) {
    void* var0 = GetEventActorState_ov001_0215ab20(GetScriptValueAsInt_ov017_021d60f4(arg0));
    if (var0 == NULL) {
        return 0;
    }
    Struct_ov001_02158efc var1;
    var1.x_0_ = (int)(4096.0f * GetScriptValueAsFloat_ov017_021d6110((char*)arg0 + 0x8));
    var1.y_4_ = (int)(4096.0f * GetScriptValueAsFloat_ov017_021d6110((char*)arg0 + 0x10));
    var1.z_8_ = (int)(4096.0f * GetScriptValueAsFloat_ov017_021d6110((char*)arg0 + 0x18));
    func_ov001_0215a3f8(var0, var1);
    return 1;
}
