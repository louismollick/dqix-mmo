#include <globaldefs.h>

extern "C" int func_02075df4(void* arg0, int arg1, int arg2, int arg3);

struct Struct_02075db0 {
    char unknown_0_[0x24];
    int** pFrameTextureIndices_24_;
    char unknown_28_[0x34];
    unsigned short textureCount_5c_;
    char unknown_5e_[0x2];
    int currentFrameIndex_60_;
    int animationIndex_64_;
};

// USA: DrawOBJSPRSprite_02075db0
extern "C" ARM int DrawOBJSPRSprite_02075db0(struct Struct_02075db0* sprite, int x, int y) {
    int** frameTextureIndices;
    int* animationTextureIndices;
    if (sprite->textureCount_5c_ == 0) return 0;
    frameTextureIndices = sprite->pFrameTextureIndices_24_;
    if (frameTextureIndices == NULL) return 0;
    animationTextureIndices = frameTextureIndices[sprite->animationIndex_64_];
    return func_02075df4(sprite, animationTextureIndices[sprite->currentFrameIndex_60_], x, y);
}
