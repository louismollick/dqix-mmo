#include <globaldefs.h>

#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include "Resource/PAC.h"

extern "C" int GetMenuArchiveLoadTaskId_ov011_021849d8(void* menu);


extern "C" void LoadMenuObjectSpriteSet_ov023_021fab48(void* object, void* menu, const void* archive, int archiveSize);

struct Struct_ov023_021faa60 {
    char unknown_0_[0x10];
    char* pFileName_10_;
    char unknown_14_[0x1c - 0x14];
    int state_1c_;
};

// USA: LoadSpriteSetMenuObjectFile_ov023_021faa60
extern "C" ARM void LoadSpriteSetMenuObjectFile_ov023_021faa60(struct Struct_ov023_021faa60* object, void* menu) {
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    int loadTaskId = GetMenuArchiveLoadTaskId_ov011_021849d8(menu);
    if (loadTaskId < 0) {
        return;
    }
    if (!loader->GetTaskStatus(loadTaskId)) {
        return;
    }
    if (loader->GetDetailedTaskStatus(loadTaskId) != BackgroundLoader::TaskStatus_Complete) {
        return;
    }

    void* archive;
    unsigned int archiveSize;
    loader->GetLoadedFileByID(loadTaskId, &archive, &archiveSize);

    const void* file;
    unsigned int fileSize;
    if (GetFileInNarc(archive, object->pFileName_10_, &file, &fileSize, 0)) {
        LoadMenuObjectSpriteSet_ov023_021fab48(object, menu, archive, archiveSize);
        object->state_1c_ = 2;
        return;
    }

    file = GetFileInPAC((void*)(archive), (const char*)(object->pFileName_10_), (unsigned int*)(&fileSize));
    if (file == NULL) {
        return;
    }

    LoadMenuObjectSpriteSet_ov023_021fab48(object, menu, archive, archiveSize);
    object->state_1c_ = 2;
}
