#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"

extern "C" void* GetScriptValueAsString_ov017_021d612c(void* value);
extern "C" int GetScriptValueAsInt_ov017_021d60f4(void* value);
extern "C" int ResolveEventObjectIndex_ov001_0215ad2c(int scriptObjectId);
extern "C" unsigned int LoadFileToScratchSpace_ov001_0215a750(const char* path, void** outFile);

extern const char gDataPathFormat_ov001_02165745[];
extern SafeAllocator* data_ov001_021658b8[8];

// USA: RunLoadObjectAnimationScriptCommand_ov001_0215bb3c
extern "C" ARM int RunLoadObjectAnimationScriptCommand_ov001_0215bb3c(char* args, int argCount) {
    char path[0x50];
    ObjectArchiveLoadInfo loadInfo;
    void* fileData;
    unsigned int fileSize;
    GameState* gameState;
    BackgroundLoader* backgroundLoader;
    SafeAllocator* allocator;
    int packageID;
    void* filename;
    int eventObjectIndex;
    int allocatorIndex;

    gameState =GameState::GetInstance();
    backgroundLoader = BackgroundLoader::GetInstance();
    filename = GetScriptValueAsString_ov017_021d612c(args);
    char* scriptObjectIdArg = args + 0x8;
    args += 0x10;
    eventObjectIndex = ResolveEventObjectIndex_ov001_0215ad2c(GetScriptValueAsInt_ov017_021d60f4(scriptObjectIdArg));

    allocatorIndex = 0;
    if (argCount >= 3) {
        allocatorIndex = GetScriptValueAsInt_ov017_021d60f4(args);
        args += 0x8;
    }
    allocator = data_ov001_021658b8[allocatorIndex];

    packageID = 3;
    if (argCount >= 4) {
        packageID = GetScriptValueAsInt_ov017_021d60f4(args);
    }

    GameObject* object = gameState->GetGameObjectByIndex(eventObjectIndex);
    if (object == NULL) return 0;

    sprintf(path, gDataPathFormat_ov001_02165745, filename);
    int isLoaderLocked = 0;
    backgroundLoader->GetLoadedFileByName(path, &fileData, &fileSize);
    if (fileData == NULL) {
        BackgroundLoader::AddLockGlobal();
        isLoaderLocked = 1;
        fileSize = LoadFileToScratchSpace_ov001_0215a750(path, &fileData);
        if (!fileSize) {
            BackgroundLoader::RemoveLockGlobal();
            return 0;
        }
    }

    AnimationPackage* animationPackage = object->obj3D_.loadedAnimationPackageList_;
    int animationType = 0;
    if (animationPackage != NULL) {
        animationType = animationPackage->animationType;
    }

    loadInfo.allocator = allocator;
    loadInfo.fileData = fileData;
    loadInfo.unk_8 = fileSize;
    loadInfo.unk_10 = 1;
    loadInfo.packageID = packageID;

    if (animationType == 0) {
        object->obj3D_.LoadFromCHRArchive(&loadInfo);
    } else if (animationType == 1) {
        object->obj3D_.LoadFromCCHROrCMOTArchive(&loadInfo, NULL);
    }

    if (isLoaderLocked) {
        BackgroundLoader::RemoveLockGlobal();
    }
    object->obj3D_.MaybeSetBCFGAnimation(0, 0);
    return 1;
}
