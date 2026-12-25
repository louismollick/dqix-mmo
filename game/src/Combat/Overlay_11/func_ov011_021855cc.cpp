#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"

extern "C" void* GetCurrentMenu_ov017_021b2164(void);
extern "C" int GetMenuArchiveLoadTaskId_ov011_021849d8(void* menu);
extern "C" void SetMenuArchiveLoadTaskId_ov011_021849d0(void* menu, int taskId);

// USA: CancelCurrentMenuArchiveLoad_ov011_021855cc
extern "C" ARM int CancelCurrentMenuArchiveLoad_ov011_021855cc(void) {
    void* menu = GetCurrentMenu_ov017_021b2164();
    int taskId = GetMenuArchiveLoadTaskId_ov011_021849d8(menu);
    int loader = (int)BackgroundLoader::GetInstance();
    ((BackgroundLoader*)(loader))->RemoveTask((int)(taskId));
    SetMenuArchiveLoadTaskId_ov011_021849d0(menu, -1);
    return 1;
}
