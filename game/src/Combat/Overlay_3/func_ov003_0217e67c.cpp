#if defined(jpn)
#define R(j,u) (j)
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

extern "C" void DestroyCompanionCreation_ov009_02184848(int menu);
extern "C" void PopSubOverlay_020a1f4c(int isPreviousReloaded);

// USA: CloseCompanionCreation_ov003_0217e67c
extern "C" ARM void CloseCompanionCreation_ov003_0217e67c(char* task) {
    int companionCreationMenu = *(int*)(task + 0x1c);
    if (companionCreationMenu != 0) {
        DestroyCompanionCreation_ov009_02184848(companionCreationMenu);
        *(int*)(task + 0x1c) = 0;
        PopSubOverlay_020a1f4c(1);
    }
    ((SafeAllocator*)(task + 8))->Destroy();
}
