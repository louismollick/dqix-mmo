#include <globaldefs.h>
extern unsigned char g_fileScratchSpace[0x30000] __attribute__((aligned(4)));
#include "Filesystem/GPC.h"
#include "Filesystem/FileIO.h"
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Resource/ActionDataTables.h"
struct Struct_02000c9c_8;
extern "C" unsigned char func_0200fb08(Struct_02000c9c_8*);
extern "C" void* InitGPCReadPair_02079a3c(void*);
extern "C" void __clear(void*, unsigned int);
#if defined(jpn)
extern "C" int func_0207a6fc(void*, Struct_02079808*);
#endif
extern char gActionDataPath_020f0dcc[], gActionDataFileName_020f0de1[], gActionDamageDataFileName_020f0df2[];
// USA: LoadActionTables_02079900
// JPN: func_0207a7c8
extern "C" ARM void LoadActionTables_02079900(ActionTables_02108e10* actionTables, SafeAllocator* allocator) {
    BackgroundLoader::AddLockGlobal();
    GPCReadPair readPair;
    unsigned int headerSize = 0;
    unsigned char* scratchSpace = g_fileScratchSpace;
    int scratchSize = 0x30000;
    InitGPCReadPair_02079a3c(&readPair);
    unsigned int decompressedLength;
    if (LoadAndDecompressGPCHeaderAndInnerFileInfo(&readPair.pGPCFile, &readPair.machine, gActionDataPath_020f0dcc, scratchSpace, &decompressedLength, scratchSize, false, 0)) {
        headerSize = decompressedLength;
        unsigned int fileSize = 0;
        unsigned int remainingSize = scratchSize - headerSize;
        unsigned char* fileData = scratchSpace + headerSize;
#if !defined(jpn)
        GameState* gameState = GameState::GetInstance();
        char fileName[0x20];
        __clear(fileName, 0x20);
        StringReplaceLanguageTag(gActionDataFileName_020f0de1, fileName, func_0200fb08((Struct_02000c9c_8*)gameState));
#else
        const char* fileName = gActionDataFileName_020f0de1;
#endif
        DecompressFileFromGPCByName(&readPair.pGPCFile, &readPair.machine, fileData, &fileSize, remainingSize, fileName);
#if defined(jpn)
        Type_02079900 entryCallback = &func_0207a6fc;
#else
        Type_02079900 entryCallback = &func_02079808;
#endif
        func_02079a58(&actionTables->actionTable_0_, allocator, fileData, entryCallback, NULL
#if !defined(jpn)
                      , NULL
#endif
        );
        DecompressFileFromGPCByName(&readPair.pGPCFile, &readPair.machine, fileData, &fileSize, remainingSize, gActionDamageDataFileName_020f0df2);
        func_02079bac(&actionTables->damageTable_18_, allocator, fileData, NULL, NULL
#if !defined(jpn)
                      , NULL
#endif
        );
    }
    BackgroundLoader::RemoveLockGlobal();
    readPair.Reset();
    ZeroDestroyGPCPointer(&readPair.pGPCFile);
}
