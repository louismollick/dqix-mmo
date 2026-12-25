#include <globaldefs.h>

// USA: GetSpriteSetMetatile_ov004_0215e438
extern "C" ARM void* GetSpriteSetMetatile_ov004_0215e438(void* spriteSet, int metatileIndex) {
    void* metatiles = *(void**)((char*)spriteSet + 0x40);
    void* metatile = NULL;
    if (metatiles != NULL) {
        unsigned short metatileCount = *(unsigned short*)((char*)spriteSet + 0x4e);
        if ((unsigned int)metatileIndex < metatileCount) {
            metatile = (char*)metatiles + metatileIndex * 0x28;
        }
    }
    return metatile;
}
