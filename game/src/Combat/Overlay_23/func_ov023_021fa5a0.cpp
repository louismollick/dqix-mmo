#include <globaldefs.h>

#include "Filesystem/BackgroundLoader.h"
#include "Resource/PAC.h"

extern "C" int GetMenuArchiveLoadTaskId_ov011_021849d8(void* menu);

extern "C" void LoadMenuObjectStringList_ov023_021fa644(void* object, void* menu, char* file, int fileSize);

struct Struct_ov023_021fa5a0 {
    char unknown_0_[0x10];
    char* pFileName_10_;
};

// USA: LoadStringListMenuObjectFile_ov023_021fa5a0
extern "C" ARM void LoadStringListMenuObjectFile_ov023_021fa5a0(struct Struct_ov023_021fa5a0* object, void* menu) {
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
    if (archive == NULL || archiveSize == 0) {
        return;
    }

    unsigned int fileSize;
    char* file = (char*)(GetFileInPAC((void*)(archive), (const char*)(object->pFileName_10_), (unsigned int*)(&fileSize)));
    if (file == NULL) {
        return;
    }

    LoadMenuObjectStringList_ov023_021fa644(object, menu, file, fileSize);
}
