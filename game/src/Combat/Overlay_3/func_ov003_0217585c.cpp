#include <globaldefs.h>
#include "Graphics/OBJSpriteSet.h"
#if defined(jpn)
enum { Enum_ov003_0217585c_2096 = 0x7ac };
enum { Enum_ov003_0217585c_2008 = 0x754 };
#else
enum { Enum_ov003_0217585c_2096 = 0x830 };
enum { Enum_ov003_0217585c_2008 = 0x7d8 };
#endif


// USA: DrawShopMetatileAt_ov003_0217585c
extern "C" ARM void DrawShopMetatileAt_ov003_0217585c(void* shop, int x, int y, int metatileIndex, unsigned char destinationObjIndex) {
    char* metatile = *(char**)((char*)shop + Enum_ov003_0217585c_2096) + metatileIndex * 0x28;
    *(unsigned char*)(metatile + 0x22) = destinationObjIndex;
    *(int*)(metatile + 0x14) = x << 12;
    *(int*)(metatile + 0x18) = y << 12;
    ((OBJSpriteSet*)((char*)shop + Enum_ov003_0217585c_2008))->DrawMetatile((OBJSpriteSet::Metatile*)(metatile));
}
