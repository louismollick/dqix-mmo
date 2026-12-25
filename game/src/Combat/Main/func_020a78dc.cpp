#include <globaldefs.h>
#include "GameState/Field3b0.h"
#include "GameState/GameState.h"
#include "Input/Input.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

struct Struct_ov009_0218aa28 { int unknown_0_; int unknown_4_; int unknown_8_; };
struct Struct_02010604;
struct Struct_02033b68;
struct Struct_02033b58;
struct Struct_02033834_2;
struct Struct_0201e8fc_2;
struct Struct_02038138;

struct Struct_02038138_2 {
    char unknown_0_[0x18];
    short angle_18_;
};

struct Struct_02038138_3 {
    char unknown_0_[0x220];
    unsigned char touchStartX_220_;
    unsigned char touchStartY_221_;
    unsigned char touchX_222_;
    unsigned char touchY_223_;
    unsigned char isTouchActive_224_;
};

struct Struct_020a78dc {
    char unknown_0_[0x44];
    struct Struct_ov009_0218aa28 position_44_;
    char unknown_50_[0xbe - 0x50];
    unsigned char motion_be_;
    char unknown_bf_;
    unsigned char animationIndex_c0_;
    char unknown_c1_[0x134 - 0xc1];
    int inputSource_134_;
    char unknown_138_[0x154 - 0x138];
    unsigned char isControllable_154_;
    char unknown_155_[0x158 - 0x155];
    unsigned char keyDirection_158_;
    char unknown_159_[0x15d - 0x159];
    signed char alignedKeyDirection_15d_;
    short alignedFacing_15e_;
};

struct Struct_020e90a8 { int angles_0_[8]; };

extern "C" char* GetZone3D_02012fe4();
extern "C" struct Struct_02038138_3* GetArrowSprites_ov017_0218d268(void*);
extern "C" int IsQueueEmpty_02046b08(void** queue);
extern "C" void SetMotion_02033b88(struct Struct_02010604*, int);
extern "C" void SetMotionIfDifferent_02033b68(struct Struct_02033b68*, int);
extern "C" void SetMotionKeepingAnimation_02033b58(struct Struct_02033b58*, unsigned char);
extern "C" int GetCameraYaw_0202e7f0(void*);
int fix32ReduceAngle0To2Pi(int);
extern "C" struct Struct_02038138_2* func_0201e8fc(struct Struct_0201e8fc_2*, struct Struct_ov009_0218aa28*);
int fix32SignedAngleDistance(int, int);
int fix32abs(int);
extern "C" void SetFacing_02033834(struct Struct_02033834_2*, int);
extern "C" short func_020968c4(struct Struct_02038138*);

extern struct Struct_020e90a8 gDPadHeadingTable_020e90a8;

