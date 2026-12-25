#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"


// USA: RemoveLoadTask_02022b90
extern "C" ARM void RemoveLoadTask_02022b90(void* subScreenDisplay, int* taskId) {
    ((BackgroundLoader*)((int)BackgroundLoader::GetInstance()))->RemoveTask((int)(*taskId));
    *taskId = -1;
}
