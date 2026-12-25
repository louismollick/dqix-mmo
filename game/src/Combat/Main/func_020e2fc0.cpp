#include <globaldefs.h>
#include "NitroSDK/Graphics3D/RenderCommandCallbacks.h"

extern Struct_020f2c14 data_020f2c14;
// USA: func_020e2fc0
extern "C" ARM void func_020e2fc0(Nitro3DRenderCommandHandler* arg0) {
    SendBillboardMatrix_020e2d54(0, arg0, &data_020f2c14);
}
