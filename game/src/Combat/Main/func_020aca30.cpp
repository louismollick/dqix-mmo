#include <globaldefs.h>

#if defined(jpn)
enum { Enum_020aca30_14076 = 0x34ec };
#else
enum { Enum_020aca30_14076 = 0x36fc };
#endif
#include "GameState/GameState.h"

extern "C" void func_020ae074(void* arg0);
struct Struct_0200ffd0;
extern "C" void* GetStarflight_0200ffd0(struct Struct_0200ffd0* gameState);
struct QueueNode_02015438;
extern "C" int GetQueueHeadType_02046b24(struct QueueNode_02015438** queue);
struct Queue_02046b1c;
extern "C" int GetQueueHead_02046b1c(struct Queue_02046b1c* queue);

struct Struct_020aca30 { char unknown_0_[Enum_020aca30_14076]; void* pTaskQueue_36fc_; };

// USA: func_020aca30
extern "C" ARM void func_020aca30(struct Struct_020aca30* arg0) {
    GameState* var0 = GameState::GetInstance();
    void* var1;
    void* var2 = arg0->pTaskQueue_36fc_;
    var1 = GetStarflight_0200ffd0((struct Struct_0200ffd0*)var0);
    int var3 = GetQueueHeadType_02046b24((struct QueueNode_02015438**)var2);
    int var4 = GetQueueHead_02046b1c((struct Queue_02046b1c*)var2);
    if (var1 == NULL) return;
    if (var3 == 0xa) {
        if (*((unsigned char*)var4 + 3) != 0) return;
    }
    func_020ae074(var1);
}
