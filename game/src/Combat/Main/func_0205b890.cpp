#include <globaldefs.h>

struct CanvasRect_0205b1ac { int characterOffset_0_; short x_4_, y_6_, width_8_, height_a_; };
struct Struct_0205b890_2 { unsigned short word0_0_, word1_2_, word2_4_; };
struct Struct_0205b890 {
    unsigned short numObjs_0_, unknown_2_;
    Struct_0205b890_2* unknown_4_;
    Struct_0205b890_2* pOAMEntries_8_;
};

// USA: BuildCanvasRectsFromMetatile_0205b890
extern "C" ARM void BuildCanvasRectsFromMetatile_0205b890(CanvasRect_0205b1ac* rects, int rectCapacity, Struct_0205b890* metatile) {
    unsigned short numObjs;
    int characterIndex;
    Struct_0205b890_2* oamEntry;
    int firstCharacterIndex;
    int firstX;
    int firstY;
    unsigned short i;
    short x;
    short y;
    short width;
    short height;
    if (!rects || !metatile) return;
    numObjs = metatile->numObjs_0_;
    if (rectCapacity < numObjs) return;
    oamEntry = metatile->pOAMEntries_8_;
    if (!oamEntry) return;
    for (i = 0; i < numObjs; oamEntry++, i++) {
        x = oamEntry->word1_2_ & 0x1f;
        y = oamEntry->word0_0_ & 0xf;
        unsigned short shape = (oamEntry->word0_0_ & 0xc000) >> 14;
        unsigned short size = (oamEntry->word1_2_ & 0xc000) >> 14;
        switch (shape) {
        case 0:
            if (size == 0) { width = 8; height = 8; }
            else if (size == 1) { width = 16; height = 16; }
            else if (size == 2) { width = 32; height = 32; }
            else if (size == 3) { width = 64; height = 64; }
            break;
        case 1:
            if (size == 0) { width = 16; height = 8; }
            else if (size == 1) { width = 32; height = 8; }
            else if (size == 2) { width = 32; height = 16; }
            else if (size == 3) { width = 64; height = 32; }
            break;
        case 2:
            if (size == 0) { width = 8; height = 16; }
            else if (size == 1) { width = 8; height = 32; }
            else if (size == 2) { width = 16; height = 32; }
            else if (size == 3) { width = 32; height = 64; }
            break;
        }
        characterIndex = oamEntry->word2_4_ & 0x3ff;
        if (i == 0) {
            firstX = x;
            firstY = y;
            firstCharacterIndex = characterIndex;
        }
#if defined(jpn)
        rects[i].characterOffset_0_ = characterIndex - firstCharacterIndex;
        rects[i].x_4_ = x - firstX;
        rects[i].y_6_ = y - firstY;
#else
        rects[i].characterOffset_0_ = (characterIndex - firstCharacterIndex) << 5;
        x -= firstX;
        y -= firstY;
        rects[i].x_4_ = x;
        rects[i].y_6_ = y;
#endif
        rects[i].width_8_ = width;
        rects[i].height_a_ = height;
    }
}
