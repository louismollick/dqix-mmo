#if defined(jpn)
enum { Enum_ov017_021b2388_14080 = 0x34f0 };
#else
enum { Enum_ov017_021b2388_14080 = 0x3700 };
#endif

#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "std_library_functions.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_020c9be0 func_020cb6ac
#endif


extern "C" int GetFollowCamera_020100f8(char* gameState);
struct Struct_02018300_3;
extern "C" void DisablePlayerControl_020397cc(struct Struct_02018300_3* object, int standStill);
extern "C" void SetCameraFlags_020a28a0(unsigned char* camera, unsigned char flags);
extern "C" void DisableCameraTurning_020a27b8(unsigned char* camera);
extern "C" int IsQueueEmpty_02046b08(void** queue);
extern "C" void ReleaseFileTablesForSpace_020a0cc4(unsigned int);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern "C" void func_020c9be0(void);
struct GameResources;
void SetBrightness(GameResources*, int, int);
struct Struct_0214e34c;
extern "C" struct Struct_0214e34c* GetTimedMessageQueue_020d7a50();
struct TimedMessageQueue_020d7aa0_2;
extern "C" void ClearTimedMessageQueue_020d7aa0(struct TimedMessageQueue_020d7aa0_2* queue);

extern int gMainHeap_02114e20;
extern char gMenuPathFormat_ov017_021d7a28;

struct Struct_ov017_021b2388 {
    unsigned int unknown_0_0_ : 4;
    unsigned int isFadeOutSkipped_0_4_ : 1;
    unsigned int unknown_0_5_ : 27;
};

struct Struct_ov017_021b2388_2 {
    char unknown_0_[0x8];
    int state_8_;
    int loadTaskId_c_;
    SafeAllocator allocator_10_;
    char fileName_24_[0x14];
    struct Struct_ov017_021b2388 flags_38_;
    char unknown_3c_[0x2];
    unsigned char isCameraFlagKept_3e_;
    unsigned int savedFlags_40_;
    void* pCamera_44_;
};

// USA: StartMenuTaskLoad_ov017_021b2388
extern "C" ARM int StartMenuTaskLoad_ov017_021b2388(struct Struct_ov017_021b2388_2* menuTask) {
    GameState* gameState = (GameState*)GameState::GetInstance();
    int gameResources = ((int)GetGameResources());
    unsigned char* camera;
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    camera = (unsigned char*)GetFollowCamera_020100f8((char*)gameState);
    int loader = (int)BackgroundLoader::GetInstance();
    void** modelLoadQueue = *(void***)((char*)gameResources + Enum_ov017_021b2388_14080);
    unsigned int savedFlags = GetFlags04((GameResources*)gameResources);
    menuTask->savedFlags_40_ = savedFlags;

    if (currentLeader) {
        DisablePlayerControl_020397cc((struct Struct_02018300_3*)currentLeader, 1);
    }

    if (camera) {
        menuTask->isCameraFlagKept_3e_ = (camera[0x244] & 2) != 0;
        SetCameraFlags_020a28a0(camera, 2);
        DisableCameraTurning_020a27b8(camera);
        menuTask->pCamera_44_ = camera;
    }

    if (!IsQueueEmpty_02046b08(modelLoadQueue)) {
        return menuTask->state_8_;
    }

    SetFlags00((GameResources*)gameResources, 0x10);
    ReleaseFileTablesForSpace_020a0cc4(0x2f800);
    void* bufferStart = AllocateRoundedSize_02012d88((AllocatorUnion*)&gMainHeap_02114e20, 0x2f800);
    if (!bufferStart) {
        func_020c9be0();
    }
    menuTask->allocator_10_.CreateTypeA(bufferStart, 0x2f800);

    char menuPath[0x50];
    sprintf(menuPath, &gMenuPathFormat_ov017_021d7a28, menuTask->fileName_24_);
    menuTask->loadTaskId_c_ = ((BackgroundLoader*)(loader))->QueueLoadFile((const char*)((int)menuPath), (SafeAllocator*)((int)&menuTask->allocator_10_));

    if (!menuTask->flags_38_.isFadeOutSkipped_0_4_) {
        SetBrightness((GameResources*)gameResources, -16, 30);
    }

    ClearTimedMessageQueue_020d7aa0((struct TimedMessageQueue_020d7aa0_2*)GetTimedMessageQueue_020d7a50());
    return 1;
}
