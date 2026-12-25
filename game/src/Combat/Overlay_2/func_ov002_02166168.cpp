#include "GameState/GameState.h"
#include <globaldefs.h>
#include "Input/Input.h"

struct TextWindowManager_0205de24_2;
struct Struct_0205c570;
struct TextWindowManager_0205d81c;
struct TextWindowManager_0205def8;
struct SoundEffectManager_02108760;
struct TimedMessageQueue_020d7aa0_2;

extern "C" int GetResources_0200fb8c(int *gameState);
extern "C" void GetZone3D_02012fe4(void);
extern "C" void SetNextTextWindowBGLayer_0205de24(struct TextWindowManager_0205de24_2 *windowManager, unsigned char isSubScreen,
                                                                        unsigned char bgIndex);
extern "C" void ConfigureMenuCursors_ov002_02161cf0(char *menu);
extern "C" void OpenMiscMenuWindows_ov002_0215f3a0(void *menu);
extern "C" void SetTextWindowVisible_0205def8(struct TextWindowManager_0205def8 *windowManager, int isVisible, int windowId);
extern "C" void SetTextWindowPalette_0205deb4(struct TextWindowManager_0205d81c *windowManager, int windowId, int palette);
extern "C" int GetCursorIndex_0205d794(struct Struct_0205c570 *windowManager);
extern "C" char *FindTextWindow_0205d81c(struct TextWindowManager_0205d81c *windowManager, int windowId);
extern "C" int HasWindowCursorMark_ov002_0216197c(int windowId, struct TextWindowManager_0205d81c *windowManager);
extern "C" void RebuildMenuWindowText_ov002_0215b9a4(void *menu, int windowId, int hasCursorMark);
struct TextWindowManager_0205da38;
extern "C" int IsEntryTouchedAgain_0205da38(struct TextWindowManager_0205da38* windowManager, int arg1);
extern "C" TimedMessageQueue_020d7aa0_2 *GetTimedMessageQueue_020d7a50();
extern "C" void ClearTimedMessageQueue_020d7aa0(TimedMessageQueue_020d7aa0_2 *queue);
extern "C" void GetMiscMenuEntries_ov002_02156080(void *menu, short *outEntryIds, short *outCount);
extern "C" int func_ov002_02161920(void *arg0);
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760 *manager, int soundEffectIndex, int handle);
extern "C" void QueueProfileSettingsTask_ov017_021c1798(GameResources *gameResources, unsigned char isOpenedFromField);
extern "C" void SaveMenuCursors_ov002_0215a878(char *menu);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState *gameState);
extern "C" void StartCallToArms_ov017_021bff8c(int gameResources, int callerIndex);
extern "C" int IsCancelPressed_ov002_02161b48(char *menu, int isTouchCancelAllowed);
extern "C" void ReturnToPreviousMenuWindow_ov002_02156e90(void *menu);

extern "C" char gSoundEffectManager_02108760;

#define OBJ (menu + 0x2c8 + 0xc00)

