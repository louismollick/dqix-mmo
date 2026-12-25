#include <globaldefs.h>
extern "C" void ClearSpriteText_0203c198(char* spriteText);

// USA: ClearBattleUISpriteText_ov000_02174dc0
extern "C" ARM void ClearBattleUISpriteText_ov000_02174dc0(void* battleUI) {
    int i;
#if !defined(jpn)
    for (i = 0; i < 3; i++) {
        ClearSpriteText_0203c198((char*)battleUI + 0x1b0c + i * 0x18);
    }
#endif
    for (i = 0; i < 8; i++) {
#if defined(jpn)
        ClearSpriteText_0203c198((char*)battleUI + 0x1d94 + i * 0x38);
#else
        ClearSpriteText_0203c198((char*)battleUI + 0x1c5c + i * 0x18);
#endif
    }
}
