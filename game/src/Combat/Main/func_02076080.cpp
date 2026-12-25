#include <globaldefs.h>
#include "std_library_functions.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Graphics.h"
#include "NitroSDK/LoadToVRAM.h"
#include "Graphics/SPRSprite.h"

struct Struct_02047b40_5 {
    int animationCount_0_;
    void* pAnimationNames_4_;
};

struct Struct_02076080;
extern "C" void func_02076928(struct Struct_02076080* arg0, int arg1);

extern "C" void LoadBitmapToOBJTiles_02076994(void* sprite, unsigned char* fileData, unsigned int vramOffset, unsigned int pieceWidth, unsigned int pieceHeight);

struct OBJSPRSprite_02076080_2 {
    int** pPieceCharOffsets_0_;
    int** pPieceOAMShapeSizes_4_;
    int** pPieceXs_8_;
    int** pPieceYs_c_;
    unsigned short* pPieceCounts_10_;
    char unknown_14_[4];
    int* pFrameCounts_18_;
    void** pFrameNextIndices_1c_;
    void** pFrameDurations_20_;
    void** pFrameTextureIndices_24_;
    char unknown_28_[0xc];
    int vramSize_34_;
    int vramStart_38_;
    int paletteIndex_3c_;
    char unknown_40_[0x10];
    int is256Color_50_;
    struct Struct_02047b40_5 animationNames_54_;
    unsigned short textureCount_5c_;
    unsigned char isSubScreen_5e_;
    unsigned char isLoaded_5f_;
};

