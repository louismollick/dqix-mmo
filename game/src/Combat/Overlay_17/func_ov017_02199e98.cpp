#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

struct GlobalFlags_02038598_4;
struct QueueNode_02015438;
struct Struct_02018300_3;

extern "C" void EnablePlayerControl_020397c0(void* object);
extern "C" void* func_020d6c00(void);
extern "C" void ClearGlobalFlags_020466f4(struct GlobalFlags_02038598_4* globalFlags, unsigned int mask);
extern "C" int GetQueueHeadType_02046b24(struct QueueNode_02015438** queue);
extern "C" void DisablePlayerControl_020397cc(struct Struct_02018300_3* object, int standStill);
extern "C" void UnloadGestureMenu_ov017_02199780(void* gameResources);

#if defined(jpn)
static const int kActive=0x3e60, kList=0x4ec;
#else
static const int kActive=0x4080, kList=0x6fc;
#endif

// USA: CloseGestureMenu_ov017_02199e98
extern "C" ARM void CloseGestureMenu_ov017_02199e98(void* gameResources) {
    if (*(int*)((char*)gameResources + kActive) == 0) return;
    GameObject* currentLeader = GameState::GetInstance()->GetUnknownGameObject();
    EnablePlayerControl_020397c0(currentLeader);
    ClearGlobalFlags_020466f4((struct GlobalFlags_02038598_4*)func_020d6c00(), 0x400);
    UnloadGestureMenu_ov017_02199780(gameResources);
    struct QueueNode_02015438** queue = *(struct QueueNode_02015438***)((char*)gameResources + 0x3000 + kList);
    int queueHeadType = GetQueueHeadType_02046b24(queue);
    if (queueHeadType != 0xa && queueHeadType != 4 && queueHeadType != 3 && queueHeadType != 0x21 && queueHeadType != 0x24) return;
    DisablePlayerControl_020397cc((struct Struct_02018300_3*)currentLeader, 1);
}
