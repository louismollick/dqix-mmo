#include <globaldefs.h>
#include "std_library_functions.h"

extern char* gSpriteTextManager_02105244;
extern "C" void ReleaseSpriteTextSlots_0203c54c(char* spriteTextManager, short* slotIndices);

// USA: ClearSpriteText_0203c198
extern "C" ARM void ClearSpriteText_0203c198(char* spriteText) {
    if (gSpriteTextManager_02105244 == NULL) return;
#if defined(jpn)
    ReleaseSpriteTextSlots_0203c54c(gSpriteTextManager_02105244, reinterpret_cast<short*>(spriteText));
    memset(spriteText, -1, 0x14);
    *(unsigned int*)(spriteText + 0x30) &= ~0xff0000;
#else
    ReleaseSpriteTextSlots_0203c54c(gSpriteTextManager_02105244, (short*)(spriteText + 0x14));
    *(short*)(spriteText + 0x14) = -1;
#endif
}
