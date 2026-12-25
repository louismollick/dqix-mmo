#include <globaldefs.h>
#if defined(jpn)
#define IS_JPN 1
#else
#define IS_JPN 0
#endif

extern "C" void ClearSpriteTextSlot_0203be8c(char* slot);

// USA: ResetSpriteTextManager_0203c304
extern "C" ARM void ResetSpriteTextManager_0203c304(char* spriteTextManager) {
    int i;
    for (i = 0; i < (IS_JPN ? 0x60 : 0x20); i++) {
        ClearSpriteTextSlot_0203be8c(spriteTextManager + 4 + i * (IS_JPN ? 0x10 : 0x28));
    }
    *(int*)spriteTextManager = 0;
    *(short*)(spriteTextManager + (IS_JPN ? 0x612 : 0x512)) = 0;
    *(int*)(spriteTextManager + (IS_JPN ? 0x604 : 0x504)) = 1;
    *(int*)(spriteTextManager + (IS_JPN ? 0x60c : 0x50c)) = 0;
    *(int*)(spriteTextManager + (IS_JPN ? 0x608 : 0x508)) = 0;
    *(short*)(spriteTextManager + (IS_JPN ? 0x610 : 0x510)) = (IS_JPN ? 0 : 4);
}
