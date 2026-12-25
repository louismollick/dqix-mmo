#include <globaldefs.h>
#include "Graphics/OBJSpriteSet.h"


struct Struct_0208baec {
    int x_0_;
    int y_4_;
    unsigned char unknown_8_[0xc - 0x8];
    unsigned short normalizedAngle_c_;
};

struct Struct_0208baec_2 {
    unsigned char unknown_0_[0xc];
    int scaleX_c_;
    int scaleY_10_;
    int positionX_14_;
    int positionY_18_;
    unsigned short normalizedAngle_1c_;
    unsigned short unknown_1e_;
    unsigned short rotScaleDataIndex_20_;
    unsigned char destinationObjIndex_22_;
};

// USA: DrawQuestDisplayMetatile_0208baec
extern "C" ARM void DrawQuestDisplayMetatile_0208baec(int spriteSet, Struct_0208baec_2* metatile, Struct_0208baec* placement, int destinationObjIndex,
                                         float scale, int shakeOffset, unsigned char rotScaleDataIndex) {
    metatile->destinationObjIndex_22_ = (unsigned char)destinationObjIndex;
    ((OBJSpriteSet*)(spriteSet))->SetMetatileTransformFlags((OBJSpriteSet::Metatile*)((char*)metatile), 1, 1);
    metatile->rotScaleDataIndex_20_ = rotScaleDataIndex;
    int x = placement->x_0_, y = placement->y_4_;
    int shakenX = x - shakeOffset;
    int shakenY = y - shakeOffset;
    metatile->positionX_14_ = shakenX << 12;
    metatile->positionY_18_ = shakenY << 12;
    metatile->scaleX_c_ = (int)(scale * 4096.0f);
    metatile->scaleY_10_ = (int)(scale * 4096.0f);
    metatile->normalizedAngle_1c_ = placement->normalizedAngle_c_;
    ((OBJSpriteSet*)(spriteSet))->DrawMetatile((OBJSpriteSet::Metatile*)(metatile));
}
