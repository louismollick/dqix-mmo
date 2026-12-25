#include <globaldefs.h>

#if defined(jpn)
enum { Enum_020a66a4_14076 = 0x34ec, Enum_020a66a4_1816 = 0x508 };
#else
enum { Enum_020a66a4_14076 = 0x36fc, Enum_020a66a4_1816 = 0x718 };
#endif
#include "GameState/GameState.h"

struct Struct_0200ffc0;
extern "C" void* GetShip_0200ffc0(struct Struct_0200ffc0* gameState);
struct QueueNode_02015438;
extern "C" int GetQueueHeadType_02046b24(struct QueueNode_02015438** queue);
struct Queue_02046b1c;
extern "C" int GetQueueHead_02046b1c(struct Queue_02046b1c* queue);
struct Struct_020a66a4;
extern "C" void func_020a7eb8(struct Struct_020a66a4* arg0);
extern "C" int IsBattleSceneRunning_ov017_021b8b54(void* battleManager);
extern "C" void* GetEffectManager_02057924(void* arg0);
extern "C" void DrawAttachedEffects_02057ab8(void* effectManager, int objectIndex);

struct Struct_020a66a4_2 {
    char unknown_0_[Enum_020a66a4_14076];
    void* pTaskQueue_36fc_;
};

struct Struct_020a66a4_3 {
    char unknown_0_[Enum_020a66a4_1816];
    void* unknown_718_;
};

// USA: func_020a66a4
extern "C" ARM void func_020a66a4(struct Struct_020a66a4_2* arg0) {
    void* var0;
    void* var1;
    int var2;
    void* var3;
    void* var4;
    GameState* var5 = GameState::GetInstance();
    var1 = arg0->pTaskQueue_36fc_;
    var0 = GetShip_0200ffc0((struct Struct_0200ffc0*)var5);
    var2 = GetQueueHeadType_02046b24((struct QueueNode_02015438**)var1);
    GetQueueHead_02046b1c((struct Queue_02046b1c*)var1);
    struct Struct_020a66a4_3* var6 = (struct Struct_020a66a4_3*)((char*)arg0 + 0x3000);
    var4 = var6->unknown_718_;
    var3 = GetEffectManager_02057924(var6);
    if (var0 == NULL) return;
    if (var2 == 0xa && *((unsigned char*)var4 + 3) != 0) {
        if (IsBattleSceneRunning_ov017_021b8b54(var4)) return;
    }
    func_020a7eb8((struct Struct_020a66a4*)var0);
    DrawAttachedEffects_02057ab8(var3, 0xc9);
}
