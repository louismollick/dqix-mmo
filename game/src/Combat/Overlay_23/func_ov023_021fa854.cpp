#include <globaldefs.h>

// USA: GetSpriteSetMetatile_ov023_021fa854
extern "C" ARM void* GetSpriteSetMetatile_ov023_021fa854(char* spriteSet, unsigned int metatileIndex) {
    void* metatiles = *(void**)(spriteSet + 0x40);
    void* metatile = NULL;
    if (metatiles != NULL) {
        unsigned short metatileCount = *(unsigned short*)(spriteSet + 0x4e);
        if (metatileIndex < metatileCount) {
            metatile = (char*)metatiles + metatileIndex * 0x28;
        }
    }
    return metatile;
}
