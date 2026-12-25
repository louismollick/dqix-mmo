#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Graphics/Model3D.h"
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"

extern "C" void* GetScriptValueAsString_ov017_021d612c(void* value);
extern "C" int GetScriptValueAsInt_ov017_021d60f4(void* value);
extern "C" int ResolveEventObjectIndex_ov001_0215ad2c(int scriptObjectId);

struct Struct_ov001_0215e1cc;

extern const char gDataPathFormat_ov001_02165745[];
extern SafeAllocator* data_ov001_021658b8[8];

// USA: RunApplyModelTexturesScriptCommand_ov001_0215ef54
extern "C" ARM int RunApplyModelTexturesScriptCommand_ov001_0215ef54(char* args, int argCount) {
    void* filenameArg = args;
    args += 0x8;
    void* filename = GetScriptValueAsString_ov017_021d612c(filenameArg);
    GameState* gameState = GameState::GetInstance();
    if (gameState == 0) return 0;

    char path[0x20];
    sprintf(path, gDataPathFormat_ov001_02165745, filename);

    SafeAllocator* allocator = data_ov001_021658b8[0];
    void* textureModel = allocator->Allocate(0xac);
    if (textureModel == 0) return 0;
    ((Model3D*)((unsigned char*)textureModel))->Clear();

    int fileData;
    int fileSize;
    ((BackgroundLoader*)((Struct_ov001_0215e1cc*)(int)BackgroundLoader::GetInstance()))->GetLoadedFileByName((const char*)(path), (void**)(&fileData), (unsigned int*)(&fileSize));
    if (fileData != 0) {
        ((Model3D*)textureModel)->CopyAndProcessRawFile(&allocator->allocUnion, (void*)fileData, fileSize, Model3D::TextureStagingMode_Normal);
    } else {
        ((Model3D*)textureModel)->LoadFromFile(path, &allocator->allocUnion, Model3D::TextureStagingMode_Normal);
    }

    for (int i = 1; i < argCount; i++) {
        int scriptObjectId = GetScriptValueAsInt_ov017_021d60f4(args);
        args += 0x8;
        int eventObjectIndex = ResolveEventObjectIndex_ov001_0215ad2c(scriptObjectId);
        GameObject* object = gameState->GetGameObjectByIndex(eventObjectIndex);
        if (object != 0 && object->obj3D_.pModel_ != 0) {
            ((Model3D*)(object->obj3D_.pModel_))->ApplyTexturesFromModel((Model3D*)textureModel);
        }
    }
    return 1;
}
