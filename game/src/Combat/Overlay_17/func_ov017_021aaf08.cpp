#include <globaldefs.h>
#include "Combat/MenuNodeChain.h"
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "std_library_functions.h"
#include "Resource/Brightness.h"
#include "NitroSDK/Cache.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

extern "C" void* func_020d6c00(void);
extern "C" void ClearGlobalFlags_020466f4(struct GlobalFlags_02038598_4* globalFlags, unsigned int mask);
extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);
extern "C" int LoadToMainBG1CharacterData(int arg0, int arg1, unsigned int arg2);
extern "C" int LoadToMainBG2CharacterData(int arg0, int arg1, unsigned int arg2);
extern "C" void LoadToMainBG1ScreenData(void* p, int a, int b);
extern "C" int LoadToMainBG2ScreenData(int arg0, int arg1, unsigned int arg2);

extern int gMainHeap_02114e20;

// USA: ReleaseDeadPartyMenuTask_ov017_021aaf08
extern "C" ARM void ReleaseDeadPartyMenuTask_ov017_021aaf08(char* task) {
    int backgroundLoader = (int)BackgroundLoader::GetInstance();
    if (*(int*)(task + 0x50) >= 0) {
        ((BackgroundLoader*)(backgroundLoader))->RemoveTask((int)(*(int*)(task + 0x50)));
        *(int*)(task + 0x50) = -1;
    }

    if (*(void**)(task + 0x18) != 0) {
        CancelMenuLayout_0207f8bc(*(MenuLayout_0207f7f0**)(task + 0x18));
        *(void**)(task + 0x18) = 0;
    }

    int gameResources = (int)GetGameResources();
    void* globalFlags = func_020d6c00();
    ClearFlags04((GameResources*)gameResources, 0x80);
    ClearGlobalFlags_020466f4((struct GlobalFlags_02038598_4*)globalFlags, 0x200);

    SafeAllocator* allocator = (SafeAllocator*)(task + 0x24);
    void* block = allocator->GetSignedAllocator();
    allocator->Destroy();
    if (block) {
        func_02012da4((AllocatorUnion*)&gMainHeap_02114e20, block);
    }

    int characterData = *(int*)(task + 0x8);
    if (characterData != 0) {
        memset((void*)characterData, 0, 0x800);
        CleanInvalidateCacheRange((const void*)(*(void**)(task + 0x8)), 0x800);
        LoadToMainBG1CharacterData(*(int*)(task + 0x8), 0, 0x20);
        LoadToMainBG2CharacterData(*(int*)(task + 0x8), 0, 0x20);
        LoadToMainBG1ScreenData(*(void**)(task + 0x8), 0, 0x800);
        LoadToMainBG2ScreenData(*(int*)(task + 0x8), 0, 0x800);
        *(int*)(task + 0x8) = 0;
    }
    *(int*)(task + 0x64) = 0;
}
