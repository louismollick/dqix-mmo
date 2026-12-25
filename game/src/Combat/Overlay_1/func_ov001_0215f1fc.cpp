#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"

extern "C" void* GetScriptValueAsString_ov017_021d612c(void* value);
struct Struct_ov001_0215e1cc;
extern "C" unsigned int LoadFileToScratchSpace_ov001_0215a750(const char* path, void** outFile);
extern "C" void func_ov001_021538c8(void);
extern "C" void InitEventScriptVM_ov001_021538d4(int scriptData, void* arg1, SafeAllocator* allocator);

extern const char gDataPathFormat_ov001_02165745[];
extern SafeAllocator* data_ov001_021658b8[8];

// USA: RunSwitchScriptFileScriptCommand_ov001_0215f1fc
extern "C" ARM int RunSwitchScriptFileScriptCommand_ov001_0215f1fc(void* args) {
    char path[0x20];
    int fileData;
    int fileSize;
    SafeAllocator* allocator;
    int isLoaderLocked;

    void* filename = GetScriptValueAsString_ov017_021d612c(args);
    if (GameState::GetInstance() == NULL) {
        return 0;
    }
    sprintf(path, gDataPathFormat_ov001_02165745, filename);
    allocator = data_ov001_021658b8[0];
    isLoaderLocked = 0;
    ((BackgroundLoader*)((Struct_ov001_0215e1cc*)(int)BackgroundLoader::GetInstance()))->GetLoadedFileByName((const char*)(path), (void**)(&fileData), (unsigned int*)(&fileSize));
    if (fileData == 0) {
        BackgroundLoader::AddLockGlobal();
        isLoaderLocked = 1;
        fileSize = LoadFileToScratchSpace_ov001_0215a750(path, (void**)&fileData);
        if (!fileSize) {
            BackgroundLoader::RemoveLockGlobal();
            return 0;
        }
    }
    void* scriptData = allocator->Allocate(fileSize);
    if (scriptData == NULL) {
        if (isLoaderLocked != 0) {
            BackgroundLoader::RemoveLockGlobal();
        }
        return 0;
    }
    memcpy(scriptData, (void*)fileData, fileSize);
    if (isLoaderLocked != 0) {
        BackgroundLoader::RemoveLockGlobal();
    }
    func_ov001_021538c8();
    InitEventScriptVM_ov001_021538d4((int)scriptData, NULL, allocator);
    return 1;
}