// USA: UpdateShipMovementFromInput_020a78dc
extern "C" ARM void UpdateShipMovementFromInput_020a78dc(struct Struct_020a78dc* ship) {
    char* zoneBytes;
    void* camera;
    char* gameResources;
    struct Struct_02038138_3* arrowSprites;
    void** queue;

    camera = func_020100bc(GameState::GetInstance());
    gameResources = (char*)GetGameResources();
#if defined(jpn)
    enum { Enum_020a78dc_14076 = 0x34ec, Enum_020a78dc_108 = 0x8c };
#else
    enum { Enum_020a78dc_14076 = 0x36fc, Enum_020a78dc_108 = 0x6c };
#endif
    queue = *(void***)(gameResources + Enum_020a78dc_14076);
    zoneBytes = GetZone3D_02012fe4();
    arrowSprites = GetArrowSprites_ov017_0218d268(gameResources);
    struct Struct_020e90a8 directionAngles = gDPadHeadingTable_020e90a8;

    ship->inputSource_134_ = 0;
    if (g_keyManager.IsUpHeld() && g_keyManager.IsLeftHeld()) {
        ship->inputSource_134_ = 1;
        ship->keyDirection_158_ = 0xc;
    } else if (g_keyManager.IsUpHeld() && g_keyManager.IsRightHeld()) {
        ship->inputSource_134_ = 1;
        ship->keyDirection_158_ = 0xd;
    } else if (g_keyManager.IsDownHeld() && g_keyManager.IsLeftHeld()) {
        ship->inputSource_134_ = 1;
        ship->keyDirection_158_ = 0xe;
    } else if (g_keyManager.IsDownHeld() && g_keyManager.IsRightHeld()) {
        ship->inputSource_134_ = 1;
        ship->keyDirection_158_ = 0xf;
    } else if (g_keyManager.IsUpHeld()) {
        ship->inputSource_134_ = 1;
        ship->keyDirection_158_ = 8;
    } else if (g_keyManager.IsDownHeld()) {
        ship->inputSource_134_ = 1;
        ship->keyDirection_158_ = 9;
    } else if (g_keyManager.IsLeftHeld()) {
        ship->inputSource_134_ = 1;
        ship->keyDirection_158_ = 0xa;
    } else if (g_keyManager.IsRightHeld()) {
        ship->inputSource_134_ = 1;
        ship->keyDirection_158_ = 0xb;
    }

    if (g_touchInput.timeHeld_ >= 5) {
        ship->inputSource_134_ = 2;
        struct Struct_ov009_0218aa28 touchStartPosition;
        struct Struct_ov009_0218aa28 touchPosition;
        int touchX = arrowSprites->touchX_222_;
        int touchStartX = arrowSprites->touchStartX_220_;
        int touchY = arrowSprites->touchY_223_;
        int touchStartY = arrowSprites->touchStartY_221_;
        int touchYFix32 = touchY << 12;
        touchPosition.unknown_0_ = touchX << 12;
        touchPosition.unknown_4_ = touchYFix32;
        touchPosition.unknown_8_ = 0;
        touchStartPosition.unknown_0_ = touchStartX << 12;
        touchStartPosition.unknown_4_ = touchStartY << 12;
        touchStartPosition.unknown_8_ = 0;
        Vector3fix_Subtract((Vector3fix*)&touchPosition, (Vector3fix*)&touchStartPosition, (Vector3fix*)&touchPosition);
        if (Vector3fix_Length((Vector3fix*)&touchPosition) < 0x8000) {
            ship->inputSource_134_ = 0;
        }
    }

    if (ship->isControllable_154_ == 0 || IsQueueEmpty_02046b08(queue) == 0) {
        ship->inputSource_134_ = 0;
    }

    if (ship->inputSource_134_ == 0) {
        if (ship->keyDirection_158_ >= 8) {
            ship->keyDirection_158_ -= 8;
        }
        if (ship->motion_be_ != 0) {
            SetMotion_02033b88((struct Struct_02010604*)ship, 0);
        }
        ship->alignedKeyDirection_15d_ = -1;
    } else if (ship->inputSource_134_ == 1) {
        if (ship->animationIndex_c0_ == 0 || ship->animationIndex_c0_ == 0xa) {
            SetMotionIfDifferent_02033b68((struct Struct_02033b68*)ship, 1);
        } else {
            SetMotionKeepingAnimation_02033b58((struct Struct_02033b58*)ship, 1);
        }
        int directionAngle = directionAngles.angles_0_[ship->keyDirection_158_ - 8];
        int facing = fix32ReduceAngle0To2Pi(directionAngle + GetCameraYaw_0202e7f0(camera));
        if (ship->alignedKeyDirection_15d_ == ship->keyDirection_158_) {
            facing = ship->alignedFacing_15e_;
        } else {
            struct Struct_ov009_0218aa28 position = ship->position_44_;
            struct Struct_02038138_2* facingBox = func_0201e8fc((struct Struct_0201e8fc_2*)(zoneBytes + Enum_020a78dc_108), &position);
            if (facingBox) {
                if (fix32abs(fix32SignedAngleDistance(facing, facingBox->angle_18_)) < 0xc91) {
                    ship->alignedKeyDirection_15d_ = ship->keyDirection_158_;
                    ship->alignedFacing_15e_ = facingBox->angle_18_;
                } else {
                    short oppositeAngle = fix32ReduceAngle0To2Pi(facingBox->angle_18_ + 0x3244);
                    if (fix32abs(fix32SignedAngleDistance(facing, oppositeAngle)) < 0xc91) {
                        ship->alignedKeyDirection_15d_ = ship->keyDirection_158_;
                        ship->alignedFacing_15e_ = oppositeAngle;
                        facing = ship->alignedFacing_15e_;
                    }
                }
            } else {
                ship->alignedKeyDirection_15d_ = -1;
            }
        }
        SetFacing_02033834((struct Struct_02033834_2*)ship, facing);
    } else if (ship->inputSource_134_ == 2) {
        if (ship->animationIndex_c0_ == 0) {
            SetMotionIfDifferent_02033b68((struct Struct_02033b68*)ship, 1);
        } else {
            SetMotionKeepingAnimation_02033b58((struct Struct_02033b58*)ship, 1);
        }
        struct Struct_02038138_3* touchArrowSprites = GetArrowSprites_ov017_0218d268(gameResources);
        if (touchArrowSprites->isTouchActive_224_ != 0) {
            SetFacing_02033834((struct Struct_02033834_2*)ship, func_020968c4((struct Struct_02038138*)touchArrowSprites));
        }
        ship->alignedKeyDirection_15d_ = -1;
    }
}
