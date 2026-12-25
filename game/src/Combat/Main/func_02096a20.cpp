#include <globaldefs.h>
#include "NitroSDK/Graphics3D/RenderConfig.h"

struct Struct_ov009_0218aa28 {
    int unknown_0_;
    int unknown_4_;
    int unknown_8_;
};

extern "C" void __clear(void* arg0, int arg1);
extern "C" float _ffltu(unsigned int arg0);
extern "C" int fix32_Atan2(int arg0, int arg1);
int fix32ReduceAngle0To2Pi(int angle);
short fix32sin(int x);
short fix32cos(int x);

struct Struct_02096a20 {
    char unknown_0_[0x220];
    unsigned char touchStartX_220_;
    unsigned char touchStartY_221_;
    unsigned char touchX_222_;
    unsigned char touchY_223_;
    char unknown_224_[4];
    short directionX_228_;
    short directionY_22a_;
    short directionZ_22c_;
    short directionAngle_22e_;
};


// USA: UpdateTouchDragDirection_02096a20
extern "C" ARM void UpdateTouchDragDirection_02096a20(struct Struct_02096a20* arrowSprites) {
    struct Struct_ov009_0218aa28 dragDirection;
    struct Struct_ov009_0218aa28 cameraDirection;

    __clear(&dragDirection, 0xc);
    dragDirection.unknown_0_ = (int)(((float)arrowSprites->touchX_222_ - (float)arrowSprites->touchStartX_220_ > 0.0f)
                    ? 0.5f + 4096.0f * ((float)arrowSprites->touchX_222_ - (float)arrowSprites->touchStartX_220_)
                    : 4096.0f * ((float)arrowSprites->touchX_222_ - (float)arrowSprites->touchStartX_220_) - 0.5f);
    dragDirection.unknown_8_ = (int)(((float)arrowSprites->touchY_223_ - (float)arrowSprites->touchStartY_221_ > 0.0f)
                    ? 0.5f + 4096.0f * ((float)arrowSprites->touchY_223_ - (float)arrowSprites->touchStartY_221_)
                    : 4096.0f * ((float)arrowSprites->touchY_223_ - (float)arrowSprites->touchStartY_221_) - 0.5f);
    Vector3fix_Normalize((const Vector3i*)(&dragDirection), (Vector3i*)(&dragDirection));

    const int* viewMatrix = (const int*)&g_nitro3DRenderConfig.viewMatrix;
    __clear(&cameraDirection, 0xc);
    cameraDirection.unknown_0_ = viewMatrix[6];
    cameraDirection.unknown_8_ = viewMatrix[8];
    Vector3fix_Normalize((const Vector3i*)(&cameraDirection), (Vector3i*)(&cameraDirection));

    short dragAngle = (short)fix32ReduceAngle0To2Pi(fix32_Atan2(dragDirection.unknown_0_, dragDirection.unknown_8_));
    short cameraAngle = (short)fix32ReduceAngle0To2Pi(-fix32_Atan2(cameraDirection.unknown_0_, cameraDirection.unknown_8_));

    arrowSprites->directionAngle_22e_ = (short)fix32ReduceAngle0To2Pi(dragAngle + cameraAngle);
    arrowSprites->directionX_228_ = fix32sin(arrowSprites->directionAngle_22e_);
    arrowSprites->directionY_22a_ = 0;
    arrowSprites->directionZ_22c_ = fix32cos(arrowSprites->directionAngle_22e_);
}
