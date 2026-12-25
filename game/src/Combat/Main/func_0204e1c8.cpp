#include "host.h"
#include <globaldefs.h>

struct TextWindow_0204e1c8 {
    char unknown_0_[8];
    unsigned char* pCharacterData_8_;
    char unknown_c_[0xa8 - 0xc];
    short width_a8_;
    short height_aa_;
};

// USA: DrawTextWindowTile_0204e1c8
extern "C" ARM void DrawTextWindowTile_0204e1c8(TextWindow_0204e1c8* textWindow, unsigned char* tile, short left, short y, short width, short height, unsigned char oddPixelMask, unsigned char evenPixelMask) {
    int pixelX;
    unsigned char pixelPair;
    short x;
    short rowFirstTile;
    short i;
    short j;
    if (tile == NULL) {
        return;
    }
    if (width == 8 && height == 8 && oddPixelMask == 0xf0 && evenPixelMask == 15)
        host_window_tile(textWindow, tile, left, y, 1);
    short windowWidth = textWindow->width_a8_;
    short windowHeight = textWindow->height_aa_;
    for (i = 0; i < height; i++) {
        short rowInTile = y & 7;
        short rowByteOffset = rowInTile << 2;
        rowFirstTile = y >> 3;
        bool isRowInside = rowFirstTile >= 0 && rowFirstTile < windowHeight;
        rowFirstTile *= textWindow->width_a8_;
        x = left;
        for (j = 0; j < width; j++) {
            pixelX = x;
            short tileColumn = pixelX >> 3;
            bool isColumnInside = tileColumn >= 0 && tileColumn < windowWidth;
            short tileIndex = rowFirstTile + tileColumn;
            // The party cursor starts two pixels left of the window. Still
            // consume those source pixels, without wrapping to the previous row.
            bool inside = isColumnInside && isRowInside;
            short byteOffset = tileIndex * 32;
            byteOffset += (short)(pixelX & 7) >> 1;
            byteOffset += rowByteOffset;
            if (inside) pixelPair = textWindow->pCharacterData_8_[byteOffset];
            if (left & 1) {
                if (j & 1) {
                    if (inside) {
                        unsigned char oddPixel = *tile & oddPixelMask;
                        if (oddPixel) {
                            oddPixel >>= 4;
                            pixelPair &= 0xf0;
                            pixelPair |= oddPixel;
                        }
                        textWindow->pCharacterData_8_[byteOffset] = pixelPair;
                    }
                    tile++;
                } else {
                    if (inside) {
                        unsigned char evenPixel = *tile & evenPixelMask;
                        if (evenPixel) {
                            evenPixel <<= 4;
                            pixelPair &= 0x0f;
                            pixelPair |= evenPixel;
                        }
                        textWindow->pCharacterData_8_[byteOffset] = pixelPair;
                    }
                }
            } else {
                if (j & 1) {
                    if (inside) {
                        unsigned char oddPixel = *tile & oddPixelMask;
                        if (oddPixel) {
                            pixelPair &= 0x0f;
                            pixelPair |= oddPixel;
                        }
                        textWindow->pCharacterData_8_[byteOffset] = pixelPair;
                    }
                    tile++;
                } else {
                    if (inside) {
                        unsigned char evenPixel = *tile & evenPixelMask;
                        if (evenPixel) {
                            pixelPair &= 0xf0;
                            pixelPair |= evenPixel;
                        }
                        textWindow->pCharacterData_8_[byteOffset] = pixelPair;
                    }
                }
            }
            x++;
        }
        y++;
    }
}
