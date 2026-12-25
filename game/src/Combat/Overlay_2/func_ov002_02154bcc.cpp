#include <globaldefs.h>
#include "Graphics/OBJSpriteSet.h"

// USA: DrawSpriteSetMetatileAt_ov002_02154bcc
extern "C" ARM void DrawSpriteSetMetatileAt_ov002_02154bcc(int x, int y, void* spriteSet, int metatileIndex, unsigned char objIndex, unsigned char paletteIndex) {
    int metatiles = *(int*)((char*)spriteSet + 0x40);
    char* metatile = NULL;
    if (metatiles != 0) {
        unsigned short metatileCount = *(unsigned short*)((char*)spriteSet + 0x4e);
        if ((unsigned int)metatileIndex < metatileCount) {
            metatile = (char*)metatiles + metatileIndex * 0x28;
        }
    }
    if (metatile == NULL) {
        return;
    }
    *(int*)(metatile + 0x14) = x << 12;
    *(int*)(metatile + 0x18) = y << 12;
    if (paletteIndex != 0xff) {
        metatile[0x25] = paletteIndex;
    }
    if (objIndex != 0xff) {
        metatile[0x22] = objIndex;
    }
    ((OBJSpriteSet*)(spriteSet))->DrawMetatile((OBJSpriteSet::Metatile*)(metatile));
}
