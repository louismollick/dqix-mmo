#include <globaldefs.h>
#include "Input/Input.h"

struct Struct_ov002_0215624c_11;
struct Struct_ov002_0215624c_15;
struct Struct_ov002_02164748;
struct Struct_ov002_02157d40_7;
struct Struct_ov002_02155960_3;
extern "C" void SetNextTextWindowBGLayer_0205de24(struct Struct_ov002_0215624c_11 *windowManager, unsigned char isSubScreen,
                                                                        unsigned char bgIndex);
extern "C" void SetTextWindowVisible_0205def8(struct Struct_ov002_02155960_3 *windowManager, int isVisible, int windowId);
extern "C" int GetCursorIndex_0205d794(struct Struct_ov002_0215624c_15 *windowManager);
extern "C" int IsEntryTouchedAgain_0205da38(struct Struct_ov002_02164748* windowManager, int arg1);
extern "C" void PlaySoundEffect_0205eaa0(struct Struct_ov002_02157d40_7 *manager, int soundEffectIndex, int handle);
extern "C" int IsCancelPressed_ov002_02161b48(char *menu, int isTouchCancelAllowed);
extern "C" void LoadPartyTrickSlots_ov002_0215aa5c(char *menu);
extern "C" void SavePartyTrickSlots_ov002_0215aa14(char *menu);
extern "C" void OpenPartyTricksWindow_ov002_02160734(unsigned char *menu);
extern "C" void ConfigureMenuCursors_ov002_02161cf0(void *menu);
extern "C" void ReturnToPreviousMenuWindow_ov002_02156e90(void *menu);
extern "C" void OpenMiscMenuWindows_ov002_0215f3a0(void *menu);
extern "C" char gSoundEffectManager_02108760[];

#if defined(jpn)
#define OBJ (arg0 + 0xe20)
#else
#define OBJ (arg0 + 0x2c8 + 0xc00)
#endif

static inline int inline_ov002_021696c0(char *arg0) {
    return (g_keyManager.TestKeysPressed(0x601) |
            IsEntryTouchedAgain_0205da38((struct Struct_ov002_02164748*)OBJ, 0x14)) ? 1 : 0;
}

#if defined(jpn)
struct Struct_ov002_02155960_2;
extern "C" void SetTextWindowPalette_0205deb4(struct Struct_ov002_02155960_2 *windowManager, int windowId, int palette);

