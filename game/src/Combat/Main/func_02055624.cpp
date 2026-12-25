#include "Graphics/Model3D.h"
#include <globaldefs.h>

// USA: RestageEffectResourcePalette_02055624
extern "C" ARM void RestageEffectResourcePalette_02055624(void* effect) {
    Model3D* model = *(Model3D**)((char*)effect + 0x1c);
    if (model == NULL) return;
    model->RestageTexturePalette();
}
