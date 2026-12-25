#include <globaldefs.h>
#include "Input/Input.h"

extern "C" void GetCharacterModelObject_ov023_021e6194(void* characterModel);
struct Struct_ov009_02188454 { unsigned int unknown_0_[3]; };
extern "C" void GetCharacterModelRotation_ov023_021e613c(Struct_ov009_02188454* rotation, char* model);
int fix32ReduceAngle0To2Pi(int angle);
extern "C" void SetCharacterModelFacing_ov023_021e60e0(void* characterModel, unsigned int angle);
extern "C" void SetCharacterModelRotation_ov023_021e6088(void* characterModel, Struct_ov009_02188454* rotation);
extern "C" int FindTouchedLayoutGroup_ov023_021e29d0(char* layout);

// USA: RotateEquipMenuModel_ov023_021e463c
extern "C" ARM void RotateEquipMenuModel_ov023_021e463c(void* equipMenu, unsigned int tickCount) {
#if defined(jpn)
 enum {Enum_ov023_021e463c_296=0x124, Enum_ov023_021e463c_1588=0x56c};
#else
 enum {Enum_ov023_021e463c_296=0x128, Enum_ov023_021e463c_1588=0x634};
#endif
    char* equipMenuBytes = (char*)equipMenu;
    Struct_ov009_02188454 currentRotation;
    Struct_ov009_02188454 turnedRotation;
    Struct_ov009_02188454 easeStartRotation;
    Struct_ov009_02188454 turnStartRotation;
    GetCharacterModelObject_ov023_021e6194(*(void**)(equipMenuBytes + Enum_ov023_021e463c_296));
    unsigned short flags = *(unsigned short*)(equipMenuBytes + Enum_ov023_021e463c_1588);
    if (flags & 2) {
        int isFacingFront = 0;
        GetCharacterModelRotation_ov023_021e613c(&easeStartRotation, *(char**)(equipMenuBytes + Enum_ov023_021e463c_296));
        currentRotation = easeStartRotation;
        int currentAngle = currentRotation.unknown_0_[1];
        int frontAngle = 0x1eb;
        int easingDivisor = 12;
        int angleToFront = fix32ReduceAngle0To2Pi(frontAngle - currentAngle);
        int easedAngle;
        if (angleToFront >= 0 && angleToFront < 0x3244) {
            easedAngle = currentAngle + angleToFront / easingDivisor;
            unsigned int i;
            for (i = 0; i < tickCount - 1; i++) {
                int remainingAngle = fix32ReduceAngle0To2Pi(frontAngle - easedAngle);
                easedAngle += remainingAngle / easingDivisor;
            }
        } else if (angleToFront >= 0x3244 && angleToFront < 0x6488) {
            int fullTurn = 0x6488;
            easedAngle = currentAngle - (fullTurn - angleToFront) / easingDivisor;
            unsigned int i;
            for (i = 0; i < tickCount - 1; i++) {
                int reducedAngleToFront = fix32ReduceAngle0To2Pi(frontAngle - easedAngle);
                easedAngle -= (fullTurn - reducedAngleToFront) / easingDivisor;
            }
        }
        int newAngle = fix32ReduceAngle0To2Pi(easedAngle);
        SetCharacterModelFacing_ov023_021e60e0(*(void**)(equipMenuBytes + Enum_ov023_021e463c_296), newAngle);
        int finalAngleToFront = fix32ReduceAngle0To2Pi(0x1eb - easedAngle);
        int finalDistance = finalAngleToFront < 0 ? -finalAngleToFront : finalAngleToFront;
        if (finalDistance < 0x28) {
            isFacingFront = 1;
        } else {
            int wrappedAngleToFront = 0x6488 - finalAngleToFront;
            int wrappedDistance = wrappedAngleToFront < 0 ? -wrappedAngleToFront : wrappedAngleToFront;
            if (wrappedDistance < 0x28) isFacingFront = 1;
        }
        if (isFacingFront) {
            int snappedAngle = fix32ReduceAngle0To2Pi(0x1eb);
            SetCharacterModelFacing_ov023_021e60e0(*(void**)(equipMenuBytes + Enum_ov023_021e463c_296), snappedAngle);
            *(unsigned short*)(equipMenuBytes + Enum_ov023_021e463c_1588) &= ~2;
        }
    } else if (flags & 1) {
        int isLeftTurnHeld = 0, isRightTurnHeld = 0, isTouchHandled = 0;
        if (g_touchInput.pressed_) {
            int touchedGroupId = FindTouchedLayoutGroup_ov023_021e29d0(equipMenuBytes + 0xd4);
            if (touchedGroupId == 0x22) isLeftTurnHeld = 1;
            if (touchedGroupId == 0x23) isRightTurnHeld = 1;
            isTouchHandled = 1;
        } else if (g_touchInput.isRepeatValid_ && g_touchInput.currentReading_.isHeld) {
            if (flags & 0x100) isLeftTurnHeld = 1;
            if (flags & 0x200) isRightTurnHeld = 1;
            isTouchHandled = 1;
        } else if (g_touchInput.released_) {
            isTouchHandled = 1;
        }
        if (!isTouchHandled) {
            if (g_keyManager.TestKeysHeld(0x200)) isLeftTurnHeld = 1;
            if (g_keyManager.TestKeysHeld(0x100)) isRightTurnHeld = 1;
        }
        if (isLeftTurnHeld && isRightTurnHeld) {
            *(unsigned short*)(equipMenuBytes + Enum_ov023_021e463c_1588) |= 2;
        } else if (isLeftTurnHeld || isRightTurnHeld) {
            GetCharacterModelRotation_ov023_021e613c(&turnStartRotation, *(char**)(equipMenuBytes + Enum_ov023_021e463c_296));
            turnedRotation = turnStartRotation;
            if (isLeftTurnHeld) {
                turnedRotation.unknown_0_[1] += (int)((float)tickCount * 0.08f * 4096.0f);
            }
            if (isRightTurnHeld) {
                turnedRotation.unknown_0_[1] -= (int)((float)tickCount * 0.08f * 4096.0f);
            }
            turnedRotation.unknown_0_[1] = fix32ReduceAngle0To2Pi(turnedRotation.unknown_0_[1]);
            SetCharacterModelRotation_ov023_021e6088(*(void**)(equipMenuBytes + Enum_ov023_021e463c_296), &turnedRotation);
        }
        if (isLeftTurnHeld) {
            *(unsigned short*)(equipMenuBytes + Enum_ov023_021e463c_1588) |= 0x100;
        } else {
            *(unsigned short*)(equipMenuBytes + Enum_ov023_021e463c_1588) &= ~0x100;
        }
        if (isRightTurnHeld) {
            *(unsigned short*)(equipMenuBytes + Enum_ov023_021e463c_1588) |= 0x200;
        } else {
            *(unsigned short*)(equipMenuBytes + Enum_ov023_021e463c_1588) &= ~0x200;
        }
    }
}
