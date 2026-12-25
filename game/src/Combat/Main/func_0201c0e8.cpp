#include <globaldefs.h>
#include "World/ZoneLootableRecord.h"
#include "Memory/PlacementNew.h"
#include "Graphics/SPRSprite.h"

// USA: ConstructSPRSprite_0201c0e8
extern "C" ARM void* ConstructSPRSprite_0201c0e8(void* element)
{
    Struct_02012fa4* sprite = new (element) Struct_02012fa4;
    ((SPRSprite::Names*)(&sprite->unknown_14_))->Reset();
    ((SPRSprite*)(sprite))->Reset();
    return element;
}
