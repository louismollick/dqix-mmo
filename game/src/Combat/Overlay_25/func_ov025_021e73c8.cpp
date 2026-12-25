#include <globaldefs.h>
#include "GameState/GameState.h"

struct BattleAction_ov000_0215440c_2;
struct ActionActor_ov000_02160094;
struct Struct_ov001_0215cdf8;

extern "C" int CollectObjectIndicesBySelector_ov000_021820bc(void* battle, int action, int selector, int indices);
extern "C" struct ActionActor_ov000_02160094* GetActionActor_ov000_02160094(struct BattleAction_ov000_0215440c_2* action, int index);
extern "C" void AttachPartyMemberWeapon_ov017_021917f0(int memberIndex, int isHeld);

struct Struct_ov025_021e73c8 {
    char unknown_0_[8];
    unsigned char unknown_8_;
};

// USA: func_ov025_021e73c8
extern "C" ARM int func_ov025_021e73c8(struct Struct_ov025_021e73c8* arg0, int arg1, int arg2, void* arg3) {
    int var0[12];
    GameState* var1;
    GameObject* var2;

    if (CollectObjectIndicesBySelector_ov000_021820bc(arg3, arg1, arg0->unknown_8_, (int)&var0[0]) == 0) {
        return 1;
    }
    var1 = GameState::GetInstance();
    var2 = var1->GetGameObjectByIndex(var0[0]);
    if (var2 == NULL) {
        return 1;
    }
    ((Object3D*)((struct Struct_ov001_0215cdf8*)var2))->Detach();
    if (arg0->unknown_8_ >= 0x22 && arg0->unknown_8_ <= 0x25) {
        struct ActionActor_ov000_02160094* var3 = GetActionActor_ov000_02160094((struct BattleAction_ov000_0215440c_2*)arg1, arg0->unknown_8_ - 0x22);
        if (var3 != NULL) {
            AttachPartyMemberWeapon_ov017_021917f0(*(unsigned short*)((char*)var3 + 0x20), 1);
        }
    }
    return 1;
}
