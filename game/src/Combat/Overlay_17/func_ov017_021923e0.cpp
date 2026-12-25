#include <globaldefs.h>
#include "NitroSDK/Graphics3D/Graphics3D.h"
void Nitro3D_SetModelPolygonID(Nitro3DModel* model, int id);


// USA: SetGameObjectPolygonID_ov017_021923e0
extern "C" ARM void SetGameObjectPolygonID_ov017_021923e0(void* gameObject, unsigned int polygonID) {
    void* model = *(void**)((char*)gameObject + 0x8);
    if (model == NULL) {
        return;
    }
    void* rawInternalModel = *(void**)((char*)model + 0x54);
    if (rawInternalModel == NULL) {
        return;
    }
    Nitro3D_SetModelPolygonID((Nitro3DModel*)(rawInternalModel), polygonID);
}
