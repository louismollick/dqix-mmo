#include <globaldefs.h>
#include <GameState/GameState.h>
#include <Graphics/Vector.h>
#include <NitroSDK/Graphics.h>
#include "Graphics/SPRSprite.h"

#if defined(jpn)
#define func_020c51a4 func_020c6c70
#endif

struct SPRSprite_02015ef4_2 { char unknown_0_[0x88]; };
struct SPRSprite_0201730c_2 { char unknown_0_[0x88]; };
union Struct_02096c38 {
    SPRSprite_02015ef4_2 unrotatedSprite_0_;
    SPRSprite_0201730c_2 rotatedSprite_0_;
};
struct Struct_020968d0 {
    Struct_02096c38 unknown_0_[4];
    unsigned char touchStartX_220_, touchStartY_221_, touchX_222_, touchY_223_, isTouchActive_224_;
};
struct Struct_02096c38_2 { char unknown_0_[0xae]; short targetFacing_ae_; };
extern "C" int IsTouchDragged_020968d0(Struct_020968d0*, int*);
extern "C" void func_020c51a4(int);
extern "C" void __clear(void*, int);

// USA: DrawTouchDragArrow_02096c38
extern "C" ARM void DrawTouchDragArrow_02096c38(Struct_020968d0* arrowSprites, int startX, int startY, int endX, int endY) {
    float roundedCoordinate;
    int fixedStartX, fixedStartY, fixedEndX, fixedEndY;
    int fixedCoordinate = startX << 12;
    if (startX > 0) roundedCoordinate = 0.5f + (float)fixedCoordinate;
    else roundedCoordinate = (float)fixedCoordinate - 0.5f;
    fixedStartX = (int)roundedCoordinate;
    fixedCoordinate = startY << 12;
    if (startY > 0) roundedCoordinate = 0.5f + (float)fixedCoordinate;
    else roundedCoordinate = (float)fixedCoordinate - 0.5f;
    fixedStartY = (int)roundedCoordinate;
    fixedCoordinate = endX << 12;
    if (endX > 0) roundedCoordinate = 0.5f + (float)fixedCoordinate;
    else roundedCoordinate = (float)fixedCoordinate - 0.5f;
    fixedEndX = (int)roundedCoordinate;
    fixedCoordinate = endY << 12;
    if (endY > 0) roundedCoordinate = 0.5f + (float)fixedCoordinate;
    else roundedCoordinate = (float)fixedCoordinate - 0.5f;
    fixedEndY = (int)roundedCoordinate;
    Vector3fix startPosition, endPosition;
    Matrix4x3 rotation;
    Vector3fix direction;
    int length;
    __clear(&startPosition, 12);
    startPosition.x = fixedStartX;
    startPosition.y = fixedStartY;
    __clear(&endPosition, 12);
    endPosition.x = fixedEndX;
    endPosition.y = fixedEndY;
    int isDragShort = 0;
    if (!IsTouchDragged_020968d0(arrowSprites, &length)) {
        if (!arrowSprites->isTouchActive_224_) return;
        length = 0x8000;
        isDragShort = 1;
    }
    if (isDragShort) {
        GameState* gameState = GameState::GetInstance();
        if (gameState) {
            GameObject* protagonist = gameState->GetProtagonist();
            if (protagonist) {
                int facing = ((Struct_02096c38_2*)protagonist)->targetFacing_ae_;
                int cosine = fix32cos(facing);
                direction.x = fix32sin(facing);
                direction.y = 0;
                direction.z = cosine;
                Vector3fix_Normalize(&direction, &direction);
            }
        }
    } else {
        Vector3fix_Subtract(&endPosition, &startPosition, &direction);
        Vector3fix_Normalize(&direction, &direction);
    }
    GXFIFO_MATRIX_PUSH = 0;
    GXFIFO_MATRIX_TRANSLATE = fixedStartX;
    GXFIFO_MATRIX_TRANSLATE = fixedStartY;
    GXFIFO_MATRIX_TRANSLATE = 0;
    GXFIFO_MATRIX_PUSH = 0;
    GXFIFO_MATRIX_TRANSLATE = -0x8000;
    GXFIFO_MATRIX_TRANSLATE = -0x8000;
    GXFIFO_MATRIX_TRANSLATE = 0;
    ((SPRSprite*)(&arrowSprites->unknown_0_[0].unrotatedSprite_0_))->DrawAnimatedNoRotation(1);
    GXFIFO_MATRIX_POP = 1;
    GXFIFO_MATRIX_PUSH = 0;
    short angle = fix32ReduceAngle0To2Pi(-fix32_Atan2(direction.x, direction.y));
    rotation = RotationMatrixZ(angle);
    func_020c51a4((int)&rotation);
    GXFIFO_MATRIX_PUSH = 0;
    GXFIFO_MATRIX_TRANSLATE = 0;
    GXFIFO_MATRIX_TRANSLATE = 0;
    GXFIFO_MATRIX_TRANSLATE = 0x1000;
    GXFIFO_MATRIX_PUSH = 0;
    int shaftScale = fix32_Divide(length - 0x5000, 0x8000);
    GXFIFO_MATRIX_SCALE = 0x800;
    GXFIFO_MATRIX_SCALE = shaftScale;
    GXFIFO_MATRIX_SCALE = 0x1000;
    ((SPRSprite*)(&arrowSprites->unknown_0_[1].rotatedSprite_0_))->DrawAnimatedWithRotation(1);
    GXFIFO_MATRIX_POP = 1;
    GXFIFO_MATRIX_POP = 1;
    GXFIFO_MATRIX_PUSH = 0;
    int headY = length;
    int headZ = 0x3000;
    GXFIFO_MATRIX_TRANSLATE = 0;
    GXFIFO_MATRIX_TRANSLATE = headY;
    GXFIFO_MATRIX_TRANSLATE = headZ;
    GXFIFO_MATRIX_SCALE = 0xc00;
    GXFIFO_MATRIX_SCALE = -0xc00;
    GXFIFO_MATRIX_SCALE = 0x1000;
    ((SPRSprite*)(&arrowSprites->unknown_0_[2].rotatedSprite_0_))->DrawAnimatedWithRotation(1);
    GXFIFO_MATRIX_POP = 1;
    GXFIFO_MATRIX_POP = 1;
    GXFIFO_MATRIX_PUSH = 0;
    GXFIFO_MATRIX_TRANSLATE = -0x4000;
    GXFIFO_MATRIX_TRANSLATE = -0x4000;
    GXFIFO_MATRIX_TRANSLATE = 0x2000;
    ((SPRSprite*)(&arrowSprites->unknown_0_[3].unrotatedSprite_0_))->DrawAnimatedNoRotation(1);
    GXFIFO_MATRIX_POP = 1;
    GXFIFO_MATRIX_POP = 1;
}
