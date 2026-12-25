#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Input/Input.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

class GameState;
struct TextWindowManager_0205de24_2;
struct Struct_0205c570;
struct TextWindowManager_0205d81c;
struct SoundEffectManager_02108760;

extern "C" void SetNextTextWindowBGLayer_0205de24(struct TextWindowManager_0205de24_2 *windowManager, unsigned char isSubScreen,
                                                                        unsigned char bgIndex);
extern "C" int GetCursorIndex_0205d794(struct Struct_0205c570 *windowManager);
struct TextWindowManager_0205da38;
extern "C" int IsEntryTouchedAgain_0205da38(struct TextWindowManager_0205da38* windowManager, int arg1);
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760 *manager, int soundEffectIndex, int handle);
extern "C" int IsCancelPressed_ov002_02161b48(char *menu, int isTouchCancelAllowed);
extern "C" void SetTextWindowPalette_0205deb4(struct TextWindowManager_0205d81c *windowManager, int windowId, int palette);
extern "C" void *GetParty_02010828(GameState *gameState);
extern "C" unsigned char *func_02053c6c(unsigned char *arg0);
extern "C" void ConfigureMenuCursors_ov002_02161cf0(void *menu);
extern "C" void OpenSetTacticsWindow_ov002_0215fb54(void *menu);
extern "C" void RebuildMenuWindowText_ov002_0215b9a4(void *menu, int windowId, int hasCursorMark);
extern "C" void ReturnToPreviousMenuWindow_ov002_02156e90(void *menu);
extern char gSoundEffectManager_02108760[];

// USA: UpdateSetTacticsWindow_ov002_02167eb0
#if defined(jpn)
extern "C" ARM void UpdateSetTacticsWindow_ov002_02167eb0(char *menu) {
    int step = *(int *) (menu + 0x1a88);
    if (step == 0) {
        SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2 *) (menu + 0xe20), 0, 3);
        ConfigureMenuCursors_ov002_02161cf0(menu);
        OpenSetTacticsWindow_ov002_0215fb54(menu);
        (*(int *) (menu + 0x1a88))++;
        return;
    }
    if (step != 1) return;
    *(int *) (menu + 0x22ac) |= 4;
    short previousCursorIndex                  = *(short *) (menu + 0x1acc);
    *(short *) (menu + 0x1acc) = GetCursorIndex_0205d794((struct Struct_0205c570 *) (menu + 0xe20));
    if (previousCursorIndex != *(short *) (menu + 0x1acc)) return;
    int isConfirmKeyPressed = g_keyManager.TestKeysPressed(0x601);
    int isConfirmed = (isConfirmKeyPressed | IsEntryTouchedAgain_0205da38((struct TextWindowManager_0205da38*)(menu + 0xe20), 0x14)) ? 1 : 0;
    if (isConfirmed) {
        RebuildMenuWindowText_ov002_0215b9a4(menu, *(int *) (menu + 0x1a80) & 0xff, 1);
        PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) gSoundEffectManager_02108760, 1, 0);
        GameState *gameState = GameState::GetInstance();
        GetParty_02010828(gameState);
        unsigned char *member = (unsigned char *)gameState->GetPartyMemberByIndex(*(signed char *) (menu + 0x1ae8));
        if (member == 0) return;
        *(int *) (func_02053c6c(member) + 0x8b4) = *(short *) (menu + 0x1acc);
        *(short *) (menu + 0x1acc)            = -1;
        ReturnToPreviousMenuWindow_ov002_02156e90(menu);
        SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c *) (menu + 0xe20), 0x1b, 0);
        SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c *) (menu + 0xe20), 0x1c, 0);
        return;
    }
    if (IsCancelPressed_ov002_02161b48(menu, 1)) {
        *(short *) (menu + 0x1acc) = -1;
        ReturnToPreviousMenuWindow_ov002_02156e90(menu);
        SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c *) (menu + 0xe20), 0x1b, 0);
        SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c *) (menu + 0xe20), 0x1c, 0);
    }
}
#else
extern "C" ARM void UpdateSetTacticsWindow_ov002_02167eb0(char *menu) {
    int step = *(int *) (menu + 0x1bc0);
    if (step == 0) {
        SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2 *) (menu + 0xec8), 0, 3);
        ConfigureMenuCursors_ov002_02161cf0(menu);
        OpenSetTacticsWindow_ov002_0215fb54(menu);
        (*(int *) (menu + 0x1bc0))++;
        return;
    }
    if (step != 1) return;
    *(int *) (menu + 0x247c) |= 4;
    short previousCursorIndex                  = *(short *) (menu + 0x1c04);
    *(short *) (menu + 0x1c04) = GetCursorIndex_0205d794((struct Struct_0205c570 *) (menu + 0xec8));
    if (previousCursorIndex != *(short *) (menu + 0x1c04)) return;
    int isConfirmKeyPressed = g_keyManager.TestKeysPressed(0x601);
    int isConfirmed = (isConfirmKeyPressed | IsEntryTouchedAgain_0205da38((struct TextWindowManager_0205da38*)(menu + 0xec8), 0x14)) ? 1 : 0;
    if (isConfirmed) {
        RebuildMenuWindowText_ov002_0215b9a4(menu, *(int *) (menu + 0x1bb8) & 0xff, 1);
        PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) gSoundEffectManager_02108760, 1, 0);
        GameState *gameState = GameState::GetInstance();
        GetParty_02010828(gameState);
        unsigned char *member = (unsigned char *)gameState->GetPartyMemberByIndex(*(signed char *) (menu + 0x1c20));
        if (member == 0) return;
        *(int *) (func_02053c6c(member) + 0x94c) = *(short *) (menu + 0x1c04);
        *(short *) (menu + 0x1c04)            = -1;
        ReturnToPreviousMenuWindow_ov002_02156e90(menu);
        SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c *) (menu + 0xec8), 0x1a, 0);
        SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c *) (menu + 0xec8), 0x1b, 0);
        return;
    }
    if (IsCancelPressed_ov002_02161b48(menu, 1)) {
        *(short *) (menu + 0x1c04) = -1;
        ReturnToPreviousMenuWindow_ov002_02156e90(menu);
        SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c *) (menu + 0xec8), 0x1a, 0);
        SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c *) (menu + 0xec8), 0x1b, 0);
    }
}
#endif
