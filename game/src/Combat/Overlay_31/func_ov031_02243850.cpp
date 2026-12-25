#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "NitroSDK/Interrupts.h"
#include "Resource/GameResources.h"
#include "Filesystem/FileIO.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define data_ov031_0224c920 data_ov031_0224d520
#endif

#define REG_IME (*(volatile unsigned short*)0x04000208)
struct Struct_02018300_3;
extern SafeAllocator data_ov031_02291e3c;
extern char gAccessPointInfoPath_ov031_0224c90c[];
extern char data_ov031_0224c920[];
extern "C" void* func_0202ae18();
extern "C" int IsLocalWirelessOn_0202b7d8(int*);
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3*, int);
extern "C" unsigned int* func_020d6c00();
extern "C" void SetGlobalFlags_020466e4(unsigned int*, unsigned int);
void MarkContextStackTopUnknownSubspace(ProcessorContext*, unsigned int);

enum Enum_ov031_02243850 {
#if defined(jpn)
    Enum_ov031_02243850_183616 = 0x2d740,
#else
    Enum_ov031_02243850_183616 = 0x2cd40,
#endif
    Enum_ov031_02243850_179200 = 0x2bc00
};

// USA: OpenWirelessSession_ov031_02243850
extern "C" ARM int OpenWirelessSession_ov031_02243850(void* wirelessSession) {
    GameState* gameState = GameState::GetInstance();
    int* wireless = (int*)func_0202ae18();
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    int nextState = 1;
    if (IsLocalWirelessOn_0202b7d8(wireless)) return -1;
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    if (currentLeader) DisablePlayerControl_020397cc((Struct_02018300_3*)currentLeader, 1);
    Enum_ov031_02243850 blockSize = Enum_ov031_02243850_183616;
    SafeAllocator* parentAllocator = *(SafeAllocator**)((char*)wirelessSession + 0x28);
    if (!parentAllocator) return -1;
    void* sessionBlock = parentAllocator->Allocate(blockSize);
    if (!sessionBlock) return -1;
    SafeAllocator* sessionAllocator = (SafeAllocator*)wirelessSession;
    sessionAllocator->CreateTypeB(sessionBlock, blockSize, 4);
    sessionAllocator->Reset();
    blockSize = Enum_ov031_02243850_179200;
    void* networkBlock = sessionAllocator->Allocate(blockSize);
    if (!networkBlock) return -1;
    data_ov031_02291e3c.CreateTypeB(networkBlock, blockSize, 0x20);
    if (*(unsigned char*)((char*)wirelessSession + 0x374) & 0x20) {
        BackgroundLoader::AddLockGlobal();
        *(void**)((char*)wirelessSession + 0x388) = &g_fileScratchSpace;
        *(int*)((char*)wirelessSession + 0x39c) = backgroundLoader->QueueLoadFile(gAccessPointInfoPath_ov031_0224c90c, 0);
        *(int*)((char*)wirelessSession + 0x3a0) = backgroundLoader->QueueLoadFile(data_ov031_0224c920, 0);
        nextState = 3;
        BackgroundLoader::RemoveLockGlobal();
    } else {
        *(void**)((char*)wirelessSession + 0x4c) = sessionAllocator->Allocate(0x700);
        SetGlobalFlags_020466e4(func_020d6c00(), 0x80);
    }
#if defined(jpn)
    *(int*)((char*)GetGameResources() + 0x41e4) = 1;
#else
    *(int*)((char*)GetGameResources() + 0x4494) = 1;
#endif
    MarkContextStackTopUnknownSubspace(gContextScheduler_02111304.activeContext, 0x100);
    EnableSpecificInterrupts(0xc78);
    (void)REG_IME;
    REG_IME = 1;
    EnableIRQInterrupts();
    return nextState;
}
