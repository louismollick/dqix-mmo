#include <globaldefs.h>
#include "Graphics/OBJSpriteSet.h"

struct Struct_ov013_02187784 {
    char unknown_0_[0x14];
    int positionX_14_;
    int positionY_18_;
    char unknown_1c_[0x22 - 0x1c];
    unsigned char destinationObjIndex_22_;
    char unknown_23_[0x25 - 0x23];
    unsigned char paletteIndex_25_;
    unsigned char priority_26_;
};

// USA: DrawSkillEntriesPanelSkillIcons_ov013_02187784
extern "C" ARM void DrawSkillEntriesPanelSkillIcons_ov013_02187784(void* panel) {
    unsigned char* panelBytes = (unsigned char*)panel;
    if (*(void**)(panelBytes + 0x48) == 0) return;
    if (panelBytes[0x69] & 1) return;
    signed char iconIndex = *(signed char*)(panelBytes + 0x6a);
    if (iconIndex < 0) return;

    char* metatiles = *(char**)(panelBytes + 0x4c);
    Struct_ov013_02187784* metatile = (Struct_ov013_02187784*)(metatiles + iconIndex * 0x28);

    for (int i = 0; i < 10; i++) {
        short* iconXPositions = *(short**)(panelBytes + 0x50);
        short x = iconXPositions[i];
        if (x >= 0) {
            short* iconYPositions = *(short**)(panelBytes + 0x54);
            short y = iconYPositions[i];
            if (y >= 0) {
                metatile->positionX_14_ = x << 12;
                metatile->positionY_18_ = y << 12;
                metatile->destinationObjIndex_22_ = i + 0x20;
                metatile->priority_26_ = 0;
                unsigned char* iconPalettes = *(unsigned char**)(panelBytes + 0x58);
                metatile->paletteIndex_25_ = iconPalettes[i];
                ((OBJSpriteSet*)(*(void**)(panelBytes + 0x48)))->DrawMetatile((OBJSpriteSet::Metatile*)(metatile));
            }
        }
    }
}
