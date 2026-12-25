#include <globaldefs.h>
#include "World/ZoneLootableRecord.h"
#include "Graphics/SPRSprite.h"

// USA: DestroySPRSprite_0201c108
extern "C" ARM void* DestroySPRSprite_0201c108(void* element)
{
    Struct_02012fa4* sprite = static_cast<Struct_02012fa4*>(element);
    ((SPRSprite*)(sprite))->Release();
    ((SPRSprite::Names*)(&sprite->unknown_14_))->Reset();
    sprite->~Struct_02012fa4();
    return element;
}