// USA: UpdateMiscMenuWindow_ov002_02166168
#if defined(jpn)
#undef OBJ
#define OBJ (menu + 0xe20)
extern "C" ARM void UpdateMiscMenuWindow_ov002_02166168(char *menu) {
    GameState *gameState      = GameState::GetInstance();
    GameResources *gameResources = (GameResources *) GetResources_0200fb8c((int *) gameState);
    GetZone3D_02012fe4();
    int step = *(int *) (menu + 0x1a88);
    if (step == 0) {
        *(short *) (menu + 0x1ac6) = 0;
        SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2 *) OBJ, 0, 2);
        ConfigureMenuCursors_ov002_02161cf0(menu);
        OpenMiscMenuWindows_ov002_0215f3a0(menu);
        *(int *) (menu + 0x1a88) += 1;
    } else if (step == 1) {
        *(unsigned int *) (menu + 0x22ac) |= 4;
        SetTextWindowVisible_0205def8((struct TextWindowManager_0205def8 *) OBJ, 1, 0x2c);
        SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c *) OBJ, 0x16, 0);
        short previousCursorIndex                  = *(short *) (menu + 0x1ac6);
        *(short *) (menu + 0x1ac6) = GetCursorIndex_0205d794((struct Struct_0205c570 *) OBJ);
        char *descriptionWindow                    = FindTextWindow_0205d81c((struct TextWindowManager_0205d81c *) OBJ, 0x17);
        if (descriptionWindow != 0) {
            *(short *) (descriptionWindow + 0xc2) = 0;
        }
        RebuildMenuWindowText_ov002_0215b9a4(menu, *(int *) (menu + 0x1a80) & 0xff, 0);
        if (previousCursorIndex != *(short *) (menu + 0x1ac6)) {
            RebuildMenuWindowText_ov002_0215b9a4(menu, 0x17, 0);
        }
        int isConfirmKeyPressed  = g_keyManager.TestKeysPressed(0x601);
        int isEntryTouchedAgain  = IsEntryTouchedAgain_0205da38((struct TextWindowManager_0205da38*)OBJ, 0x14);
        int isConfirmed = (isConfirmKeyPressed | isEntryTouchedAgain) ? 1 : 0;
        if (isConfirmed) {
            unsigned int flags = *(unsigned int *) (menu + 0x22ac);
            if (flags & 2) {
                return;
            }
            ClearTimedMessageQueue_020d7aa0(GetTimedMessageQueue_020d7a50());
            short entryCount = 0;
            short entryIds[9];
            GetMiscMenuEntries_ov002_02156080(menu, entryIds, &entryCount);
            func_ov002_02161920(menu);
            switch (entryIds[*(short *) (menu + 0x1ac6)]) {
                case 0:
                    PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) &gSoundEffectManager_02108760, 1, 0);
                    *(unsigned char *) (menu + 0xed8) = *(int *) (menu + 0x1a80);
                    *(unsigned int *) (menu + 0x22ac) &= ~4;
                    *(int *) (menu + 0x1a80) = 0x18;
                    *(int *) (menu + 0x1a88) = 0;
                    break;
                case 1:
                    PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) &gSoundEffectManager_02108760, 1, 0);
                    *(int *) (menu + 0x1a80) = 0x19;
                    *(int *) (menu + 0x1a88) = 0;
                    break;
                case 2:
                    PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) &gSoundEffectManager_02108760, 1, 0);
                    *(unsigned char *) (menu + 0xed8) = *(int *) (menu + 0x1a80);
                    *(unsigned int *) (menu + 0x22ac) &= ~4;
                    *(int *) (menu + 0x1a80) = 0x20;
                    *(int *) (menu + 0x1a88) = 0;
                    break;
                case 3:
                    PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) &gSoundEffectManager_02108760, 1, 0);
                    *(int *) (menu + 0x1a80) = 0x24;
                    *(int *) (menu + 0x1a88) = 0;
                    break;
                case 4:
                    PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) &gSoundEffectManager_02108760, 1, 0);
                    QueueProfileSettingsTask_ov017_021c1798(gameResources, 1);
                    SaveMenuCursors_ov002_0215a878(menu);
                    *(int *) (menu + 0x1a80) = 0x2e;
                    *(int *) (menu + 0x1a88) = 0;
                    break;
                case 5:
                    PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) &gSoundEffectManager_02108760, 1, 0);
                    *(int *) (menu + 0x1a80) = 0x26;
                    *(int *) (menu + 0x1a88) = 0;
                    break;
                case 7:
                    PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) &gSoundEffectManager_02108760, 1, 0);
                    *(int *) (menu + 0x1a80) = 0x27;
                    *(int *) (menu + 0x1a88) = 0;
                    break;
                case 8: {
                    PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) &gSoundEffectManager_02108760, 1, 0);
                    int objectIndex = (signed char) GetProtagonistObjectIndex_020100a8(gameState);
                    for (int i = 0; i < *(int *) (menu + 0x1b14); i++) {
                        char *member = (char *) GetPartyMemberBaseByIndex_0200ff1c(gameState, *(int *) (menu + i * 4 + 0x1b18));
                        if (member != 0 && !(**(int **) (member + 0x130) & 1)) {
                            objectIndex = (signed char) ((int *) (menu + 0x1b18))[i];
                            break;
                        }
                    }
                    StartCallToArms_ov017_021bff8c((int) gameResources, objectIndex);
                    *(int *) (menu + 0x1a80) = 0x2e;
                    *(int *) (menu + 0x1a88) = 0;
                    break;
                }
            }
        } else if (IsCancelPressed_ov002_02161b48(menu, 1)) {
            *(short *) (menu + 0x1ac6) = -1;
            ReturnToPreviousMenuWindow_ov002_02156e90(menu);
        }
    }
}
#else
extern "C" ARM void UpdateMiscMenuWindow_ov002_02166168(char *menu) {
    GameState *gameState      = GameState::GetInstance();
    GameResources *gameResources = (GameResources *) GetResources_0200fb8c((int *) gameState);
    GetZone3D_02012fe4();
    int step = *(int *) (menu + 0x1bc0);
    if (step == 0) {
        *(short *) (menu + 0x1bfe) = 0;
        SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2 *) OBJ, 0, 2);
        ConfigureMenuCursors_ov002_02161cf0(menu);
        OpenMiscMenuWindows_ov002_0215f3a0(menu);
        *(int *) (menu + 0x1bc0) += 1;
    } else if (step == 1) {
        *(unsigned int *) (menu + 0x247c) |= 4;
        SetTextWindowVisible_0205def8((struct TextWindowManager_0205def8 *) OBJ, 1, 0x29);
        SetTextWindowVisible_0205def8((struct TextWindowManager_0205def8 *) OBJ, 1, 1);
        SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c *) OBJ, 0x15, 0);
        short previousCursorIndex                  = *(short *) (menu + 0x1bfe);
        *(short *) (menu + 0x1bfe) = GetCursorIndex_0205d794((struct Struct_0205c570 *) OBJ);
        char *descriptionWindow                    = FindTextWindow_0205d81c((struct TextWindowManager_0205d81c *) OBJ, 0x16);
        if (descriptionWindow != 0) {
            *(short *) (descriptionWindow + 0xc2) = 0;
        }
        if (HasWindowCursorMark_ov002_0216197c(*(int *) (menu + 0x1bb8) & 0xff,
                                                                  (struct TextWindowManager_0205d81c *) OBJ))
        {
            RebuildMenuWindowText_ov002_0215b9a4(menu, *(int *) (menu + 0x1bb8) & 0xff, 0);
        }
        if (previousCursorIndex != *(short *) (menu + 0x1bfe)) {
            RebuildMenuWindowText_ov002_0215b9a4(menu, 0x16, 0);
        }
        int isConfirmKeyPressed  = g_keyManager.TestKeysPressed(0x601);
        int isEntryTouchedAgain  = IsEntryTouchedAgain_0205da38((struct TextWindowManager_0205da38*)OBJ, 0x14);
        int isConfirmed = (isConfirmKeyPressed | isEntryTouchedAgain) ? 1 : 0;
        if (isConfirmed) {
            unsigned int flags = *(unsigned int *) (menu + 0x247c);
            if (flags & 2) {
                return;
            }
            if (!(flags & 0x20)) {
                return;
            }
            ClearTimedMessageQueue_020d7aa0(GetTimedMessageQueue_020d7a50());
            short entryCount = 0;
            short entryIds[9];
            GetMiscMenuEntries_ov002_02156080(menu, entryIds, &entryCount);
            func_ov002_02161920(menu);
            switch (entryIds[*(short *) (menu + 0x1bfe)]) {
                case 0:
                    PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) &gSoundEffectManager_02108760, 1, 0);
                    *(unsigned char *) (menu + 0xf80) = *(int *) (menu + 0x1bb8);
                    *(unsigned int *) (menu + 0x247c) &= ~4;
                    *(int *) (menu + 0x1bb8) = 0x17;
                    *(int *) (menu + 0x1bc0) = 0;
                    break;
                case 1:
                    PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) &gSoundEffectManager_02108760, 1, 0);
                    *(int *) (menu + 0x1bb8) = 0x18;
                    *(int *) (menu + 0x1bc0) = 0;
                    break;
                case 2:
                    PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) &gSoundEffectManager_02108760, 1, 0);
                    *(unsigned char *) (menu + 0xf80) = *(int *) (menu + 0x1bb8);
                    *(unsigned int *) (menu + 0x247c) &= ~4;
                    *(int *) (menu + 0x1bb8) = 0x1f;
                    *(int *) (menu + 0x1bc0) = 0;
                    break;
                case 3:
                    PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) &gSoundEffectManager_02108760, 1, 0);
                    *(int *) (menu + 0x1bb8) = 0x21;
                    *(int *) (menu + 0x1bc0) = 0;
                    break;
                case 4:
                    PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) &gSoundEffectManager_02108760, 1, 0);
                    QueueProfileSettingsTask_ov017_021c1798(gameResources, 1);
                    SaveMenuCursors_ov002_0215a878(menu);
                    *(int *) (menu + 0x1bb8) = 0x2b;
                    *(int *) (menu + 0x1bc0) = 0;
                    break;
                case 5:
                    PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) &gSoundEffectManager_02108760, 1, 0);
                    *(int *) (menu + 0x1bb8) = 0x23;
                    *(int *) (menu + 0x1bc0) = 0;
                    break;
                case 7:
                    PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) &gSoundEffectManager_02108760, 1, 0);
                    *(int *) (menu + 0x1bb8) = 0x24;
                    *(int *) (menu + 0x1bc0) = 0;
                    break;
                case 8: {
                    PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) &gSoundEffectManager_02108760, 1, 0);
                    int objectIndex = (signed char) GetProtagonistObjectIndex_020100a8(gameState);
                    for (int i = 0; i < *(int *) (menu + 0x1c50); i++) {
                        char *member = (char *) GetPartyMemberBaseByIndex_0200ff1c(gameState, *(int *) (menu + i * 4 + 0x1c54));
                        if (member != 0 && !(**(int **) (member + 0x130) & 1)) {
                            objectIndex = (signed char) ((int *) (menu + 0x1c54))[i];
                            break;
                        }
                    }
                    StartCallToArms_ov017_021bff8c((int) gameResources, objectIndex);
                    *(int *) (menu + 0x1bb8) = 0x2b;
                    *(int *) (menu + 0x1bc0) = 0;
                    break;
                }
            }
        } else if (IsCancelPressed_ov002_02161b48(menu, 1)) {
            *(short *) (menu + 0x1bfe) = -1;
            ReturnToPreviousMenuWindow_ov002_02156e90(menu);
        }
    }
}
#endif
