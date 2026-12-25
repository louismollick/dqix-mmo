#include <globaldefs.h>

struct Position_02028460_3 { int x_0_; int y_4_; int z_8_; };
extern "C" int Vector3fix_Distance(struct Position_02028460_3* arg0, struct Position_02028460_3* arg1);

extern "C" void __clear(void* arg0, int arg1);

struct Struct_020968d0 {
    unsigned char unknown_0_[0x220];
    unsigned char touchStartX_220_;
    unsigned char touchStartY_221_;
    unsigned char touchX_222_;
    unsigned char touchY_223_;
    unsigned char isTouchActive_224_;
};

// USA: IsTouchDragged_020968d0
extern "C" ARM int IsTouchDragged_020968d0(struct Struct_020968d0* arrowSprites, int* outDistance) {
    int startX, startY, touchX, touchY;
    int distance;
    struct Position_02028460_3 startPosition, touchPosition;
    int fixedCoordinate;
    float roundedCoordinate;

    if (arrowSprites->isTouchActive_224_ == 0) {
        return 0;
    }

    fixedCoordinate = (int)arrowSprites->touchStartX_220_ << 12;
    if (arrowSprites->touchStartX_220_ != 0) roundedCoordinate = 0.5f + (float)fixedCoordinate;
    else roundedCoordinate = (float)fixedCoordinate - 0.5f;
    startX = (int)roundedCoordinate;

    fixedCoordinate = (int)arrowSprites->touchStartY_221_ << 12;
    if (arrowSprites->touchStartY_221_ != 0) roundedCoordinate = 0.5f + (float)fixedCoordinate;
    else roundedCoordinate = (float)fixedCoordinate - 0.5f;
    startY = (int)roundedCoordinate;

    fixedCoordinate = (int)arrowSprites->touchX_222_ << 12;
    if (arrowSprites->touchX_222_ != 0) roundedCoordinate = 0.5f + (float)fixedCoordinate;
    else roundedCoordinate = (float)fixedCoordinate - 0.5f;
    touchX = (int)roundedCoordinate;

    fixedCoordinate = (int)arrowSprites->touchY_223_ << 12;
    if (arrowSprites->touchY_223_ != 0) roundedCoordinate = 0.5f + (float)fixedCoordinate;
    else roundedCoordinate = (float)fixedCoordinate - 0.5f;
    touchY = (int)roundedCoordinate;

    __clear(&startPosition, 0xc);
    startPosition.x_0_ = startX;
    startPosition.y_4_ = startY;
    __clear(&touchPosition, 0xc);
    touchPosition.x_0_ = touchX;
    touchPosition.y_4_ = touchY;

    distance = Vector3fix_Distance(&startPosition, &touchPosition);
    if (outDistance != NULL) *outDistance = distance;
    if (distance < 0x8000) return 0;
    return 1;
}
