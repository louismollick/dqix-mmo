#include <globaldefs.h>
#include "std_library_functions.h"
#include "Combat/Overlay_1/EventArgs.h"

extern "C" float GetScriptValueAsFloat_ov017_021d6110(void*);
extern "C" void* func_ov001_02158efc(void* arg0, Struct_ov001_02158efc arg1);

struct Struct_ov001_02165880_20 { char unknown_0_[0x24]; void* unknown_24_; };
extern Struct_ov001_02165880_20 data_ov001_02165880;

// USA: func_ov001_0215d19c
extern "C" ARM int func_ov001_0215d19c(void* arg0) {
    Struct_ov001_02158efc var0;
    memset(&var0, 0, 0xc);
    var0.x_0_ = (int)(4096.0f * GetScriptValueAsFloat_ov017_021d6110(arg0));
    var0.y_4_ = (int)(4096.0f * GetScriptValueAsFloat_ov017_021d6110((char*)arg0 + 0x8));
    var0.z_8_ = (int)(4096.0f * GetScriptValueAsFloat_ov017_021d6110((char*)arg0 + 0x10));
    func_ov001_02158efc(data_ov001_02165880.unknown_24_, var0);
    return 1;
}
