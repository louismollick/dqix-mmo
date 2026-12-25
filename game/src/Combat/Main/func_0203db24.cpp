#include <globaldefs.h>

// USA: SetNPCSpriteCache_0203db24
extern "C" ARM void SetNPCSpriteCache_0203db24(unsigned char* npc, int spriteCache) {
    int* sprite = *(int**)(npc + 0x14);
    if (sprite != NULL) {
        *sprite = spriteCache;
    }
}
