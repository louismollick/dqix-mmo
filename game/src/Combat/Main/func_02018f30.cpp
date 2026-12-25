#include <globaldefs.h>
#include "NitroSDK/Graphics3D/Graphics3D.h"


#if defined(jpn)
enum { Enum_02018f30_1260 = 0x50c, Enum_02018f30_54 = 0x56 };
#else
enum { Enum_02018f30_1260 = 0x4ec, Enum_02018f30_54 = 0x36 };
#endif

// USA: SetChestModelsDiffuseColor_02018f30
extern "C" ARM void SetChestModelsDiffuseColor_02018f30(unsigned char* zone) {
    int i;
    for (i = 0; i < 2; i++) {
        void* model = *(void**)(zone + i * 0xac + Enum_02018f30_1260);
        if (model != NULL) {
            Nitro3D_SetModelDiffuseColor((Nitro3DModel*)(model), *(unsigned short*)(zone + Enum_02018f30_54));
        }
    }
}
