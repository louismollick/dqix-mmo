#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "GameState/GameState.h"
#include "Filesystem/FileIO.h"
#include "NitroSDK/Memory.h"
#include "std_library_functions.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_020c9be0 func_020cb6ac
#endif


extern "C" void FreeTreasureMapLanguageData_020a39d8(SafeAllocator* allocator);
extern "C" void func_020c9be0(void);

#if defined(jpn)
extern const char gTreasureMapLanguageDataPath_jpn_020f1bf4[];
#else
extern const char gTreasureMapLanguageDataPath_020f1a9c[];
extern const char gTreasureMapLanguageDataFileName_020f1ab0[];
#endif

// JPN: func_020a55a0
// USA: LoadTreasureMapLanguageData_020a3844
extern "C" ARM int LoadTreasureMapLanguageData_020a3844(SafeAllocator* allocator) {
    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetGameResources();
    unsigned char* previousLanguageData = gameState->GetTreasureMapLanguageData();
    if (previousLanguageData != 0 || gameResources->pTMapLanguageOffsets != 0) {
        FreeTreasureMapLanguageData_020a39d8(allocator);
    }

    unsigned char* languageData = static_cast<unsigned char*>(allocator->Allocate(0x2000));
    gameResources->pTMapLanguageOffsets = static_cast<TreasureMapLanguageDataOffsets*>(allocator->Allocate(sizeof(TreasureMapLanguageDataOffsets)));

    unsigned int fileSize = 0;
#if defined(jpn)
    if (!LoadFileIntoMemory(gTreasureMapLanguageDataPath_jpn_020f1bf4, languageData, &fileSize))
        return 0;
#else
    BackgroundLoader::AddLockGlobal();
    void* extractedFile = ExtractFileFromGP2((const char*)(gTreasureMapLanguageDataPath_020f1a9c), (const char*)(gTreasureMapLanguageDataFileName_020f1ab0), (unsigned int*)(&fileSize));
    memcpy(languageData, extractedFile, fileSize);
    if (fileSize > 0x2000) {
        func_020c9be0();
    }
#endif

    unsigned int readOffset = 0;
    unsigned int offsetCount = 0;
    VectorizedInvertedMemcpy(languageData, &offsetCount, 4);
    readOffset += 4;

    for (unsigned int i = 0; i < offsetCount; i++) {
        unsigned char* languageOffsets = (unsigned char*)gameResources->pTMapLanguageOffsets;
        VectorizedInvertedMemcpy(languageData + readOffset, languageOffsets + i * 4, 4);
        readOffset += 4;
    }

#if !defined(jpn)
    BackgroundLoader::RemoveLockGlobal();
#endif
    gameState->SetTreasureMapLanguageDataPtr(languageData);
    return 1;
}
