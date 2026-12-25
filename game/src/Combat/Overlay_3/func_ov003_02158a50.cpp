// USA: func_ov003_02158a50
#include <globaldefs.h>
#include "World/Object3D.h"
enum { Enum_ov003_02158a50_640 = 0x280 };
enum { Enum_ov003_02158a50_812 = 0x32c };

extern unsigned char gAbbeyEffectAnimationName_ov003_0217fe16;

extern "C" ARM void func_ov003_02158a50(unsigned char* arg0) {
    ((Object3D*)(arg0 + Enum_ov003_02158a50_640))->MaybeSetRegularAnimation((char const*)&gAbbeyEffectAnimationName_ov003_0217fe16, 9);
    ((Object3D*)(arg0 + Enum_ov003_02158a50_640))->DisableFlag(0x40000);
    *(int*)(arg0 + Enum_ov003_02158a50_812) = 1;
}
