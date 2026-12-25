#include <globaldefs.h>

#if defined(jpn)
enum { Enum_020ac9ac_14076 = 0x34ec };
#else
enum { Enum_020ac9ac_14076 = 0x36fc };
#endif
#include "GameState/GameState.h"

extern "C" void* GetZone3D_02012fe4(GameState* arg0);
struct Struct_0200ffd0;
extern "C" void* GetStarflight_0200ffd0(struct Struct_0200ffd0* gameState);
struct QueueNode_02015438;
extern "C" int GetQueueHeadType_02046b24(struct QueueNode_02015438** queue);
struct Queue_02046b1c;
extern "C" int GetQueueHead_02046b1c(struct Queue_02046b1c* queue);
struct GameResources;
int IsBrightnessTransitionActive(GameResources*);
extern "C" void UpdateStarflight_020ad61c(void* starflight);
extern "C" void UpdateStarflightGroundAttributes_ov017_02193dc4(void* starflight);

struct Struct_020ac9ac { char unknown_0_[Enum_020ac9ac_14076]; void* unknown_36fc_; };

// USA: func_020ac9ac
extern "C" ARM void func_020ac9ac(struct Struct_020ac9ac* arg0) {
    GameState* var0 = GameState::GetInstance();
    void* var1;
    int var2;
    void* var3 = arg0->unknown_36fc_;
    GetZone3D_02012fe4(var0);
    var1 = GetStarflight_0200ffd0((struct Struct_0200ffd0*)var0);
    var2 = GetQueueHeadType_02046b24((struct QueueNode_02015438**)var3);
    int var4 = GetQueueHead_02046b1c((struct Queue_02046b1c*)var3);
    if (var1 == NULL) return;
    if (var2 == 0xa) {
        if (*((unsigned char*)var4 + 3) != 0) return;
    }
    if (var2 == 3) {
        if (IsBrightnessTransitionActive((GameResources*)arg0) == 0) return;
    }
    UpdateStarflight_020ad61c(var1);
    UpdateStarflightGroundAttributes_ov017_02193dc4(var1);
}
