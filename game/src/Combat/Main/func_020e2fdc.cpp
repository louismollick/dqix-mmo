#include <globaldefs.h>
#include "NitroSDK/Graphics3D/RenderCommandCallbacks.h"

extern Struct_020f2c14 gBillboardGeometryCommands_020f2c5c;
// USA: func_020e2fdc
extern "C" ARM void func_020e2fdc(Nitro3DRenderCommandHandler* arg0) {
    SendBillboardMatrix_020e2d54(1, arg0, &gBillboardGeometryCommands_020f2c5c);
}
