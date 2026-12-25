#include <globaldefs.h>
#include "NitroSDK/OverlayId.h"
#include "Resource/GameResources.h"

struct SoundEffectManager_02108760;
struct MenuTask_0206f81c_2;
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
struct SafeAllocator;

extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" void ResetMenuTask_ov017_021b2174(unsigned char* node);
extern "C" void SetMenuTaskFileName_ov017_021b2ba0(MenuTask_0206f81c_2* menuTask, char* fileName);
extern "C" void SetMenuTaskSetupFunction_ov017_021b2bd0(void* menuTask, int setupFunction, int overlayId);
extern "C" void AppendToQueue_020469b4(Queue_0201bdac_2* queue, QueueNode_0201bdac* node);
extern "C" void SetupTreasureMapMenu_ov004_02165df4(SafeAllocator* allocator, void* menu);
extern char gSoundEffectManager_02108760;
extern char gTreasureMapMenuFileName_020f2334;

// USA: OpenTreasureMapMenu_020d7978
extern "C" ARM void OpenTreasureMapMenu_020d7978() {
    PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 1, 0);
    GameResources* resources = GetGameResources();
    Queue_0201bdac_2* queue;
    unsigned char* menuTask = static_cast<unsigned char*>(resources->unknown_ptr_array_3afc[20]);
    queue = static_cast<Queue_0201bdac_2*>(resources->unknown_ptr_array_36fc[0]);
    ResetMenuTask_ov017_021b2174(menuTask);
    SetMenuTaskFileName_ov017_021b2ba0((MenuTask_0206f81c_2*)menuTask, &gTreasureMapMenuFileName_020f2334);
    SetMenuTaskSetupFunction_ov017_021b2bd0(menuTask, (int)SetupTreasureMapMenu_ov004_02165df4, OVERLAY_ID(4));
    AppendToQueue_020469b4(queue, (QueueNode_0201bdac*)menuTask);
}
