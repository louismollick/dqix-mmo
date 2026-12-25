#include <globaldefs.h>

extern "C" void LoadToMainObjVRAM(int, int, unsigned int);
extern "C" void LoadToSubObjVRAM(int, int, unsigned int);

struct Struct_02076994 {
    char unknown_0_[0x50];
    int is256Color_50_;
    char unknown_54_[0xa];
    unsigned char isSubScreen_5e_;
    char unknown_5f_[1];
};

// USA: LoadBitmapToOBJTiles_02076994
extern "C" ARM void LoadBitmapToOBJTiles_02076994(struct Struct_02076994* sprite, char* fileData, char* vramOffset, unsigned int pieceWidth, unsigned int pieceHeight) {
    unsigned int height = pieceHeight;
    unsigned int widthInTiles = pieceWidth >> 3;
    unsigned int tileLineSize = 4;
    unsigned int tileSize = 0x20;
    if (sprite->is256Color_50_ == 1) {
        tileLineSize = 8;
        tileSize = 0x40;
    }
    unsigned int bitmapLineSize = widthInTiles * tileLineSize;
    unsigned int tileRowSize = widthInTiles * tileSize;
    unsigned int tileRowOffset = 0;
    unsigned int tileOffset;
    unsigned int j;
    unsigned int lineOffset;
    unsigned int k, i;
    char* destination = vramOffset;

    for (i = 0; i < (height >> 3); i++) {
        tileOffset = tileRowOffset;
        for (j = 0; j < widthInTiles; j++) {
            lineOffset = tileOffset;
            for (k = 0; k < 8; k++) {
                if (sprite->isSubScreen_5e_ == 0) {
                    LoadToMainObjVRAM((int)(fileData + lineOffset), (int)destination, tileLineSize);
                } else {
                    LoadToSubObjVRAM((int)(fileData + lineOffset), (int)destination, tileLineSize);
                }
                destination += tileLineSize;
                lineOffset += bitmapLineSize;
            }
            tileOffset += tileLineSize;
        }
        tileRowOffset += tileRowSize;
    }
}