// USA: LoadOBJSPRSprite_02076080
extern "C" ARM int LoadOBJSPRSprite_02076080(struct OBJSPRSprite_02076080_2* sprite, SafeAllocator* allocator, unsigned char* fileData) {
    int objMappingBits;
    if (sprite->isSubScreen_5e_ == 0) {
        objMappingBits = DISPCNT & 0x300010;
    } else {
        objMappingBits = DISPCNTSUB & 0x300010;
    }

    int boundaryShift;
    switch (objMappingBits) {
    case 0:        return 1;
    case 0x10:     boundaryShift = 5; break;
    case 0x100010: boundaryShift = 6; break;
    case 0x200010: boundaryShift = 7; break;
    case 0x300010: boundaryShift = 8; break;
    default: return 1;
    }

    int colorFormat = 0;
    memcpy(&sprite->textureCount_5c_, fileData, 2);
    memcpy(&colorFormat, fileData + 2, 2);
    fileData += 4;

    switch (colorFormat) {
    case 3: sprite->is256Color_50_ = 0; break;
    case 4: sprite->is256Color_50_ = 1; break;
    default: return 1;
    }

    sprite->pPieceCounts_10_ = (unsigned short*)allocator->Allocate(sprite->textureCount_5c_ * 2);
    sprite->pPieceOAMShapeSizes_4_  = (int**)allocator->Allocate(sprite->textureCount_5c_ * 4);
    sprite->pPieceCharOffsets_0_  = (int**)allocator->Allocate(sprite->textureCount_5c_ * 4);
    sprite->pPieceXs_8_  = (int**)allocator->Allocate(sprite->textureCount_5c_ * 4);
    sprite->pPieceYs_c_  = (int**)allocator->Allocate(sprite->textureCount_5c_ * 4);

    unsigned int vramOffset = sprite->vramStart_38_;
    for (unsigned short i = 0; i < sprite->textureCount_5c_; i++) {
        unsigned short width, height;
        unsigned int pieceCount;
        memcpy(&width, fileData, 2);
        memcpy(&height, fileData + 2, 2);
        memcpy(&pieceCount, fileData + 4, 4);
        sprite->pPieceCounts_10_[i] = (unsigned short)pieceCount;
        fileData += 8;

        sprite->pPieceOAMShapeSizes_4_[i] = (int*)allocator->Allocate(pieceCount * 4);
        sprite->pPieceCharOffsets_0_[i] = (int*)allocator->Allocate(pieceCount * 4);
        sprite->pPieceXs_8_[i] = (int*)allocator->Allocate(pieceCount * 4);
        sprite->pPieceYs_c_[i] = (int*)allocator->Allocate(pieceCount * 4);

        for (int j = 0; j < pieceCount; j++) {
            unsigned short pieceX, pieceY, widthShift, heightShift;
            memcpy(&pieceX, fileData, 2);
            memcpy(&pieceY, fileData + 2, 2);
            memcpy(&widthShift, fileData + 4, 2);
            memcpy(&heightShift, fileData + 6, 2);
            unsigned int pieceWidth = 8u << widthShift;
            unsigned int pieceHeight = 8u << heightShift;

            sprite->pPieceXs_8_[i][j] = pieceX;
            fileData += 8;
            sprite->pPieceYs_c_[i][j] = pieceY;

            int* oamShapeSizes = sprite->pPieceOAMShapeSizes_4_[i];
            if (pieceWidth == 8 && pieceHeight == 8) {
                oamShapeSizes[j] = 0;
            } else if (pieceWidth == 0x10 && pieceHeight == 0x10) {
                oamShapeSizes[j] = 0x40000000;
            } else if (pieceWidth == 0x20 && pieceHeight == 0x20) {
                oamShapeSizes[j] = 0x80000000;
            } else if (pieceWidth == 0x40 && pieceHeight == 0x40) {
                oamShapeSizes[j] = 0xc0000000;
            } else if (pieceWidth == 0x10 && pieceHeight == 8) {
                oamShapeSizes[j] = 0x4000;
            } else if (pieceWidth == 0x20 && pieceHeight == 8) {
                oamShapeSizes[j] = 0x40004000;
            } else if (pieceWidth == 0x20 && pieceHeight == 0x10) {
                oamShapeSizes[j] = 0x80004000;
            } else if (pieceWidth == 0x40 && pieceHeight == 0x20) {
                oamShapeSizes[j] = 0xc0004000;
            } else if (pieceWidth == 8 && pieceHeight == 0x10) {
                oamShapeSizes[j] = 0x8000;
            } else if (pieceWidth == 8 && pieceHeight == 0x20) {
                oamShapeSizes[j] = 0x40008000;
            } else if (pieceWidth == 0x10 && pieceHeight == 0x20) {
                oamShapeSizes[j] = 0x80008000;
            } else if (pieceWidth == 0x20 && pieceHeight == 0x40) {
                oamShapeSizes[j] = 0xc0008000;
            }

            unsigned int pixelCount = pieceWidth * pieceHeight;
            unsigned int byteCount;
            if (colorFormat == 3) {
                byteCount = pixelCount >> 1;
            } else {
                byteCount = pixelCount;
            }
            sprite->pPieceCharOffsets_0_[i][j] = vramOffset >> boundaryShift;
            LoadBitmapToOBJTiles_02076994(sprite, fileData, sprite->pPieceCharOffsets_0_[i][j] << boundaryShift, pieceWidth, pieceHeight);
            fileData += byteCount;
            vramOffset += (byteCount + ((1 << boundaryShift) - 1)) & ~((1 << boundaryShift) - 1);
        }
    }

    sprite->vramSize_34_ = vramOffset - sprite->vramStart_38_;

    unsigned int colorCount;
    memcpy(&colorCount, fileData, 4);
    fileData += 4;

    if (colorCount <= 0x10) {
        int paletteOffset = sprite->paletteIndex_3c_ << 5;
        if (sprite->isSubScreen_5e_ == 0) {
            LoadToMainObjStandardPalette(fileData, paletteOffset, 0x20);
        } else {
            LoadToSubObjStandardPalette(fileData, paletteOffset, 0x20);
        }
    } else if (colorCount <= 0x100) {
        int paletteOffset = sprite->paletteIndex_3c_ << 9;
        if (sprite->isSubScreen_5e_ == 0) {
            LoadToMainObjStandardPalette(fileData, paletteOffset, 0x200);
        } else {
            LoadToSubObjStandardPalette(fileData, paletteOffset, 0x200);
        }
    } else {
        if (sprite->isSubScreen_5e_ == 0) {
            LoadToMainObjStandardPalette(fileData, 0, colorCount);
        } else {
            LoadToSubObjStandardPalette(fileData, 0, colorCount);
        }
    }

    fileData += colorCount * 2;
    memcpy(&sprite->animationNames_54_.animationCount_0_, fileData + 0x1e, 4);
    fileData += 0x22;
    ((SPRSprite::Names*)(&sprite->animationNames_54_))->Allocate(sprite->animationNames_54_.animationCount_0_, (SafeAllocator*)(allocator));

    int animationCount = sprite->animationNames_54_.animationCount_0_;
    if (sprite->animationNames_54_.animationCount_0_ > 0) {
        for (int i = 0; i < animationCount; i++) {
            memcpy((char*)sprite->animationNames_54_.pAnimationNames_4_ + i * 0x1e, fileData, 0x1e);
            fileData += 0x1e;
        }

        int arraySize = animationCount * 4;
        sprite->pFrameCounts_18_ = (int*)allocator->Allocate(arraySize);
        sprite->pFrameNextIndices_1c_ = (void**)allocator->Allocate(arraySize);
        sprite->pFrameDurations_20_ = (void**)allocator->Allocate(arraySize);
        sprite->pFrameTextureIndices_24_ = (void**)allocator->Allocate(arraySize);

        for (int i = 0; i < animationCount; i++) {
            memcpy(&sprite->pFrameCounts_18_[i], fileData, 4);
            fileData += 4;
            int frameArraySize = sprite->pFrameCounts_18_[i] * 4;
            sprite->pFrameNextIndices_1c_[i] = allocator->Allocate(frameArraySize);
            sprite->pFrameDurations_20_[i] = allocator->Allocate(frameArraySize);
            sprite->pFrameTextureIndices_24_[i] = allocator->Allocate(frameArraySize);
            memcpy(sprite->pFrameNextIndices_1c_[i], fileData, frameArraySize);
            fileData += frameArraySize;
            memcpy(sprite->pFrameDurations_20_[i], fileData, frameArraySize);
            fileData += frameArraySize;
            memcpy(sprite->pFrameTextureIndices_24_[i], fileData, frameArraySize);
            fileData += frameArraySize;
        }
    }

    sprite->isLoaded_5f_ = 1;
    func_02076928((struct Struct_02076080*)sprite, 1);
    return 0;
}
