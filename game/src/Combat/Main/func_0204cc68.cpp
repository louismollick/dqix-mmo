#include "host.h"
#include <globaldefs.h>

struct TextWindow_0204cc68 {
    char unknown_0_[8];
    unsigned char* pCharacterData_8_;
    char unknown_c_[0x9c];
    short width_a8_;
    short height_aa_;
};

// USA: FillTextWindowRect_0204cc68
extern "C" ARM void FillTextWindowRect_0204cc68(TextWindow_0204cc68* textWindow, int colorIndex, short left, short top, short right, short bottom) {
    if (right < 0 || bottom < 0) {
        return;
    }
    short pixelHeight = (short)(textWindow->height_aa_ << 3);
    short pixelWidth = (short)(textWindow->width_a8_ << 3);
    if (right > pixelWidth) {
        return;
    }
    if (pixelHeight < bottom) {
        return;
    }
    if (left == right || top == bottom) {
        return;
    }
    host_rect(textWindow, colorIndex, left, top, right, bottom, 1);
    unsigned char highNibbleColor = (colorIndex & 0xf) << 4;
    int lowNibbleColor = colorIndex & 0xf;
    for (short y = top; y < bottom; y++) {
        short rowByteOffset = (short)(y & 7) << 2;
        int rowFirstTile = (short)(y >> 3) * textWindow->width_a8_;
        for (short x = left; x < right; x++) {
            short tileIndex = rowFirstTile + (short)(x >> 3);
            short byteOffset = (short)((short)(tileIndex << 5) + (short)((short)(x & 7) >> 1)) + rowByteOffset;
            unsigned char* characterData = textWindow->pCharacterData_8_;
            if (x & 1) {
                characterData[byteOffset] &= 0xf;
                characterData[byteOffset] |= highNibbleColor;
            } else {
                characterData[byteOffset] &= 0xf0;
                characterData[byteOffset] |= lowNibbleColor;
            }
        }
    }
}
