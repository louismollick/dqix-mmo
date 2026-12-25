#include <globaldefs.h>
#include "Resource/CharacterCreationUI.h"

struct TextWindowManager_0205d81c;
struct TextWindow_0205d0e0 {
    unsigned char unknown_0_[0xac];
    short tileX_ac_, tileY_ae_;
};
struct TextWindow_0204c654;

struct Struct_ov002_0216c98a {
    short offsets_0_[4];
};

extern "C" struct TextWindow_0205d0e0 *FindTextWindow_0205d81c(struct TextWindowManager_0205d81c *windowManager, int windowId);
extern "C" void DrawSpriteSetMetatileAt_ov002_02154bcc(int x, int y, void *spriteSet, int metatileIndex, unsigned char objIndex, unsigned char paletteIndex);
extern "C" void SetTextWindowEntryRect_0204c654(TextWindow_0204c654 *textWindow, int entryIndex, short x, short y, short width, short height);

#if defined(jpn)
enum { Enum_ov002_0215ad70_3784 = 0xe20, Enum_ov002_0215ad70_6760 = 0x19c0, Enum_ov002_0215ad70_7174 = 0x1ace,
       Enum_ov002_0215ad70_28 = 0x1d, Enum_ov002_0215ad70_29 = 0x1e, Enum_ov002_0215ad70_22 = 0x18, Enum_ov002_0215ad70_17 = 0x13, Enum_ov002_0215ad70_20 = 0x16 };
#else
enum { Enum_ov002_0215ad70_3784 = 0xec8, Enum_ov002_0215ad70_6760 = 0x1a68, Enum_ov002_0215ad70_7174 = 0x1c06,
       Enum_ov002_0215ad70_28 = 0x1c, Enum_ov002_0215ad70_29 = 0x1d, Enum_ov002_0215ad70_22 = 0x16, Enum_ov002_0215ad70_17 = 0x11, Enum_ov002_0215ad70_20 = 0x14 };
#endif
extern Struct_ov002_0216c98a gColorSwatchOffsets_ov002_0216c98a;

namespace {
struct Struct_ov002_0215ad70 {
    unsigned char unknown_0_[Enum_ov002_0215ad70_3784];
    Struct_ov023_021d9c7c windowManager_ec8_;
    unsigned char unknown_f84_[Enum_ov002_0215ad70_6760 - Enum_ov002_0215ad70_3784 - sizeof(Struct_ov023_021d9c7c)];
    void* pSpriteSet_1a68_;
    unsigned char unknown_1a6c_[Enum_ov002_0215ad70_7174 - Enum_ov002_0215ad70_6760 - 4];
    short colorCursorIndex_1c06_;
};
}

// USA: DrawColorWindowSprites_ov002_0215ad70
// JPN: func_ov002_0215c0d8
extern "C" ARM void DrawColorWindowSprites_ov002_0215ad70(unsigned char *menuBytes) {
    Struct_ov002_0215ad70* menu = ((Struct_ov002_0215ad70*)(menuBytes));
    struct TextWindow_0205d0e0 *window =
        FindTextWindow_0205d81c(((TextWindowManager_0205d81c*)(&menu->windowManager_ec8_)), Enum_ov002_0215ad70_28);
    if (window == 0) {
        return;
    }
    int windowX             = static_cast<short>(window->tileX_ac_ * 8);
    int windowY             = static_cast<short>(window->tileY_ae_ * 8);
    Struct_ov002_0216c98a swatchOffsets = gColorSwatchOffsets_ov002_0216c98a;
    unsigned char swatchNumber       = 0;
    unsigned short metatileIndex   = Enum_ov002_0215ad70_22;
    for (unsigned char row = 0; row < 4; row++) {
        for (unsigned char column = 0; column < 4; column++) {
            short colorIndex;
            int y;
            short offsetX;
            offsetX       = swatchOffsets.offsets_0_[column];
            short offsetY = swatchOffsets.offsets_0_[row];
            short x = (short) (offsetX + windowX);
            y       = (short) (offsetY + windowY);
            DrawSpriteSetMetatileAt_ov002_02154bcc(x, y, menu->pSpriteSet_1a68_, metatileIndex++, (unsigned char) (swatchNumber * 4 + 0xc),
                                              0xff);
            colorIndex = (short) (column + row * 4);
            if (menu->colorCursorIndex_1c06_ == colorIndex) {
                DrawSpriteSetMetatileAt_ov002_02154bcc(x, y, menu->pSpriteSet_1a68_, Enum_ov002_0215ad70_17, 8, 0xff);
            }
            SetTextWindowEntryRect_0204c654(((TextWindow_0204c654*)(window)), colorIndex, offsetX, offsetY, 0x18, 0x18);
            swatchNumber++;
        }
    }
    window = FindTextWindow_0205d81c(((TextWindowManager_0205d81c*)(&menu->windowManager_ec8_)), Enum_ov002_0215ad70_29);
    if (window == 0) {
        return;
    }
    int previewX = window->tileX_ac_;
    int previewY = window->tileY_ae_;
    previewX     = (short) (previewX * 8) + 0x10;
    previewY     = (short) (previewY * 8) + 0x18;
    DrawSpriteSetMetatileAt_ov002_02154bcc(previewX, previewY, menu->pSpriteSet_1a68_, Enum_ov002_0215ad70_20, 0x54, 8);
}

