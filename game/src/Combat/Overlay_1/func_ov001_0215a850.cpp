#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"

extern "C" void func_ov001_0215a79c(void);
extern "C" void func_ov001_0215a8dc(void);

struct Struct_ov001_02165880_2 { char unknown_0_[4]; void* pEventObjectSlots_4_; void* pCameraCommands_8_; char unknown_c_[0x1c - 0xc]; void* pActorStates_1c_; void* pActorStateCommands_20_; void* pCameraCommandPlayer_24_; };
extern struct Struct_ov001_02165880_2 data_ov001_02165880;

// USA: InitEventBuffers_ov001_0215a850
extern "C" ARM void InitEventBuffers_ov001_0215a850(SafeAllocator* allocator) {
    void* cameraCommands = allocator->Allocate(0x260);
    unsigned int cameraCommandPlayerSize = 0xa28;
    data_ov001_02165880.pCameraCommands_8_ = cameraCommands;
    void* cameraCommandPlayer = allocator->Allocate(cameraCommandPlayerSize);
    unsigned int actorStateCommandsSize = 0x700;
    data_ov001_02165880.pCameraCommandPlayer_24_ = cameraCommandPlayer;
    void* actorStateCommands = allocator->Allocate(actorStateCommandsSize);
    unsigned int actorStatesSize = 0x84c0;
    data_ov001_02165880.pActorStateCommands_20_ = actorStateCommands;
    void* actorStates = allocator->Allocate(actorStatesSize);
    unsigned int eventObjectSlotsSize = 0x200;
    data_ov001_02165880.pActorStates_1c_ = actorStates;
    void* eventObjectSlots = allocator->Allocate(eventObjectSlotsSize);
    data_ov001_02165880.pEventObjectSlots_4_ = eventObjectSlots;
    memset(eventObjectSlots, 0, 0x200);
    func_ov001_0215a79c();
    func_ov001_0215a8dc();
}
