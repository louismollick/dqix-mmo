#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "Resource/Brightness.h"
#include <globaldefs.h>
#include "Resource/GameResources.h"
#include "Graphics/OBJSpriteSet.h"
#include "Resource/PAC.h"
#include "Filesystem/FileIO.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_ov002_02155960_2;
struct Struct_ov002_02155960_3;
struct Struct_ov002_0215624c_25;
struct Struct_ov002_02169efc;
struct Struct_ov002_02168d54_9;
struct Struct_ov002_02169efc_2;

extern "C" char *GetMessageWindow_020421a0();
extern "C" int GetResources_0200fb8c(int *gameState);
extern "C" void *func_020d6c00();
extern "C" void SetTextWindowPalette_0205deb4(struct Struct_ov002_02155960_2 *windowManager, int windowId, int palette);
extern "C" void *func_0202ae18();
extern "C" int IsLocalWirelessOn_0202b7d8(int *wireless);
extern "C" void SetTextWindowVisible_0205def8(struct Struct_ov002_02155960_3 *windowManager, int isVisible, int windowId);
extern "C" void SetGlobalFlags_020466e4(unsigned int *globalFlags, unsigned int mask);
struct Struct_ov002_0215624c_23;
struct Struct_ov002_0215624c_24;
extern "C" void ResetSaveProgress_020a9ea4(struct Struct_ov002_02169efc *progress);
extern "C" int UpdateSaveProgress_020aad1c(void *progress, void *scratchBuffer, int saveOptions, int isQuickSave);
extern "C" void ClearGlobalFlags_020466f4(Struct_ov002_02168d54_9 *globalFlags, unsigned int mask);
extern "C" void SetGameMode_0200fb94(char *gameState, unsigned char mode);
extern "C" void StopMusic_0209c678(Struct_ov002_02169efc_2 *manager, int fadeDuration);
extern "C" void RequestGameLoopExit_ov017_0218d258(void *gameResources);

extern "C" char gQuickSavePenSpritePath_ov002_0216d384[];
extern "C" char gMusicManager_02109bf4;

static inline char *inline_ov002_02169efc(char *arg0, int arg1) {
    return *(char **) (arg0 + arg1);
}
#if defined(jpn)
#define RG(u, j) (j)
#define OBJ (menu + 0xe20)
extern "C" char gQuickSavePenSpritePath_ov002_0216d384[];
#else
#define RG(u, j) (u)
#define OBJ (menu + 0x2c8 + 0xc00)
#endif

