#include <globaldefs.h>
#include "host.h"
#include "GameState/Field3b0.h"
#include "GameState/GameState.h"
#include "Resource/Brightness.h"
#include "NitroSDK/Matrix.h"
#include "Input/Input.h"
#include "Resource/GameResources.h"


#define RG(usa, jpn) (usa)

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
    char unknown_0_[0x224];
    unsigned char isTouchActive_224_;
    unsigned char isTouchHeld_225_;
};

struct Struct_02038138_4 {
    char unknown_0_[0x44];
    struct Struct_ov009_0218aa28 position_44_;
    char unknown_50_[0xbe - 0x50];
    unsigned char motion_be_;
    char unknown_bf_;
    unsigned char animationIndex_c0_;
    char unknown_c1_[RG(0x250, 0x244) - 0xc1];
    unsigned char keyDirection_250_;
    char unknown_251_;
    unsigned char isControllable_252_;
    char unknown_253_[0x255 - 0x253];
    signed char alignedKeyDirection_255_;
    short alignedFacing_256_;
};

extern "C" char* GetZone3D_02012fe4();
extern "C" struct Struct_02038138_3* GetArrowSprites_ov017_0218d268(void*);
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

extern int gDPadDirectionAngles_020e780c[8];

// USA: UpdateMovementFromInput_02038138
extern "C" ARM void UpdateMovementFromInput_02038138(struct Struct_02038138_4* partyMember) {
    char* zoneBytes;
    void* camera;
    GameResources* gameResources;
    int inputSource;
    camera = func_020100bc(GameState::GetInstance());
    gameResources = GetGameResources();
    zoneBytes = GetZone3D_02012fe4();
    inputSource = 0;

    if (g_keyManager.IsUpHeld() && g_keyManager.IsLeftHeld()) {
        partyMember->keyDirection_250_ = 0xc;
        inputSource = 1;
    } else if (g_keyManager.IsUpHeld() && g_keyManager.IsRightHeld()) {
        partyMember->keyDirection_250_ = 0xd;
        inputSource = 1;
    } else if (g_keyManager.IsDownHeld() && g_keyManager.IsLeftHeld()) {
        partyMember->keyDirection_250_ = 0xe;
        inputSource = 1;
    } else if (g_keyManager.IsDownHeld() && g_keyManager.IsRightHeld()) {
        partyMember->keyDirection_250_ = 0xf;
        inputSource = 1;
    } else if (g_keyManager.IsUpHeld()) {
        partyMember->keyDirection_250_ = 8;
        inputSource = 1;
    } else if (g_keyManager.IsDownHeld()) {
        partyMember->keyDirection_250_ = 9;
        inputSource = 1;
    } else if (g_keyManager.IsLeftHeld()) {
        partyMember->keyDirection_250_ = 0xa;
        inputSource = 1;
    } else if (g_keyManager.IsRightHeld()) {
        partyMember->keyDirection_250_ = 0xb;
        inputSource = 1;
    }

    struct Struct_02038138_3* arrowSprites = GetArrowSprites_ov017_0218d268(gameResources);
    if (g_touchInput.timeHeld_ >= 5 && arrowSprites->isTouchHeld_225_ != 0 && arrowSprites->isTouchActive_224_ != 0) {
        inputSource = 2;
        int touchX;
        int touchY;
        g_touchInput.GetTouchPoint(&touchX, &touchY);
        Vector3fix touchPosition;
        Vector3fix pressPosition;
        touchPosition.x = touchX << 12;
        touchPosition.y = touchY << 12;
        touchPosition.z = 0;
        touchX = g_touchInput.pressX_;
        touchY = g_touchInput.pressY_;
        pressPosition.x = touchX << 12;
        pressPosition.y = touchY << 12;
        pressPosition.z = 0;
        if (Vector3fix_Distance(&touchPosition, &pressPosition) < 0x8000) {
            inputSource = 0;
        }
    }

    if (partyMember->isControllable_252_ == 0 || IsMainBrightnessTransitionActive(gameResources) != 0) {
        inputSource = 0;
    }

    // A stick is already a drag. Use the pen's free facing after the usual controls check.
    bool stick = inputSource == 1 && gInput.stick;
    if (stick) inputSource = 2;
    if (inputSource == 0) {
        if (partyMember->keyDirection_250_ >= 8) {
            partyMember->keyDirection_250_ -= 8;
        }
        if (partyMember->isControllable_252_ != 0 && partyMember->motion_be_ == 1) {
            SetMotion_02033b88((struct Struct_02010604*)partyMember, 0);
        }
        partyMember->alignedKeyDirection_255_ = -1;
    } else if (inputSource == 1) {
        if (partyMember->animationIndex_c0_ == 0 || partyMember->animationIndex_c0_ == 0xa) {
            SetMotionIfDifferent_02033b68((struct Struct_02033b68*)partyMember, 1);
        } else {
            SetMotionKeepingAnimation_02033b58((struct Struct_02033b58*)partyMember, 1);
        }
        int directionAngle = gDPadDirectionAngles_020e780c[partyMember->keyDirection_250_ - 8];
        int facing = fix32ReduceAngle0To2Pi(directionAngle + GetCameraYaw_0202e7f0(camera));
        if (partyMember->alignedKeyDirection_255_ == partyMember->keyDirection_250_) {
            facing = partyMember->alignedFacing_256_;
        } else {
            struct Struct_02038138_2* facingBox = func_0201e8fc((struct Struct_0201e8fc_2*)(zoneBytes + RG(0x6c, 0x8c)), &partyMember->position_44_);
            if (facingBox) {
                if (fix32abs(fix32SignedAngleDistance(facing, facingBox->angle_18_)) < 0xc91) {
                    partyMember->alignedKeyDirection_255_ = partyMember->keyDirection_250_;
                    partyMember->alignedFacing_256_ = facingBox->angle_18_;
                } else {
                    short oppositeAngle = fix32ReduceAngle0To2Pi(facingBox->angle_18_ + 0x3244);
                    if (fix32abs(fix32SignedAngleDistance(facing, oppositeAngle)) < 0xc91) {
                        partyMember->alignedKeyDirection_255_ = partyMember->keyDirection_250_;
                        partyMember->alignedFacing_256_ = oppositeAngle;
                        facing = partyMember->alignedFacing_256_;
                    }
                }
            } else {
                partyMember->alignedKeyDirection_255_ = -1;
            }
        }
        SetFacing_02033834((struct Struct_02033834_2*)partyMember, facing);
    } else if (inputSource == 2) {
        if (partyMember->animationIndex_c0_ == 0) {
            SetMotionIfDifferent_02033b68((struct Struct_02033b68*)partyMember, 1);
        } else {
            SetMotionKeepingAnimation_02033b58((struct Struct_02033b58*)partyMember, 1);
        }
        if (stick) {
            int facing = fix32ReduceAngle0To2Pi(gInput.stick - 1 + GetCameraYaw_0202e7f0(camera));
            SetFacing_02033834((struct Struct_02033834_2*)partyMember, facing);
        } else if (arrowSprites->isTouchActive_224_ != 0) {
            SetFacing_02033834((struct Struct_02033834_2*)partyMember, func_020968c4((struct Struct_02038138*)arrowSprites));
        }
        partyMember->alignedKeyDirection_255_ = -1;
    }
}
