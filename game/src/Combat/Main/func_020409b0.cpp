#include <globaldefs.h>

extern "C" void SetSpriteTargetPosition_0203ce14(void* sprite, int targetPosition);
extern "C" void func_02041470(void* arg0, int arg1);

struct Struct_020409b0 {
    char unknown_0_[0x14];
    void* pSprite_14_;
    void* pModelObject_18_;
};

// USA: StartNPCMoveToPosition_020409b0
extern "C" ARM void StartNPCMoveToPosition_020409b0(struct Struct_020409b0* npc, int targetPosition) {
    if (npc->pSprite_14_ != NULL) {
        SetSpriteTargetPosition_0203ce14(npc->pSprite_14_, targetPosition);
        return;
    }
    {
        void* modelObject = npc->pModelObject_18_;
        if (modelObject != NULL) {
            func_02041470(modelObject, targetPosition);
            return;
        }
        return;
    }
}
