#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Resource/PAC.h"

extern "C" int GetMenuArchiveLoadTaskId_ov011_021849d8(void* menu);

struct Struct_020534ac_2;

struct Struct_020534ac;

extern "C" void func_ov023_021f7aac(void* arg0, void* arg1, char* arg2, unsigned int arg3);

struct Struct_ov023_021f745c {
    char unknown_0_[0x10];
    char* pFileName_10_;
};

// USA: LoadBackgroundMenuObjectFile_ov023_021f7a08
extern "C" ARM void LoadBackgroundMenuObjectFile_ov023_021f7a08(struct Struct_ov023_021f745c* object, void* menu) {
    void* loader = (void*)(int)BackgroundLoader::GetInstance();
    int loadTaskId = GetMenuArchiveLoadTaskId_ov011_021849d8(menu);
    if (loadTaskId < 0) {
        return;
    }
    if (!((BackgroundLoader*)(loader))->GetTaskStatus((int)(loadTaskId))) {
        return;
    }
    if (((BackgroundLoader*)((struct Struct_020534ac_2*)loader))->GetDetailedTaskStatus((int)(loadTaskId)) != 2) {
        return;
    }

    int archive, archiveSize;
    ((BackgroundLoader*)((struct Struct_020534ac*)loader))->GetLoadedFileByID((int)(loadTaskId), (void**)(&archive), (unsigned int*)(&archiveSize));
    if (archive == 0 || archiveSize == 0) {
        return;
    }

    unsigned int fileSize;
    char* file = (char*)(GetFileInPAC((void*)((void*)archive), (const char*)(object->pFileName_10_), (unsigned int*)(&fileSize)));
    if (file == NULL) {
        return;
    }

    func_ov023_021f7aac(object, menu, file, fileSize);
}
