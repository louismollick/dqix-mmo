#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

struct Struct_020d8484 {
    signed char unknown_0_;
    signed char isFinished_1_;
    signed char unknown_2_;
    signed char unknown_3_;
};
struct StringList_020727d8 {
    void* unknown_0_;
    short unknown_4_;
    short unknown_6_;
};
struct Struct_020d80b0_3 {
    struct Struct_020d8484 unknown_0_;
    int unknown_4_;
    int step_8_;
    struct StringList_020727d8 stringList_c_;
    SafeAllocator allocator_14_;
};

extern "C" int GetFollowCamera_020100f8(char* gameState);
extern "C" void EnableCameraTurning_020a27ac(void* camera);
extern "C" void DestroyStringList_020727ec(struct StringList_020727d8* stringList);
extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);
extern int gMainHeap_02114e20;

// USA: EndTreasureMapTask_020d8484
extern "C" ARM void EndTreasureMapTask_020d8484(struct Struct_020d80b0_3* task) {
    EnableCameraTurning_020a27ac((void*)GetFollowCamera_020100f8((char*)GameState::GetInstance()));
    void* block = task->allocator_14_.GetSignedAllocator();
    if (block != NULL) {
        task->allocator_14_.Reset();
        task->allocator_14_.Destroy();
        DestroyStringList_020727ec(&task->stringList_c_);
        func_02012da4((AllocatorUnion*)&gMainHeap_02114e20, block);
    }
    task->unknown_0_.isFinished_1_ = 1;
}
