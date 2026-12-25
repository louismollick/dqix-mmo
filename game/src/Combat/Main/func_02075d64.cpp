#include <globaldefs.h>

struct Struct_02075d64 {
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
    char unknown_28_[0x28];
    int unknown_50_;
    int animationCount_54_;
    int unknown_58_;
    short textureCount_5c_;
    char unknown_5e_;
    char unknown_5f_;
    int currentFrameIndex_60_;
    int animationIndex_64_;
    int frameStartTimestamp_68_;
    int currentFrameDuration_6c_;
};

// USA: func_02075d64
extern "C" ARM void func_02075d64(struct Struct_02075d64* arg0) {
    arg0->pPieceCharOffsets_0_ = 0;
    arg0->pPieceOAMShapeSizes_4_ = 0;
    arg0->pPieceYs_c_ = 0;
    arg0->pPieceXs_8_ = 0;
    arg0->pPieceCounts_10_ = 0;
    arg0->pFrameCounts_18_ = 0;
    arg0->pFrameNextIndices_1c_ = 0;
    arg0->pFrameDurations_20_ = 0;
    arg0->pFrameTextureIndices_24_ = 0;
    arg0->unknown_50_ = 0;
    arg0->animationCount_54_ = 0;
    arg0->textureCount_5c_ = 0;
    arg0->unknown_5f_ = 0;
    arg0->currentFrameIndex_60_ = 0;
    arg0->animationIndex_64_ = 0;
    arg0->frameStartTimestamp_68_ = 0;
    arg0->currentFrameDuration_6c_ = 0;
}
