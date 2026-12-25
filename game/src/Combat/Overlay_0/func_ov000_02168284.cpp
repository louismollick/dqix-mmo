#include <globaldefs.h>

#if defined(jpn)
#define REGION_OFFSET_0 0x79de
#define REGION_OFFSET_1 0x79c6
#else
#define REGION_OFFSET_0 0x77ee
#define REGION_OFFSET_1 0x77d6
#endif

#include "Filesystem/BackgroundLoader.h"

struct Struct_ov000_02168284 { short unknown_0_; short standRunAnimationLoadTaskId_2_; short battleAnimationLoadTaskId_4_; };

// USA: RemovePartyMemberAnimationLoadTasks_ov000_02168284
extern "C" ARM void RemovePartyMemberAnimationLoadTasks_ov000_02168284(void* battleScene) {
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    int i = 0;
    while (i < ((unsigned char*)battleScene)[REGION_OFFSET_0]) {
        struct Struct_ov000_02168284* loadEntries = (struct Struct_ov000_02168284*)((unsigned char*)battleScene + REGION_OFFSET_1);
        struct Struct_ov000_02168284* loadEntry = &loadEntries[i];
        if (loadEntry->standRunAnimationLoadTaskId_2_ >= 0) backgroundLoader->RemoveTask(loadEntry->standRunAnimationLoadTaskId_2_);
        if (loadEntry->battleAnimationLoadTaskId_4_ >= 0) backgroundLoader->RemoveTask(loadEntry->battleAnimationLoadTaskId_4_);
        i++;
    }
}
