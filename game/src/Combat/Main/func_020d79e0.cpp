#include <globaldefs.h>
#include "NitroSDK/OverlayId.h"
#include "Resource/GameResources.h"

struct SoundEffectManager_02108760;
struct MenuTask_0206f81c_2;
struct Queue_02046a3c_2;
struct QueueNode_02046a3c;
struct SafeAllocator;

struct AttributesMenuTask_020d79e0 {
    unsigned char unknown_0_[0x4c];
    int memberIndex_4c_;
};

extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" void ResetMenuTask_ov017_021b2174(unsigned char* node);
extern "C" void SetMenuTaskFileName_ov017_021b2ba0(MenuTask_0206f81c_2* menuTask, char* fileName);
extern "C" void SetMenuTaskSetupFunction_ov017_021b2bd0(void* menuTask, int setupFunction, int overlayId);
extern "C" void InsertAfterQueueHead_02046a3c(Queue_02046a3c_2* queue, QueueNode_02046a3c* node);
extern "C" void SetupAttributesMenu_ov004_021633ac(SafeAllocator* allocator, void* menu);
extern char gSoundEffectManager_02108760;
extern char gAttributesMenuFileName_020f233d;

// USA: OpenAttributesMenu_020d79e0
extern "C" ARM void OpenAttributesMenu_020d79e0(void* menu, int memberIndex) {
    GameResources* resources = GetGameResources();
    Queue_02046a3c_2* queue;
    AttributesMenuTask_020d79e0* menuTask = static_cast<AttributesMenuTask_020d79e0*>(resources->unknown_ptr_array_3afc[20]);
    queue = static_cast<Queue_02046a3c_2*>(resources->unknown_ptr_array_36fc[0]);
    PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 1, 0);
    ResetMenuTask_ov017_021b2174(reinterpret_cast<unsigned char*>(menuTask));
    menuTask->memberIndex_4c_ = memberIndex;
    SetMenuTaskFileName_ov017_021b2ba0((MenuTask_0206f81c_2*)menuTask, &gAttributesMenuFileName_020f233d);
    SetMenuTaskSetupFunction_ov017_021b2bd0(menuTask, (int)SetupAttributesMenu_ov004_021633ac, OVERLAY_ID(4));
    InsertAfterQueueHead_02046a3c(queue, (QueueNode_02046a3c*)menuTask);
}
