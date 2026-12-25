#include <globaldefs.h>
#include "Graphics/Model3D.h"

// USA: RestageEffectResourceImage_0205560c
extern "C" ARM void RestageEffectResourceImage_0205560c(void* effect) {
    Model3D* model = *(Model3D**)((char*)effect + 0x1c);
    if (model != NULL)
        model->RestageTextureImage();
}
