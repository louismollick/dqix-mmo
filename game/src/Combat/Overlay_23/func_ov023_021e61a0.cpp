#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"


// USA: RemoveCharacterModelLoadTasks_ov023_021e61a0
extern "C" ARM void RemoveCharacterModelLoadTasks_ov023_021e61a0(void* characterModel) {
    int backgroundLoader = (int)BackgroundLoader::GetInstance();
    for (int i = 0; i < 0xc; i++) {
        if (*(short*)((char*)characterModel + (i << 1) + 0xb00 + 0xf4) > -1) {
            ((BackgroundLoader*)(backgroundLoader))->RemoveTask((int)(*(short*)((char*)characterModel + (i << 1) + 0xb00 + 0xf4)));
        }
        *(short*)((char*)characterModel + (unsigned int)(i << 1) + 0xb00 + 0xf4) = -1;
    }
}
