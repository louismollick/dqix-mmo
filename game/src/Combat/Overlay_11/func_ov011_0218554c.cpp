#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"

extern "C" int sprintf(char* arg0, const char* arg1, ...);
extern "C" void* GetCurrentMenu_ov017_021b2164(void);
extern "C" int GetMenuArchiveLoadTaskId_ov011_021849d8(void* menu);
extern "C" void SetMenuArchiveLoadTaskId_ov011_021849d0(void* menu, int taskId);

extern const char gDataPathFormat_ov011_02188b6c[];

struct ScriptValue_ov011_0218554c { int type_0_; int value_4_; };

// USA: QueueCurrentMenuArchiveLoad_ov011_0218554c
extern "C" ARM int QueueCurrentMenuArchiveLoad_ov011_0218554c(struct ScriptValue_ov011_0218554c* params) {
    int fileName = (params->type_0_ == 2) ? params->value_4_ : 0;
    if (fileName == 0) return 0;
    void* menu = GetCurrentMenu_ov017_021b2164();
    if (GetMenuArchiveLoadTaskId_ov011_021849d8(menu) >= 0) return 0;
    int loader = (int)BackgroundLoader::GetInstance();
    char path[0x50];
    sprintf(path, gDataPathFormat_ov011_02188b6c, fileName);
    int taskId = ((BackgroundLoader*)(loader))->QueueLoadFile((const char*)((int)path), (SafeAllocator*)(0));
    SetMenuArchiveLoadTaskId_ov011_021849d0(menu, taskId);
    return 1;
}
