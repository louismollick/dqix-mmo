#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Graphics/OBJSpriteSet.h"

enum { Enum_ov003_0216d77c_4860 = 0x12fc };
enum { Enum_ov003_0216d77c_4880 = 0x1310 };
enum { Enum_ov003_0216d77c_4716 = 0x126c };



// USA: DestroyInnReceptionGraphics_ov003_0216d77c
extern "C" ARM void DestroyInnReceptionGraphics_ov003_0216d77c(void* reception) {
    unsigned char* receptionBytes = (unsigned char*)reception;

    if (((SafeAllocator*)(receptionBytes + Enum_ov003_0216d77c_4860))->GetSignedAllocator() != NULL) {
        ((SafeAllocator*)(receptionBytes + Enum_ov003_0216d77c_4860))->Destroy();
    }
    if (((SafeAllocator*)(receptionBytes + Enum_ov003_0216d77c_4880))->GetSignedAllocator() != NULL) {
        ((SafeAllocator*)(receptionBytes + Enum_ov003_0216d77c_4880))->Destroy();
    }
    ((OBJSpriteSet*)(receptionBytes + Enum_ov003_0216d77c_4716))->Destroy();

    volatile unsigned int* displayControl = (volatile unsigned int*)0x4000000;
    *displayControl = (*displayControl & ~0x1f00) | ((unsigned int)*(int*)receptionBytes << 8);
}
