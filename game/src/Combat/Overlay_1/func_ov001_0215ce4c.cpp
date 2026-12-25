#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "World/Object3D.h"
#include "std_library_functions.h"
#include "NitroSDK/Graphics3D/Graphics3D.h"
void Nitro3D_SetModelPolygonID(Nitro3DModel* model, int id);

extern "C" int GetScriptValueAsInt_ov017_021d60f4(void* value);
extern "C" int ResolveEventObjectIndex_ov001_0215ad2c(int scriptObjectId);
extern "C" unsigned int LoadFileToScratchSpace_ov001_0215a750(const char* path, void** outFile);
extern "C" void SetGameObjectByIndex_0200fd38(GameState* gameState, int index, GameObject* object);

extern SafeAllocator* data_ov001_021658b8[8];
extern const char data_ov001_02165775[];

// USA: RunLoadHiddenEffectModelScriptCommand_ov001_0215ce4c
extern "C" ARM int RunLoadHiddenEffectModelScriptCommand_ov001_0215ce4c(char* args, int argCount) {
    char path[0x50];
    ObjectArchiveLoadInfo loadInfo;
    void* fileData;
    unsigned int fileSize;
    int allocatorIndex;
    GameState* gameState;
    BackgroundLoader* backgroundLoader;
    SafeAllocator* allocator;
    int isLoaderLocked;
    Object3D* effectObject;
    int eventObjectIndex;

    gameState = GameState::GetInstance();
    backgroundLoader = BackgroundLoader::GetInstance();
    eventObjectIndex = ResolveEventObjectIndex_ov001_0215ad2c(GetScriptValueAsInt_ov017_021d60f4(args));
    allocatorIndex = 0;
    if (argCount >= 2) {
        allocatorIndex = GetScriptValueAsInt_ov017_021d60f4(args + 8);
    }
    allocator = data_ov001_021658b8[allocatorIndex];
    sprintf(path, data_ov001_02165775);

    isLoaderLocked = 0;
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

    effectObject = (Object3D*)allocator->Allocate(0xac);
    effectObject->Initialize();
    loadInfo.allocator = allocator;
    loadInfo.fileData = fileData;
    loadInfo.unk_8 = fileSize;
    loadInfo.unk_10 = 1;
    effectObject->LoadFromCHRArchive(&loadInfo);
    if (isLoaderLocked != 0) {
        BackgroundLoader::RemoveLockGlobal();
    }
    Nitro3D_SetModelPolygonID((Nitro3DModel*)(effectObject->pModel_->rawInternalModel_), 0x3d);
    effectObject->position_.x = 0;
    effectObject->position_.y = -0xa000;
    effectObject->position_.z = 0x1000;
    effectObject->MaybeSetBCFGAnimation(0, 0);
    effectObject->MakeHidden();
    SetGameObjectByIndex_0200fd38(gameState, eventObjectIndex, (GameObject*)effectObject);
    return 1;
}
