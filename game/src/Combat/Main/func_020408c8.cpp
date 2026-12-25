#include <globaldefs.h>
#include "World/Object3D.h"

struct Struct_0203d028_18;

struct Struct_020408c8 {
    char unknown_0_[0x1c];
    int scaleX_1c_;
    int scaleY_20_;
    int scaleZ_24_;
};
struct Struct_0203d028_19 {
    char unknown_0_[0x14];
    struct Struct_020408c8* pSprite_14_;
    void* pModelObject_18_;
    void* pGameObject_1c_;
};

// USA: SetNPCScale_020408c8
extern "C" ARM void SetNPCScale_020408c8(struct Struct_0203d028_19* npc, short x, short y, short z) {
    struct Struct_020408c8* sprite = npc->pSprite_14_;
    if (sprite != NULL) {
        sprite->scaleX_1c_ = x;
        sprite->scaleY_20_ = y;
        sprite->scaleZ_24_ = z;
        return;
    }
    if (npc->pModelObject_18_ != NULL) {
        ((Object3D*)((struct Struct_0203d028_18*)npc->pModelObject_18_))->SetScale(x, y, z);
        return;
    }
    if (npc->pGameObject_1c_ != NULL) {
        ((Object3D*)((struct Struct_0203d028_18*)npc->pGameObject_1c_))->SetScale(x, y, z);
    }
}
