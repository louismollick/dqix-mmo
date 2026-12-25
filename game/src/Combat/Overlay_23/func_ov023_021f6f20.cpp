#include <globaldefs.h>
#include "Graphics/SPRSprite.h"

extern "C" void InitMenuObjectBase_ov023_021f6ed8(void* object);
extern "C" void func_ov023_021f71a8(void* arg0, int arg1);

// USA: InitSPRSpriteMenuObject_ov023_021f6f20
extern "C" ARM int InitSPRSpriteMenuObject_ov023_021f6f20(void* object, int menu, int id, int heapId, int textureNodeId, unsigned int fileName) {
    InitMenuObjectBase_ov023_021f6ed8(object);
    *(unsigned short*)((char*)object + 0x4) = 0;
    *(unsigned short*)((char*)object + 0x6) = id;
    *(unsigned short*)((char*)object + 0x8) = heapId;
    *(unsigned short*)((char*)object + 0xa) = textureNodeId;
    *(unsigned int*)((char*)object + 0x10) = fileName;
    ((SPRSprite*)((char*)object + 0x20))->Reset();
    func_ov023_021f71a8(object, menu);
    *(unsigned short*)((char*)object + 0xa8) = 0;
    *(unsigned short*)((char*)object + 0xaa) = 0;
    return 1;
}
