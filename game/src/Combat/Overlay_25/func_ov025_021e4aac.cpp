#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "std_library_functions.h"
#include "GameState/GameState.h"

extern "C" void* GetCurrentAllocator_ov025_021e8a54(char* bactResources);
extern "C" int ResolveCharaPackPath_ov025_021e24d0(char* path, char* outArchivePath, char* outEntryName);

struct Struct_ov025_021e4aac;
struct Struct_ov001_0215e1cc;
extern "C" int CollectObjectIndicesBySelector_ov000_021820bc(void* battle, int action, int selector, int indices);
extern "C" void ApplyGameObjectCharaFile_ov025_021e267c(int objectIndex, int fileData, int fileSize, int animCallback);
struct Struct_ov025_021e27c8;
extern "C" void RemoveBACTLoadTask_ov025_021eb084(struct Struct_ov025_021e27c8* arg0, int taskId);

extern int data_ov025_021ef988;
extern char gDataPathPrefix_ov025_021eefa0[];

struct Struct_ov025_021e4aac_2 {
    char unknown_0_[8];
    unsigned char selector_8_;
    char unknown_9_[3];
    char* pFileName_c_;
};

#if defined(jpn)
enum { Enum_ov025_021e4aac_12 = 0x4 };
#else
enum { Enum_ov025_021e4aac_12 = 0xc };
#endif

// USA: RunBACTApplyCharaFileCommand_ov025_021e4aac
extern "C" ARM int RunBACTApplyCharaFileCommand_ov025_021e4aac(struct Struct_ov025_021e4aac_2* command, int action, int arg2, void* battle) {
    GameState::GetInstance();
    int loader = (int)BackgroundLoader::GetInstance();
    GetCurrentAllocator_ov025_021e8a54(*(char**)((char*)&data_ov025_021ef988 + Enum_ov025_021e4aac_12));

    char path[0x50];
    int copyCount = 0x50;
    unsigned char* pathCursor = (unsigned char*)path;
    unsigned char* prefixCursor = (unsigned char*)gDataPathPrefix_ov025_021eefa0;
    do {
        *pathCursor = *prefixCursor;
        pathCursor++;
        prefixCursor++;
    } while (--copyCount);
    strcat(path, command->pFileName_c_);

    char archivePath[0x50];
    char entryName[0x50];
    int fileData = 0;
    int fileSize;
    int loadTaskId;
    if (ResolveCharaPackPath_ov025_021e24d0(path, archivePath, entryName)) {
        loadTaskId = ((BackgroundLoader*)((struct Struct_ov025_021e4aac*)loader))->GetLoadedFileInArchive((const char*)(archivePath), (const char*)(entryName), (void**)(&fileData), (unsigned int*)(&fileSize));
    } else {
        loadTaskId = ((BackgroundLoader*)((struct Struct_ov001_0215e1cc*)loader))->GetLoadedFileByName((const char*)(path), (void**)(&fileData), (unsigned int*)(&fileSize));
    }

    if (fileData != 0) {
        int indices[8];
        int indexCount = CollectObjectIndicesBySelector_ov000_021820bc(battle, action, command->selector_8_, (int)&indices[0]);
        if (indexCount > 0) {
            for (int i = 0; i < indexCount; i++) {
                ApplyGameObjectCharaFile_ov025_021e267c(indices[i], fileData, fileSize, 0);
            }
        }
    }

    ((BackgroundLoader*)(loader))->RemoveTask((int)(loadTaskId));
    RemoveBACTLoadTask_ov025_021eb084((struct Struct_ov025_021e27c8*)(*(char**)((char*)&data_ov025_021ef988 + Enum_ov025_021e4aac_12)), loadTaskId);
    return 1;
}
