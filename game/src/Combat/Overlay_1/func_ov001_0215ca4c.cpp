#include <globaldefs.h>
#include <GameState/GameState.h>
#include <Filesystem/BackgroundLoader.h>
#include <Filesystem/GPC.h>
extern unsigned char g_fileScratchSpace[0x30000] __attribute__((aligned(4)));
#include <Filesystem/FileIO.h>
#include <std_library_functions.h>

struct Struct_ov001_0215b72c { char unknown_0_[8]; };
extern "C" const char* GetScriptValueAsString_ov017_021d612c(Struct_ov001_0215b72c*);
extern "C" int GetScriptValueAsInt_ov017_021d60f4(Struct_ov001_0215b72c*);
extern "C" int ResolveEventObjectIndex_ov001_0215ad2c(int);
extern "C" void SetGameObjectByIndex_0200fd38(GameState*, int, GameObject*);
extern SafeAllocator* data_ov001_021658b8[];
extern const char gEnemyModelArchivePath_ov001_0216572d[];
extern const char gCCHRExtension_ov001_0216576f[];

// USA: RunLoadMonsterModelScriptCommand_ov001_0215ca4c
extern "C" ARM int RunLoadMonsterModelScriptCommand_ov001_0215ca4c(Struct_ov001_0215b72c* args, int argCount) {
    GameState* gameState = GameState::GetInstance();
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    const char* filename = GetScriptValueAsString_ov017_021d612c(args++);
    int eventObjectIndex = ResolveEventObjectIndex_ov001_0215ad2c(GetScriptValueAsInt_ov017_021d60f4(args++));
    int objectIndex = eventObjectIndex;
    int allocatorIndex = 0;
    if (argCount >= 3) allocatorIndex = GetScriptValueAsInt_ov017_021d60f4(args);
    SafeAllocator* allocator = data_ov001_021658b8[allocatorIndex];
    if (eventObjectIndex >= 0xa0 && eventObjectIndex < 0xbf) objectIndex = eventObjectIndex;
    char innerFile[32];
    const char* lastSlash = strrchr(filename, '/');
    strcpy(innerFile, lastSlash ? lastSlash + 1 : filename);
    void* narcBuffer;
    unsigned int narcBufferSize;
    int isLoaderLocked = 0;
    backgroundLoader->GetLoadedFileInArchive(gEnemyModelArchivePath_ov001_0216572d, innerFile, &narcBuffer, &narcBufferSize);
    if (!narcBuffer) {
        BackgroundLoader::AddLockGlobal();
        BackgroundLoader::FreeAllocationsGlobal();
        isLoaderLocked = 1;
        GPCReadPair gpcReadPair;
        GPCReadPair* pair = &gpcReadPair;
        ZeroInitGPCPointer(&pair->pGPCFile);
        pair->ZeroInitializeMachine();
        unsigned int headerDecompressedLength;
        int result;
        if (!LoadAndDecompressGPCHeaderAndInnerFileInfo(&pair->pGPCFile, &gpcReadPair.machine, gEnemyModelArchivePath_ov001_0216572d, g_fileScratchSpace, &headerDecompressedLength, 0x30000, false, 0)) {
            BackgroundLoader::RemoveLockGlobal();
            result = 0;
            pair->Reset();
            ZeroDestroyGPCPointer(&pair->pGPCFile);
            return result;
        }
        void* outputBuffer = g_fileScratchSpace + headerDecompressedLength;
        unsigned int decompressedLength;
        if (!DecompressFileFromGPCByName(&gpcReadPair.pGPCFile, &gpcReadPair.machine, outputBuffer, &decompressedLength, 0x30000 - headerDecompressedLength, filename)) {
            gpcReadPair.Reset();
            BackgroundLoader::RemoveLockGlobal();
            result = 0;
            gpcReadPair.Reset();
            ZeroDestroyGPCPointer(&gpcReadPair.pGPCFile);
            return result;
        }
        narcBuffer = outputBuffer;
        gpcReadPair.Reset();
        gpcReadPair.Reset();
        ZeroDestroyGPCPointer(&gpcReadPair.pGPCFile);
    }
    unsigned int fileSize;
    const void* fileData;
    if (!FindFilesInNarcBySubstring(narcBuffer, gCCHRExtension_ov001_0216576f, &fileData, &fileSize, 1)) {
        if (isLoaderLocked) BackgroundLoader::RemoveLockGlobal();
        return 0;
    }
    unsigned int decompressedSize;
    void* cchrData = DecompressLZ77FileIntoAllocatedSpace(&(*allocator), fileData, &decompressedSize);
    Object3D* monsterObject = (Object3D*)allocator->Allocate(sizeof(Object3D));
    monsterObject->Initialize();
    ObjectArchiveLoadInfo loadInfo;
    loadInfo.unk_8 = decompressedSize;
    loadInfo.allocator = allocator;
    loadInfo.fileData = cchrData;
    loadInfo.unk_0 = 0;
    loadInfo.unk_14 = 0;
    loadInfo.unk_18 = 0;
    loadInfo.packageID = 0;
    loadInfo.unk_10 = 0;
    monsterObject->LoadFromCCHROrCMOTArchive(&loadInfo, 0);
    if (isLoaderLocked) BackgroundLoader::RemoveLockGlobal();
    SetGameObjectByIndex_0200fd38(gameState, objectIndex, (GameObject*)monsterObject);
    monsterObject->SetScale(266, 266, 266);
    monsterObject->MaybeSetBCFGAnimation(0, 0);
    return 1;
}
