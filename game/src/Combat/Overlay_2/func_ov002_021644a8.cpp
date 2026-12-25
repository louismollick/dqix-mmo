#include <globaldefs.h>
#include "Input/Input.h"

struct TextWindowManager_0205de24_2;
extern "C" void SetNextTextWindowBGLayer_0205de24(TextWindowManager_0205de24_2*, unsigned char, unsigned char);
extern "C" void ConfigureMenuCursors_ov002_02161cf0(char *menu);
extern "C" void func_ov002_0215dae0(unsigned char *arg0);
struct Struct_0205c570;
extern "C" int GetCursorIndex_0205d794(Struct_0205c570*);
extern "C" int func_ov002_021573f8(void *arg0, int arg1);
struct TextWindowManager_0205d81c;
extern "C" void SetTextWindowPalette_0205deb4(TextWindowManager_0205d81c*, int, int);
extern "C" void RebuildMenuWindowText_ov002_0215b9a4(char *menu, unsigned char windowId, int hasCursorMark);
struct TextWindowManager_0205def8;
extern "C" void SetTextWindowVisible_0205def8(TextWindowManager_0205def8*, int, int);
extern "C" void * FindTextWindow_0205d81c(TextWindowManager_0205d81c*, int);
struct TextWindowManager_0205da38;
extern "C" int IsEntryTouchedAgain_0205da38(struct TextWindowManager_0205da38* windowManager, int arg1);
struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760*, int, int);
extern "C" int IsCancelPressed_ov002_02161b48(char *menu, int isTouchCancelAllowed);
extern "C" void ReturnToPreviousMenuWindow_ov002_02156e90(char *menu);
struct TextWindowManager_0205dee8;
extern "C" void SetCursorTextWindow_0205dee8(TextWindowManager_0205dee8*, int);

extern int gSoundEffectManager_02108760;

