#include <globaldefs.h>
extern "C" void ClearSpriteText_0203c198(char* spriteText);

// USA: ClearBattleUISpriteText_ov000_02174dc0
extern "C" ARM void ClearBattleUISpriteText_ov000_02174dc0(void* battleUI) {
    int i;
    for (i = 0; i < 3; i++) {
        ClearSpriteText_0203c198((char*)battleUI + 0x1b0c + i * 0x18);
    }
    for (i = 0; i < 8; i++) {
        ClearSpriteText_0203c198((char*)battleUI + 0x1c5c + i * 0x18);
    }
}
