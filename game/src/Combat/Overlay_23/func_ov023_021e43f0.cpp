#include <globaldefs.h>
#include "Graphics/OBJSpriteSet.h"

#if defined(jpn)
#define FLAG_FIELD_021E43F0 0x56c
#else
#define FLAG_FIELD_021E43F0 0x634
#endif

extern "C" void GetLayoutGroupFirstElementPosition_ov023_021e2bdc(void* layout, int groupId, short* outX, short* outY);

// USA: DrawEquipMenuBackButton_ov023_021e43f0
extern "C" ARM void DrawEquipMenuBackButton_ov023_021e43f0(void* equipMenu) {
    short x, y;
    void* metatiles = *(void**)((char*)equipMenu + 0xcc);
    GetLayoutGroupFirstElementPosition_ov023_021e2bdc((char*)equipMenu + 0xd4, 0x1b, &x, &y);
    if (*(unsigned short*)((char*)equipMenu + FLAG_FIELD_021E43F0) & 0x800) {
        x++;
        y++;
        *(unsigned short*)((char*)equipMenu + FLAG_FIELD_021E43F0) &= ~0x800;
    }
    *(int*)((char*)metatiles + 0x3c) = x << 12;
    *(int*)((char*)metatiles + 0x40) = y << 12;
    *(unsigned char*)((char*)metatiles + 0x4a) = 0x79;
    *(unsigned char*)((char*)metatiles + 0x4e) = 2;
    ((OBJSpriteSet*)(*(void**)((char*)equipMenu + 0xc8)))->DrawMetatile((OBJSpriteSet::Metatile*)((char*)metatiles + 0x28));
}
