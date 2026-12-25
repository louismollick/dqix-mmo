#pragma once

struct Struct_02075cdc {
    int pPieceCharOffsets_0_;
    int pPieceOAMShapeSizes_4_;
    int pPieceXs_8_;
    int pPieceYs_c_;
    int pPieceCounts_10_;
    int unknown_14_;
    int pFrameCounts_18_;
    int pFrameNextIndices_1c_;
    int pFrameDurations_20_;
    int pFrameTextureIndices_24_;
    int scaleX_28_;
    int scaleY_2c_;
    short rotationAngle_30_;
    short unknown_32_;
    int vramSize_34_;
    int vramStart_38_;
    int paletteIndex_3c_;
    int priority_40_;
    int affineIndex_44_;
    int objMode_48_;
    int transformFlags_4c_;
    int is256Color_50_;
    int animationCount_54_;
    int unknown_58_;
    short textureCount_5c_;
    unsigned char isSubScreen_5e_;
    unsigned char isLoaded_5f_;
    int currentFrameIndex_60_;
    int animationIndex_64_;
    int frameStartTimestamp_68_;
    int currentFrameDuration_6c_;
};

extern "C" void InitOBJSPRSprite_02075cdc(Struct_02075cdc *sprite);

extern "C" int func_02076738(Struct_02075cdc *arg0, const unsigned char *arg1, int arg2);
