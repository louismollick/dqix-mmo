#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include <globaldefs.h>
#include "NitroSDK/Cache.h"
#if defined(jpn)
#define FIELD_1ba4 0x1a6c
#define FIELD_2458 0x228c
#define FIELD_1bc4 0x1a8c
#define FIELD_38 0x20
#define FIELD_1bd0 0x1a98
#define FIELD_ec8 0xe20
#define FIELD_1bd8 0x1aa0
#define FIELD_2468 0x2298
#define FIELD_1bd4 0x1a9c
#define FIELD_810 0x774
#define FIELD_828 0x78c
#define FIELD_83c 0x7a0
#define FIELD_850 0x7b4
#define FIELD_864 0x7c8
#define FIELD_878 0x7dc
#define FIELD_88c 0x7f0
#define FIELD_8a0 0x804
#else
#define FIELD_1ba4 0x1ba4
#define FIELD_2458 0x2458
#define FIELD_1bc4 0x1bc4
#define FIELD_38 0x38
#define FIELD_1bd0 0x1bd0
#define FIELD_ec8 0xec8
#define FIELD_1bd8 0x1bd8
#define FIELD_2468 0x2468
#define FIELD_1bd4 0x1bd4
#define FIELD_810 0x810
#define FIELD_828 0x828
#define FIELD_83c 0x83c
#define FIELD_850 0x850
#define FIELD_864 0x864
#define FIELD_878 0x878
#define FIELD_88c 0x88c
#define FIELD_8a0 0x8a0
#endif

struct Struct_020466c8;
struct BGControlSave_02074bd0;
struct TextWindowManager_0205d1e0;
struct TextWindowManager_0205d274;
struct TextWindowManager_0205d2bc;
struct TextWindowManager_0205d048;

extern "C" char *GetMessageWindow_020421a0();
extern "C" void func_020466c8(Struct_020466c8 *arg0, int arg1);
extern "C" void *GetParty_02010828(GameState *gameState);
extern "C" void SendPartyMemberHeldItems_ov017_021cff8c(int memberIndex, int isForced);
extern "C" void func_ov016_0218b5c0(int arg0, int arg1);
extern "C" void *GetFontLoader_02094a00();
extern "C" void CancelFontLoad_02094ab0(void *loader);
extern "C" void RestoreMainBGControl_02074bd0(BGControlSave_02074bd0 *save);
extern "C" void ResetMessageWindow_02043204(char *window);
extern "C" void ClearTextWindowManagerBGScreenData_0205d1e0(TextWindowManager_0205d1e0 *windowManager);
extern "C" void FlushTextWindowManagerBGScreenData_0205d274(TextWindowManager_0205d274 *windowManager);
extern "C" void CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc(TextWindowManager_0205d2bc *windowManager);
extern "C" void ResetTextWindowManager_0205d048(struct TextWindowManager_0205d048 *windowManager);
extern "C" void *memset(void *arg0, int arg1, unsigned int arg2);
extern "C" void LoadToMainBG1CharacterData(const void *data, unsigned int offset, unsigned int length);
extern "C" void ResetFieldMenuItemSortList_ov002_0215b428(unsigned char *menu);
extern "C" void PopSubOverlay_020a1f4c(int isPreviousReloaded);
extern "C" void DestroyAccoladeDisplay_ov023_021eb26c(void *display);

// USA: DestroyFieldMenu_ov002_021556fc
extern "C" ARM void DestroyFieldMenu_ov002_021556fc(char *menu) {
    func_020466c8((Struct_020466c8 *) GetMessageWindow_020421a0(), 0);
    unsigned char *party = (unsigned char *) GetParty_02010828(GameState::GetInstance());
    for (int i = 0; i < party[0xf7c]; i++) {
        SendPartyMemberHeldItems_ov017_021cff8c((party + i)[0xf78], 0);
    }
    func_ov016_0218b5c0(1, -1);
    BackgroundLoader *backgroundLoader = BackgroundLoader::GetInstance();
    for (int taskIndex = 0; taskIndex < 5; taskIndex++) {
        if (((int *) (menu + FIELD_1ba4))[taskIndex] >= 0) {
            backgroundLoader->RemoveTask(((int *) (menu + FIELD_1ba4))[taskIndex]);
        }
        ((int *) (menu + FIELD_1ba4))[taskIndex] = -1;
    }
    if (*(int *) (menu + FIELD_2458) >= 0) {
        backgroundLoader->RemoveTask(*(int *) (menu + FIELD_2458));
        *(int *) (menu + FIELD_2458) = -1;
    }
    if (*(int *) (menu + FIELD_1bc4) >= 0) {
        backgroundLoader->RemoveTask(*(int *) (menu + FIELD_1bc4));
        *(int *) (menu + FIELD_1bc4) = -1;
    }
    CancelFontLoad_02094ab0(GetFontLoader_02094a00());
    *(volatile unsigned int *) 0x4000000   = (*(volatile unsigned int *) 0x4000000 & ~0x1f00) | 0x100;
    *(volatile unsigned short *) 0x4000050 = 0;
    RestoreMainBGControl_02074bd0((BGControlSave_02074bd0 *) (menu + FIELD_38));
    ResetMessageWindow_02043204(GetMessageWindow_020421a0());
    *(void **) (menu + FIELD_1bd0) = 0;
    ClearTextWindowManagerBGScreenData_0205d1e0((TextWindowManager_0205d1e0 *) (menu + FIELD_ec8));
    FlushTextWindowManagerBGScreenData_0205d274((TextWindowManager_0205d274 *) (menu + FIELD_ec8));
    CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc((TextWindowManager_0205d2bc *) (menu + FIELD_ec8));
    ResetTextWindowManager_0205d048((struct TextWindowManager_0205d048 *) (menu + FIELD_ec8));
    if (*(void **) (menu + FIELD_1bd8) != 0) {
        memset(*(void **) (menu + FIELD_1bd8), 0, 0x20);
        CleanInvalidateCacheRange((const void*)(*(void **) (menu + FIELD_1bd8)), 0x20);
        LoadToMainBG1CharacterData(*(void **) (menu + FIELD_1bd8), 0, 0x20);
    }
    *(void **) (menu + FIELD_1bd8) = 0;
#if !defined(jpn)
    ResetFieldMenuItemSortList_ov002_0215b428((unsigned char *) menu);
#endif
    PopSubOverlay_020a1f4c(1);
    if (*(void **) (menu + FIELD_2468) != 0) {
        DestroyAccoladeDisplay_ov023_021eb26c(*(void **) (menu + FIELD_2468));
    }
    SafeAllocator *allocators[8] = {
        (SafeAllocator *) (menu + FIELD_810), (SafeAllocator *) (menu + FIELD_828), (SafeAllocator *) (menu + FIELD_83c),
        (SafeAllocator *) (menu + FIELD_850), (SafeAllocator *) (menu + FIELD_864), (SafeAllocator *) (menu + FIELD_878),
        (SafeAllocator *) (menu + FIELD_88c), (SafeAllocator *) (menu + FIELD_8a0),
    };
    *(void **) (menu + FIELD_1bd4) = 0;
    for (int allocatorIndex = 0; allocatorIndex < 8; allocatorIndex++) {
        SafeAllocator *allocator = allocators[allocatorIndex];
        if (allocator->GetSignedAllocator() != 0) {
            allocator->Destroy();
        }
    }
}
