#include <globaldefs.h>

#include "Combat/DistanceSort.h"
#include "GameState/GameState.h"
#include "NitroSDK/Graphics3D/RenderConfig.h"

struct Struct_02059cfc_2;
struct Struct_02059cfc_3;
extern "C" void SetObject3DPositionFromVector_02059f38(struct Struct_02059cfc_2* object, struct Struct_02059cfc_3* position);

struct Struct_0202e5d8_2;
struct Struct_0202e5d8_3;

extern "C" void _ZN8Object3D4DrawEb(void* arg0, int arg1);

struct Struct_02059f54 { int unknown_0_; int unknown_4_; int unknown_8_; };

struct Struct_02059f54_2 {
    char unknown_0_[0xcc];
    unsigned char unknown_cc_0_:1;
    unsigned char isFixedView_cc_1_:1;
    unsigned char unknown_cc_2_:1;
    unsigned char isViewRelative_cc_3_:1;
    unsigned char unknown_cc_4_:1;
    unsigned char unknown_cc_5_:1;
    unsigned char unknown_cc_6_:1;
    unsigned char unknown_cc_7_:1;
};

// USA: DrawEffectSlot_02059f54
extern "C" ARM void DrawEffectSlot_02059f54(unsigned char* effectSlot, int objectIndex) {
    short* startDelay = (short*)(effectSlot + 0xb0);
    if (*startDelay > 0) {
        return;
    }

    GameState* gameState = GameState::GetInstance();
    if (gameState->GetGameObjectByIndex(objectIndex) == 0) {
        return;
    }

    struct Struct_02059f54 savedPosition = *(struct Struct_02059f54*)(effectSlot + 0x44);
    struct Struct_02059f54_2* slot = (struct Struct_02059f54_2*)effectSlot;

    if (slot->isViewRelative_cc_3_) {
        struct Struct_02059f54 worldPosition = *(struct Struct_02059f54*)(effectSlot + 0x44);
        void* inverseViewMatrix = (void*)Nitro3DRenderConfig::GetInverseViewMatrix();
        Mat4x3_ApplyToVector((const Vector3fix*)((struct Struct_0202e5d8_2*)&worldPosition), (const Matrix4x3*)((struct Struct_0202e5d8_3*)inverseViewMatrix), (Vector3fix*)((struct Struct_0202e5d8_2*)&worldPosition));
        SetObject3DPositionFromVector_02059f38((struct Struct_02059cfc_2*)effectSlot, (struct Struct_02059cfc_3*)&worldPosition);
    }

    if (*(int*)(effectSlot + 0xac) == 0) {
        _ZN8Object3D4DrawEb(effectSlot, slot->unknown_cc_2_);
    } else {
        DrawEffectParticles_0205578c((int*)effectSlot);
    }

    if (slot->isViewRelative_cc_3_) {
        SetObject3DPositionFromVector_02059f38((struct Struct_02059cfc_2*)effectSlot, (struct Struct_02059cfc_3*)&savedPosition);
    }
}
