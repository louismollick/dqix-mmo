#include <globaldefs.h>
#include "Graphics/OBJImage.h"

// USA: InitOBJSPRSprite_02075cdc
extern "C" ARM void InitOBJSPRSprite_02075cdc(struct Struct_02075cdc* sprite) {
    sprite->pPieceCharOffsets_0_ = 0;
    sprite->pPieceOAMShapeSizes_4_ = 0;
    sprite->pPieceYs_c_ = 0;
    sprite->pPieceXs_8_ = 0;
    sprite->pPieceCounts_10_ = 0;
    sprite->pFrameCounts_18_ = 0;
    sprite->pFrameNextIndices_1c_ = 0;
    sprite->pFrameDurations_20_ = 0;
    sprite->pFrameTextureIndices_24_ = 0;
    sprite->scaleX_28_ = sprite->scaleY_2c_ = 0x1000;
    sprite->rotationAngle_30_ = 0;
    sprite->vramSize_34_ = 0;
    sprite->vramStart_38_ = 0;
    sprite->paletteIndex_3c_ = 0;
    sprite->priority_40_ = 0;
    sprite->affineIndex_44_ = 0;
    sprite->objMode_48_ = 0;
    sprite->transformFlags_4c_ = 0;
    sprite->is256Color_50_ = 0;
    sprite->animationCount_54_ = 0;
    sprite->textureCount_5c_ = 0;
    sprite->isSubScreen_5e_ = 0;
    sprite->isLoaded_5f_ = 0;
    sprite->currentFrameIndex_60_ = 0;
    sprite->animationIndex_64_ = 0;
    sprite->frameStartTimestamp_68_ = 0;
    sprite->currentFrameDuration_6c_ = 0;
}
