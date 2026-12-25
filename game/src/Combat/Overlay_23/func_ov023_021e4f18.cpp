#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "World/Object3D.h"

extern "C" void RemoveCharacterModelLoadTasks_ov023_021e61a0(void* characterModel);

// USA: DestroyCharacterModel_ov023_021e4f18
extern "C" ARM void DestroyCharacterModel_ov023_021e4f18(void* characterModel) {
    RemoveCharacterModelLoadTasks_ov023_021e61a0(characterModel);
    for (int i = 0; i < 10; i++) {
        ((Object3D*)((char*)characterModel + i * 0xac))->Initialize();
        ((SafeAllocator*)((char*)characterModel + 0x6b8 + i * 0x14))->Destroy();
    }
    ((SafeAllocator*)((char*)characterModel + 0x780))->Destroy();
}