// USA: UpdateOrganiseItemsMemberListWindow_ov002_021644a8
#if defined(jpn)
extern "C" ARM void UpdateOrganiseItemsMemberListWindow_ov002_021644a8(char *menu) {
    int step = *(int *) (menu + 0x1a88);
    if (step == 0) {
        *(short *) (menu + 0x1ab8) = 0;
        SetNextTextWindowBGLayer_0205de24((TextWindowManager_0205de24_2*)(menu + 0xe20), 0, 2);
        ConfigureMenuCursors_ov002_02161cf0(menu);
        func_ov002_0215dae0((unsigned char *) menu);
        (*(int *) (menu + 0x1a88))++;
    } else if (step == 1) {
        *(int *) (menu + 0x22ac) |= 4;
        short previousCursorIndex = *(short *) (menu + 0x1ab8);
        *(short *) (menu + 0x1ab8) = GetCursorIndex_0205d794((Struct_0205c570*)(menu + 0xe20));
        *(char *) (menu + 0x1ae8) = func_ov002_021573f8(menu, *(short *) (menu + 0x1ab8));
        signed char memberIndex = *(signed char *) (menu + 0x1ae8);
        *(char *) (menu + 0x1ae9) = memberIndex;
        SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(menu + 0xe20), 0xe, 1);
        if (*(short *) (menu + 0x1ab8) != 0) {
            RebuildMenuWindowText_ov002_0215b9a4(menu, 0xe, 0);
            SetTextWindowVisible_0205def8((TextWindowManager_0205def8*)(menu + 0xe20), 1, 0xe);
            unsigned char *memberListWindow = (unsigned char *) FindTextWindow_0205d81c((TextWindowManager_0205d81c*)(menu + 0xe20), 0xc);
            unsigned char *itemListWindow = (unsigned char *) FindTextWindow_0205d81c((TextWindowManager_0205d81c*)(menu + 0xe20), 0xe);
            if (memberListWindow != 0 && itemListWindow != 0) {
                short listTileX = *(short *) (memberListWindow + 0xac);
                short listTileWidth = *(short *) (memberListWindow + 0xa8);
                *(short *) (itemListWindow + 0xac) = listTileX + listTileWidth;
                *(short *) (itemListWindow + 0xae) = 1;
            }
        } else {
            SetTextWindowVisible_0205def8((TextWindowManager_0205def8*)(menu + 0xe20), 0, 0xe);
        }
        if (previousCursorIndex != *(short *) (menu + 0x1ab8)) {
            return;
        }
        int isConfirmKeyPressed = g_keyManager.TestKeysPressed(0x601);
        int isEntryTouchedAgain = IsEntryTouchedAgain_0205da38((struct TextWindowManager_0205da38*)(menu + 0xe20), 0x14);
        int isConfirmed = (isConfirmKeyPressed | isEntryTouchedAgain) != 0;
        if (isConfirmed != 0) {
            *(char *) (menu + 0x1afa) = 0;
            *(char *) (menu + 0xed8) = *(int *) (menu + 0x1a80);
            *(int *) (menu + 0x22ac) &= ~4;
            SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(menu + 0xe20), 0xc, 1);
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 1, 0);
            *(short *) (menu + 0x1ada) = 0;
            *(short *) (menu + 0x1af0) = 0x238d;
            *(short *) (menu + 0x1af2) = -1;
            *(int *) (menu + 0x1a80) = 0x29;
            *(int *) (menu + 0x1a84) = 0xc;
            *(int *) (menu + 0x1a88) = 0;
            *(char *) (menu + 0x1af6) = 1;
        } else {
            if (IsCancelPressed_ov002_02161b48(menu, 1) == 0) {
                return;
            }
            ReturnToPreviousMenuWindow_ov002_02156e90(menu);
            *(short *) (menu + 0x1ab8) = -1;
            *(char *) (menu + 0x1ae8) = -1;
            *(char *) (menu + 0x1ae9) = -1;
            SetCursorTextWindow_0205dee8((TextWindowManager_0205dee8*)(menu + 0xe20), (*(int *) (menu + 0x1a80) = 4));
            RebuildMenuWindowText_ov002_0215b9a4(menu, *(int *) (menu + 0x1a80), 0);
            ConfigureMenuCursors_ov002_02161cf0(menu);
        }
    }
}
#else
extern "C" ARM void UpdateOrganiseItemsMemberListWindow_ov002_021644a8(char *menu) {
    int step = *(int *) (menu + 0x1bc0);
    if (step == 0) {
        *(short *) (menu + 0x1bf0) = 0;
        SetNextTextWindowBGLayer_0205de24((TextWindowManager_0205de24_2*)(menu + 0xec8), 0, 2);
        ConfigureMenuCursors_ov002_02161cf0(menu);
        func_ov002_0215dae0((unsigned char *) menu);
        (*(int *) (menu + 0x1bc0))++;
    } else if (step == 1) {
        *(int *) (menu + 0x247c) |= 4;
        short previousCursorIndex = *(short *) (menu + 0x1bf0);
        *(short *) (menu + 0x1bf0) = GetCursorIndex_0205d794((Struct_0205c570*)(menu + 0xec8));
        *(char *) (menu + 0x1c20) = func_ov002_021573f8(menu, *(short *) (menu + 0x1bf0));
        signed char memberIndex = *(signed char *) (menu + 0x1c20);
        *(char *) (menu + 0x1c21) = memberIndex;
        SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(menu + 0xec8), 0xd, 1);
        if (*(short *) (menu + 0x1bf0) != 0) {
            RebuildMenuWindowText_ov002_0215b9a4(menu, 0xd, 0);
            SetTextWindowVisible_0205def8((TextWindowManager_0205def8*)(menu + 0xec8), 1, 0xd);
            unsigned char *memberListWindow = (unsigned char *) FindTextWindow_0205d81c((TextWindowManager_0205d81c*)(menu + 0xec8), 0xb);
            unsigned char *itemListWindow = (unsigned char *) FindTextWindow_0205d81c((TextWindowManager_0205d81c*)(menu + 0xec8), 0xd);
            if (memberListWindow != 0 && itemListWindow != 0) {
                short listTileX = *(short *) (memberListWindow + 0xac);
                short listTileWidth = *(short *) (memberListWindow + 0xa8);
                *(short *) (itemListWindow + 0xac) = listTileX + listTileWidth;
                *(short *) (itemListWindow + 0xae) = 1;
            }
        } else {
            SetTextWindowVisible_0205def8((TextWindowManager_0205def8*)(menu + 0xec8), 0, 0xd);
        }
        if (previousCursorIndex != *(short *) (menu + 0x1bf0)) {
            return;
        }
        int isConfirmKeyPressed = g_keyManager.TestKeysPressed(0x601);
        int isEntryTouchedAgain = IsEntryTouchedAgain_0205da38((struct TextWindowManager_0205da38*)(menu + 0xec8), 0x14);
        int isConfirmed = (isConfirmKeyPressed | isEntryTouchedAgain) != 0;
        if (isConfirmed != 0) {
            *(char *) (menu + 0x1c32) = 0;
            *(char *) (menu + 0xf80) = *(int *) (menu + 0x1bb8);
            *(int *) (menu + 0x247c) &= ~4;
            SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(menu + 0xec8), 0xb, 1);
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 1, 0);
            *(short *) (menu + 0x1c12) = 0;
            *(short *) (menu + 0x1c28) = 0x238d;
            *(short *) (menu + 0x1c2a) = -1;
            *(int *) (menu + 0x1bb8) = 0x26;
            *(int *) (menu + 0x1bbc) = 0xb;
            *(int *) (menu + 0x1bc0) = 0;
            *(char *) (menu + 0x1c2e) = 1;
        } else {
            if (IsCancelPressed_ov002_02161b48(menu, 1) == 0) {
                return;
            }
            ReturnToPreviousMenuWindow_ov002_02156e90(menu);
            *(short *) (menu + 0x1bf0) = -1;
            *(char *) (menu + 0x1c20) = -1;
            *(char *) (menu + 0x1c21) = -1;
            SetCursorTextWindow_0205dee8((TextWindowManager_0205dee8*)(menu + 0x2c8 + 0xc00), (*(int *) (menu + 0x1bb8) = 4));
            RebuildMenuWindowText_ov002_0215b9a4(menu, *(int *) (menu + 0x1bb8), 0);
            ConfigureMenuCursors_ov002_02161cf0(menu);
        }
    }
}
#endif
