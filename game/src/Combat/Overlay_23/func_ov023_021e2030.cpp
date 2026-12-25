#include <globaldefs.h>

extern "C" void DrawTextWindowTile_0204e1c8(int textWindow, void* tile, void* left, void* y, int width, int height, int oddPixelMask, int evenPixelMask);

// USA: DrawTextWindowIcon_ov023_021e2030
extern "C" ARM void DrawTextWindowIcon_ov023_021e2030(int textWindow, int x, int y, void* tile) {
    short top;
    for (int i = 0; i < 2; i++) {
        top = (short)(y + (i << 3));
        for (int j = 0; j < 2; j++) {
            short left = (short)(x + (j << 3));
            DrawTextWindowTile_0204e1c8(textWindow, tile, (void*)(int)left, (void*)(int)top, 8, 8, 0xf0, 0xf);
            tile = (char*)tile + 0x20;
        }
    }
}
