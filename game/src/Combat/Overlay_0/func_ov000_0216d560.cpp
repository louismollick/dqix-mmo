#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/Vector.h"

struct Struct_0202ecfc;
extern "C" void DisableCameraTransform_0202ecfc(struct Struct_0202ecfc* camera);

struct Struct_0202ecc8 { unsigned int unknown_0_[12]; };
struct Struct_0202ecc8_2;
extern "C" void SetCameraTransform_0202ecc8(struct Struct_0202ecc8_2* camera, struct Struct_0202ecc8* transform);

extern "C" void func_ov000_0216d234(void* arg0, void* arg1, void* arg2);

struct Struct_ov000_0216d560 { unsigned int unknown_0_[3]; };
struct Struct_ov000_0216d560_2 { int unknown_0_, y_4_, unknown_8_; };
struct Struct_ov000_0216d560_3 { int x_0_, y_4_, z_8_; };

struct Struct_ov000_0216d560_4 {
    char unknown_0_[0x224];
    int anchorObjectIndex_224_;
};

// USA: UpdateBattleCameraFromAnchor_ov000_0216d560
extern "C" ARM void UpdateBattleCameraFromAnchor_ov000_0216d560(struct Struct_ov000_0216d560_4* camera, int objectIndex) {
    GameObject* object = GameState::GetInstance()->GetGameObjectByIndex(objectIndex);
    if (!object) {
        camera->anchorObjectIndex_224_ = -1;
        DisableCameraTransform_0202ecfc((struct Struct_0202ecfc*)camera);
    } else {
        struct Struct_ov000_0216d560 position = *(struct Struct_ov000_0216d560*)((char*)object + 0x44);
        struct Struct_ov000_0216d560_2 rotation = *(struct Struct_ov000_0216d560_2*)((char*)object + 0x50);
        struct Struct_ov000_0216d560_3 direction;
        struct Struct_0202ecc8 transform;
        direction.x_0_ = fix32sin(rotation.y_4_);
        direction.y_4_ = 0;
        direction.z_8_ = fix32cos(rotation.y_4_);
        func_ov000_0216d234(&direction, &position, &transform);
        SetCameraTransform_0202ecc8((struct Struct_0202ecc8_2*)camera, &transform);
    }
}