// USA: UpdateQuickSave_ov002_02169efc
extern "C" ARM void UpdateQuickSave_ov002_02169efc(char *menu) {
    void *packFile;
    unsigned int packFileSize;
    int entrySize;
    void *entryName;
    char *var4                  = GetMessageWindow_020421a0();
    GameResources *resources       = (GameResources *) GetResources_0200fb8c((int *) GameState::GetInstance());
    void *globalFlags              = func_020d6c00();
    BackgroundLoader *loader = BackgroundLoader::GetInstance();
    int step                = *(int *) (menu + RG(0x1bc0, 0x1a88));
    if (step == 0) {
        *(short *) (menu + RG(0x1c28, 0x1af0))         = 0x125c;
        *(short *) (menu + RG(0x1c2a, 0x1af2))         = -1;
        *(int *) (menu + RG(0x1bb8, 0x1a80))           = RG(0x26, 0x29);
        *(int *) (menu + RG(0x1bbc, 0x1a84))           = RG(0x24, 0x27);
        *(unsigned char *) (menu + RG(0x1c2e, 0x1af6)) = 1;
        SetTextWindowPalette_0205deb4((struct Struct_ov002_02155960_2 *) OBJ, RG(0x15, 0x16), 1);
        SetTextWindowPalette_0205deb4((struct Struct_ov002_02155960_2 *) OBJ, RG(0x16, 0x17), 1);
        if (IsLocalWirelessOn_0202b7d8((int *) func_0202ae18())) {
            *(short *) (menu + RG(0x1c28, 0x1af0))         = 0x125f;
            *(int *) (menu + RG(0x1bbc, 0x1a84))           = RG(0x15, 0x16);
            *(unsigned char *) (menu + RG(0x1c2e, 0x1af6)) = 0;
        }
        *(int *) (menu + RG(0x1bc0, 0x1a88)) = 0;
    } else if (step == 1) {
        SetTextWindowVisible_0205def8((struct Struct_ov002_02155960_3 *) OBJ, 0, RG(0x29, 0x2c));
        *(short *) (menu + RG(0x1c28, 0x1af0))         = 0x125d;
        *(short *) (menu + RG(0x1c2a, 0x1af2))         = -1;
        *(int *) (menu + RG(0x1bb8, 0x1a80))           = RG(0x26, 0x29);
        *(int *) (menu + RG(0x1bbc, 0x1a84))           = RG(0x24, 0x27);
        *(unsigned char *) (menu + RG(0x1c2e, 0x1af6)) = 0;
        *(int *) (menu + RG(0x1bc0, 0x1a88))           = 0;
        SetGlobalFlags_020466e4((unsigned int *) globalFlags, 0x80);
        *(int *) (menu + RG(0x1bc4, 0x1a8c)) = loader->QueueLoadFile(gQuickSavePenSpritePath_ov002_0216d384, 0);
    } else if (step == 2) {
        if (loader->GetTaskStatus(*(int *) (menu + RG(0x1bc4, 0x1a8c))) == 0) {
            return;
        }
        for (unsigned char i = 0; i < 0x2c; i++) {
            ((OBJSpriteSet::Metatile*)((Struct_ov002_0215624c_23*)(*(char **) (menu + RG(0x1a64, 0x19bc)) + i * 0x28)))->Reset();
        }
        ((OBJSpriteSet::List*)((Struct_ov002_0215624c_24*)(*(void **) (menu + RG(0x1a6c, 0x19c4)))))->Reset();
        ((OBJSpriteSet*)(*(char **) (menu + RG(0x1a68, 0x19c0))))->Reset();
        var4 = *(char **) (menu + RG(0x1a68, 0x19c0));
        var4[0x50]                                      = 0;
        char *metatiles                                      = inline_ov002_02169efc(menu, RG(0x1a64, 0x19bc));
        var4                                            = inline_ov002_02169efc(menu, RG(0x1a68, 0x19c0));
        *(char **) (var4 + 0x40)                        = metatiles;
        *(short *) (var4 + 0x4c)                        = 8;
        *(int *) (*(char **) (menu + RG(0x1a68, 0x19c0)) + 0x3c) = *(int *) (menu + RG(0x1a6c, 0x19c4));
        ((SafeAllocator *) (menu + RG(0x78 + 0x800, 0x3dc + 0x400)))->Reset();
        loader->GetLoadedFileByID(*(int *) (menu + RG(0x1bc4, 0x1a8c)), &packFile, &packFileSize);
        for (int i = 0; i < 4; i++) {
            void *entry = GetFileInPACByIndex((void*)((Struct_ov002_0215624c_25 *) packFile), i, (const char**)(&entryName), (unsigned int*)(&entrySize));
            ((OBJSpriteSet*)(*(void **) (menu + RG(0x1a68, 0x19c0))))->LoadFromNitroFile((void*)(entry), entrySize, (SafeAllocator*)((SafeAllocator *) (menu + RG(0x78 + 0x800, 0x3dc + 0x400))));
        }
        loader->RemoveTask(*(int *) (menu + RG(0x1bc4, 0x1a8c)));
        *(int *) (menu + RG(0x1bc4, 0x1a8c)) = -1;
        *(int *) (menu + RG(0x1bc0, 0x1a88)) = 0x63;
    } else if (step == 0x63) {
        if (BackgroundLoader::GetInstance()->GetNumQueuedTasks() > 0) {
            return;
        }
        *(unsigned int *) (menu + RG(0x247c, 0x22ac)) |= 8;
        ResetSaveProgress_020a9ea4((struct Struct_ov002_02169efc *) (menu + RG(0x98 + 0x2400, 0x2c8 + 0x2000)));
        *(int *) (menu + RG(0x1bc0, 0x1a88)) = 0x64;
    } else if (step == 0x64) {
        *(unsigned char *) (var4 + RG(0x19af, 0x17df)) = 0;
        BackgroundLoader::AddLockGlobal();
        BackgroundLoader::FreeAllocationsGlobal();
        if (UpdateSaveProgress_020aad1c(menu + RG(0x98 + 0x2400, 0x2c8 + 0x2000), &g_fileScratchSpace, 0, 1) == 1) {
            *(unsigned char *) (menu + RG(0x1cc2, 0x1b86)) = 1;
            *(int *) (menu + RG(0x1bc0, 0x1a88))           = 0x65;
        }
        BackgroundLoader::RemoveLockGlobal();
    } else if (step == 0x65) {
        *(unsigned char *) (var4 + RG(0x19af, 0x17df))    = 0;
        *(short *) (menu + RG(0x1c28, 0x1af0))         = 0x125e;
        *(short *) (menu + RG(0x1c2a, 0x1af2))         = -1;
        *(int *) (menu + RG(0x1bb8, 0x1a80))           = RG(0x26, 0x29);
        *(int *) (menu + RG(0x1bbc, 0x1a84))           = RG(0x24, 0x27);
        *(unsigned char *) (menu + RG(0x1c2e, 0x1af6)) = 0;
        *(int *) (menu + RG(0x1bc0, 0x1a88))           = 0;
        ClearGlobalFlags_020466f4((Struct_ov002_02168d54_9 *) globalFlags, 0x80);
        *(unsigned int *) (menu + RG(0x247c, 0x22ac)) &= ~8;
        SetGameMode_0200fb94((char *) GameState::GetInstance(), 0);
    } else if (step == 3) {
        *(unsigned char *) (var4 + RG(0x19af, 0x17df)) = 0;
        StopMusic_0209c678((Struct_ov002_02169efc_2 *) &gMusicManager_02109bf4, 0x3c);
        SetBrightness(resources, -16, 0xb4);
        *(int *) (menu + RG(0x1bc0, 0x1a88)) += 1;
    } else if (step == 4) {
        *(unsigned char *) (var4 + RG(0x19af, 0x17df)) = 0;
        if (!IsBrightnessTransitionActive(resources)) {
            RequestGameLoopExit_ov017_0218d258(GetGameResources());
        }
    }
}
