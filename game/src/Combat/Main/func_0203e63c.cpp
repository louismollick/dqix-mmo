#include <globaldefs.h>

struct Struct_0203e63c {
    unsigned short* pColors_0_;      // 0x0
    unsigned short unknown_4_;  // 0x4
    unsigned short colorCount_6_;     // 0x6
    unsigned short searchSpan_8_;      // 0x8
    unsigned short colorMask_a_;      // 0xa
};

// USA: FindPaletteColorIndex_0203e63c
extern "C" ARM unsigned char FindPaletteColorIndex_0203e63c(Struct_0203e63c* palette, unsigned int color) {
    unsigned int maskedColor;
    int base, searchSpan;
    if (!(color & 0x8000)) return 0;
    base = 0;
    searchSpan = palette->searchSpan_8_;
    maskedColor = (unsigned short)(color & palette->colorMask_a_);
    for (; searchSpan > 0; ) {
        int index;
        searchSpan >>= 1;
        index = base + searchSpan;
        if ((unsigned int)index < palette->colorCount_6_) {
            unsigned short paletteColor = palette->pColors_0_[index];
            int comparison;
            if (maskedColor == paletteColor) comparison = 0;
            else if (maskedColor < paletteColor) comparison = -1;
            else comparison = 1;
            if (comparison == 0) return index;
            if (comparison > 0) base += searchSpan;
        }
    }
    return 0;
}