// USA: UpdatePartyTricksWindow_ov002_021696c0
extern "C" ARM void UpdatePartyTricksWindow_ov002_021696c0(char *arg0) {
    int step = *(int *) (arg0 + 0x1000 + 0xa88);
    if (step == 0) {
        LoadPartyTrickSlots_ov002_0215aa5c(arg0);
        *(unsigned int *) (arg0 + 0x2000 + 0x2ac) &= ~4;
        SetTextWindowVisible_0205def8((struct Struct_ov002_02155960_3 *) OBJ, 0, 0x2c);
        *(short *) (arg0 + 0x1a00 + 0xd2) = 0;
        SetNextTextWindowBGLayer_0205de24((struct Struct_ov002_0215624c_11 *) OBJ, 0, 2);
        ConfigureMenuCursors_ov002_02161cf0(arg0);
        OpenPartyTricksWindow_ov002_02160734((unsigned char *) arg0);
        (*(int *) (arg0 + 0x1000 + 0xa88))++;
    } else if (step == 1) {
        SetTextWindowVisible_0205def8((struct Struct_ov002_02155960_3 *) OBJ, 1, 0x22);
        SetTextWindowVisible_0205def8((struct Struct_ov002_02155960_3 *) OBJ, 1, 0x23);
        SetTextWindowPalette_0205deb4((struct Struct_ov002_02155960_2 *) OBJ, 0x22, 0);
        SetTextWindowPalette_0205deb4((struct Struct_ov002_02155960_2 *) OBJ, 0x23, 0);
        *(unsigned int *) (arg0 + 0x2000 + 0x2ac) |= 4;
        *(short *) (arg0 + 0x1a00 + 0xd2) =
            GetCursorIndex_0205d794((struct Struct_ov002_0215624c_15 *) OBJ);
        if (inline_ov002_021696c0(arg0) && *(short *) (arg0 + 0x1a00 + 0xd2) == 7) {
            SavePartyTrickSlots_ov002_0215aa14(arg0);
            PlaySoundEffect_0205eaa0((struct Struct_ov002_02157d40_7 *) gSoundEffectManager_02108760, 1, 0);
            *(int *) (arg0 + 0x1000 + 0xa80) = 0x16;
            *(short *) (arg0 + 0x1a00 + 0xd2) = 0;
            *(unsigned int *) (arg0 + 0x2000 + 0x2ac) &= ~4;
            ReturnToPreviousMenuWindow_ov002_02156e90(arg0);
            SetTextWindowVisible_0205def8((struct Struct_ov002_02155960_3 *) OBJ, 1, 0x2c);
        } else if (inline_ov002_021696c0(arg0)) {
            *(unsigned char *) (arg0 + 0xed8) = *(int *) (arg0 + 0x1000 + 0xa80);
            *(unsigned int *) (arg0 + 0x2000 + 0x2ac) &= ~4;
            PlaySoundEffect_0205eaa0((struct Struct_ov002_02157d40_7 *) gSoundEffectManager_02108760, 1, 0);
            *(int *) (arg0 + 0x1000 + 0xa80) = 0x25;
            *(int *) (arg0 + 0x1000 + 0xa88) = 0;
        } else if (IsCancelPressed_ov002_02161b48(arg0, 1)) {
            SavePartyTrickSlots_ov002_0215aa14(arg0);
            *(int *) (arg0 + 0x1000 + 0xa80) = 0x16;
            *(short *) (arg0 + 0x1a00 + 0xd2) = 0;
            *(unsigned int *) (arg0 + 0x2000 + 0x2ac) &= ~4;
            ReturnToPreviousMenuWindow_ov002_02156e90(arg0);
            SetTextWindowVisible_0205def8((struct Struct_ov002_02155960_3 *) OBJ, 1, 0x2c);
        }
    }
}
#else
// USA: UpdatePartyTricksWindow_ov002_021696c0
extern "C" ARM void UpdatePartyTricksWindow_ov002_021696c0(char *arg0) {
    int step = *(int *) (arg0 + 0x1000 + 0xbc0);
    if (step == 0) {
        *(unsigned int *) (arg0 + 0x2000 + 0x47c) &= ~4;
        SetTextWindowVisible_0205def8((struct Struct_ov002_02155960_3 *) (arg0 + 0x2c8 + 0xc00), 0, 1);
        SetTextWindowVisible_0205def8((struct Struct_ov002_02155960_3 *) (arg0 + 0x2c8 + 0xc00), 0, 0x29);
        ReturnToPreviousMenuWindow_ov002_02156e90(arg0);
        *(int *) (arg0 + 0x1000 + 0xbb8) = 0x21;
        *(int *) (arg0 + 0x1000 + 0xbc0) = 0x32;
    } else if (step == 0x32) {
        LoadPartyTrickSlots_ov002_0215aa5c(arg0);
        *(short *) (arg0 + 0x1c00 + 0xa) = 0;
        SetNextTextWindowBGLayer_0205de24((struct Struct_ov002_0215624c_11 *) (arg0 + 0x2c8 + 0xc00), 0, 2);
        ConfigureMenuCursors_ov002_02161cf0(arg0);
        OpenPartyTricksWindow_ov002_02160734((unsigned char *) arg0);
        *(int *) (arg0 + 0x1000 + 0xbc0) = 1;
    } else if (step == 1) {
        *(unsigned int *) (arg0 + 0x2000 + 0x47c) |= 4;
        *(short *) (arg0 + 0x1c00 + 0xa) =
            GetCursorIndex_0205d794((struct Struct_ov002_0215624c_15 *) (arg0 + 0x2c8 + 0xc00));
        if (inline_ov002_021696c0(arg0) && *(short *) (arg0 + 0x1c00 + 0xa) == 7) {
            SavePartyTrickSlots_ov002_0215aa14(arg0);
            PlaySoundEffect_0205eaa0((struct Struct_ov002_02157d40_7 *) gSoundEffectManager_02108760, 1, 0);
            *(unsigned int *) (arg0 + 0x2000 + 0x47c) &= ~4;
            ReturnToPreviousMenuWindow_ov002_02156e90(arg0);
            *(int *) (arg0 + 0x1000 + 0xbb8) = 0x21;
            *(int *) (arg0 + 0x1000 + 0xbc0) = 0x64;
        } else if (inline_ov002_021696c0(arg0)) {
            *(unsigned char *) (arg0 + 0xf80) = *(int *) (arg0 + 0x1000 + 0xbb8);
            *(unsigned int *) (arg0 + 0x2000 + 0x47c) &= ~4;
            PlaySoundEffect_0205eaa0((struct Struct_ov002_02157d40_7 *) gSoundEffectManager_02108760, 1, 0);
            *(int *) (arg0 + 0x1000 + 0xbb8) = 0x22;
            *(int *) (arg0 + 0x1000 + 0xbc0) = 0;
        } else if (IsCancelPressed_ov002_02161b48(arg0, 1)) {
            SavePartyTrickSlots_ov002_0215aa14(arg0);
            *(unsigned int *) (arg0 + 0x2000 + 0x47c) &= ~4;
            ReturnToPreviousMenuWindow_ov002_02156e90(arg0);
            *(int *) (arg0 + 0x1000 + 0xbb8) = 0x21;
            *(int *) (arg0 + 0x1000 + 0xbc0) = 0x64;
        }
    } else if (step == 0x64) {
        *(short *) (arg0 + 0x1c00 + 0xa) = 0;
        *(int *) (arg0 + 0x1000 + 0xbb8) = 0x15;
        SetNextTextWindowBGLayer_0205de24((struct Struct_ov002_0215624c_11 *) (arg0 + 0x2c8 + 0xc00), 0, 2);
        ConfigureMenuCursors_ov002_02161cf0(arg0);
        OpenMiscMenuWindows_ov002_0215f3a0(arg0);
        *(int *) (arg0 + 0x1000 + 0xbc0) = 1;
    }
}
#endif
