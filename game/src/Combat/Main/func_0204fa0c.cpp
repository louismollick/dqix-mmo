#include <globaldefs.h>
struct TextWindow_0204fa0c { char unknown_0_[0xc5]; unsigned char flags_c5_; };
extern "C" char* GetWindowTile_020421b0(int);
extern "C" void DrawTextWindowTile_0204e1c8(TextWindow_0204fa0c*, char*, int, int, int, int, int, int);
// USA: DrawTextWindowCursorMark_0204fa0c
extern "C" ARM void DrawTextWindowCursorMark_0204fa0c(TextWindow_0204fa0c* textWindow, short x, short y) {
    if (!(textWindow->flags_c5_ & 0x40)) return;
    short left = x - 6;
    short top = y - 2;
    short right = left + 8;
    short bottom = top + 8;
    short tileXs[4];
    short tileYs[4];
    tileXs[0] = left;
    tileXs[2] = left;
    tileXs[1] = right;
    tileXs[3] = right;
    tileYs[0] = top;
    tileYs[1] = top;
    tileYs[2] = bottom;
    tileYs[3] = bottom;
    unsigned char tileIndex = 16;
    for (unsigned char i = 0; i < 4; ++i) {
        char* tile = GetWindowTile_020421b0(tileIndex);
        if (tile) {
            DrawTextWindowTile_0204e1c8(textWindow, tile, tileXs[i], tileYs[i], 8, 8, 0xf0, 15);
        }
        ++tileIndex;
    }
}
