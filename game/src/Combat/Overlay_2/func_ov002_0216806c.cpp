#include "GameState/GameState.h"
#include <globaldefs.h>
#include "Input/Input.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_0205c570;
struct SoundEffectManager_02108760;

extern "C" int GetCursorIndex_0205d794(struct Struct_0205c570 *windowManager);
extern "C" int IsCancelPressed_ov002_02161b48(char *menu, int isTouchCancelAllowed);
struct TextWindowManager_0205da38;
extern "C" int IsEntryTouchedAgain_0205da38(struct TextWindowManager_0205da38* windowManager, int arg1);
extern "C" void *func_02053c6c(unsigned char *arg0);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760 *manager, int soundEffectIndex, int handle);
extern "C" void LoadColorPreviewPalette_ov002_0215af64(char *menu);
extern "C" void ConfigureMenuCursors_ov002_02161cf0(char *menu);
extern "C" void OpenColorWindows_ov002_02160068(char *menu);
extern "C" void RebuildMenuWindowText_ov002_0215b9a4(char *menu, unsigned char windowId, int hasCursorMark);
extern "C" void QueuePartyMemberModelLoad_ov017_0218f5a4(void *gameResources, int memberIndex, int isForced, int useAlternateAnimationPackage, int isFullReload);
extern "C" void LoadPartyColorContrastColors_ov002_02161a8c();
extern "C" void LoadPartyMemberColors_020dc7e8(int destination, int partyMemberIndex);
extern "C" int *func_0202ae18();
extern "C" int IsLocalWirelessOn_0202b7d8(int *wireless);
extern "C" void func_ov017_021d0dbc();
extern "C" void ReturnToPreviousMenuWindow_ov002_02156e90(char *menu);
struct TextWindowManager_0205d81c;
extern "C" void SetTextWindowPalette_0205deb4(TextWindowManager_0205d81c*, int, int);

extern SoundEffectManager_02108760 gSoundEffectManager_02108760;

// USA: UpdateColorWindow_ov002_0216806c
#if defined(jpn)
extern "C" ARM void UpdateColorWindow_ov002_0216806c(char *menu) {
    int step = *(int *) (menu + 0x1a88);
    if (step == 0) {
        ConfigureMenuCursors_ov002_02161cf0(menu);
        OpenColorWindows_ov002_02160068(menu);
        ConfigureMenuCursors_ov002_02161cf0(menu);
        LoadColorPreviewPalette_ov002_0215af64(menu);
        (*(int *) (menu + 0x1a88))++;
    } else if (step == 1) {
        short previousCursorIndex                  = *(short *) (menu + 0x1ace);
        *(short *) (menu + 0x1ace) = GetCursorIndex_0205d794((struct Struct_0205c570 *) (menu + 0xe20));
        if (previousCursorIndex != *(short *) (menu + 0x1ace)) {
            LoadColorPreviewPalette_ov002_0215af64(menu);
            RebuildMenuWindowText_ov002_0215b9a4(menu, 0x1e, 0);
        }
        int isConfirmKeyPressed  = g_keyManager.TestKeysPressed(0x601);
        int isEntryTouchedAgain  = IsEntryTouchedAgain_0205da38((struct TextWindowManager_0205da38*)(menu + 0xe20), 0x14);
        int isConfirmed = (isConfirmKeyPressed | isEntryTouchedAgain) ? 1 : 0;
        if (isConfirmed) {
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
            int memberIndex             = *(signed char *) (menu + 0x1ae8);
            GameObject *member = GameState::GetInstance()->GetPartyMemberByIndex(memberIndex);
            if (member == 0) return;
            unsigned char *memberData = (unsigned char *) func_02053c6c((unsigned char *) member);
            if (memberData[0x56a] != *(short *) (menu + 0x1ace) && *(short *) (memberData + 0x488) < 0) {
                member->obj3D_.unknown_2_ = -1;
                QueuePartyMemberModelLoad_ov017_0218f5a4(GetGameResources(), memberIndex, 0, 0, 0);
            }
            memberData[0x56a] = *(short *) (menu + 0x1ace);
            LoadPartyColorContrastColors_ov002_02161a8c();
            LoadPartyMemberColors_020dc7e8(1, -1);
            LoadPartyMemberColors_020dc7e8(8, -1);
            LoadPartyMemberColors_020dc7e8(6, -1);
            LoadPartyMemberColors_020dc7e8(7, -1);
            int *wireless = func_0202ae18();
            if (wireless != 0 && IsLocalWirelessOn_0202b7d8(wireless)) {
                func_ov017_021d0dbc();
            }
            ReturnToPreviousMenuWindow_ov002_02156e90(menu);
            ReturnToPreviousMenuWindow_ov002_02156e90(menu);
            SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(menu + 0xe20), 0x19, 0);
            SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(menu + 0xe20), 0x1b, 0);
            SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(menu + 0xe20), 0x1c, 0);
        } else if (IsCancelPressed_ov002_02161b48(menu, 1)) {
            ReturnToPreviousMenuWindow_ov002_02156e90(menu);
            ReturnToPreviousMenuWindow_ov002_02156e90(menu);
            SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(menu + 0xe20), 0x19, 0);
            SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(menu + 0xe20), 0x1b, 0);
            SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(menu + 0xe20), 0x1c, 0);
        }
    }
}
#else
extern "C" ARM void UpdateColorWindow_ov002_0216806c(char *menu) {
    int step = *(int *) (menu + 0x1bc0);
    if (step == 0) {
        ConfigureMenuCursors_ov002_02161cf0(menu);
        OpenColorWindows_ov002_02160068(menu);
        ConfigureMenuCursors_ov002_02161cf0(menu);
        LoadColorPreviewPalette_ov002_0215af64(menu);
        (*(int *) (menu + 0x1bc0))++;
    } else if (step == 1) {
        short previousCursorIndex                  = *(short *) (menu + 0x1c06);
        *(short *) (menu + 0x1c06) = GetCursorIndex_0205d794((struct Struct_0205c570 *) (menu + 0xec8));
        if (previousCursorIndex != *(short *) (menu + 0x1c06)) {
            LoadColorPreviewPalette_ov002_0215af64(menu);
            RebuildMenuWindowText_ov002_0215b9a4(menu, 0x1d, 0);
        }
        int isConfirmKeyPressed  = g_keyManager.TestKeysPressed(0x601);
        int isEntryTouchedAgain  = IsEntryTouchedAgain_0205da38((struct TextWindowManager_0205da38*)(menu + 0xec8), 0x14);
        int isConfirmed = (isConfirmKeyPressed | isEntryTouchedAgain) ? 1 : 0;
        if (isConfirmed) {
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
            int memberIndex             = *(signed char *) (menu + 0x1c20);
            GameObject *member = GameState::GetInstance()->GetPartyMemberByIndex(memberIndex);
            if (member == 0) return;
            unsigned char *memberData = (unsigned char *) func_02053c6c((unsigned char *) member);
            if (memberData[0x56a] != *(short *) (menu + 0x1c06) && *(short *) (memberData + 0x488) < 0) {
                member->obj3D_.unknown_2_ = -1;
                QueuePartyMemberModelLoad_ov017_0218f5a4(GetGameResources(), memberIndex, 0, 0, 0);
            }
            memberData[0x56a] = *(short *) (menu + 0x1c06);
            LoadPartyColorContrastColors_ov002_02161a8c();
            LoadPartyMemberColors_020dc7e8(1, -1);
            LoadPartyMemberColors_020dc7e8(8, -1);
            LoadPartyMemberColors_020dc7e8(6, -1);
            LoadPartyMemberColors_020dc7e8(7, -1);
            int *wireless = func_0202ae18();
            if (wireless != 0 && IsLocalWirelessOn_0202b7d8(wireless)) {
                func_ov017_021d0dbc();
            }
            ReturnToPreviousMenuWindow_ov002_02156e90(menu);
            ReturnToPreviousMenuWindow_ov002_02156e90(menu);
            SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(menu + 0xec8), 0x18, 0);
            SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(menu + 0xec8), 0x1a, 0);
            SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(menu + 0xec8), 0x1b, 0);
        } else if (IsCancelPressed_ov002_02161b48(menu, 1)) {
            ReturnToPreviousMenuWindow_ov002_02156e90(menu);
            ReturnToPreviousMenuWindow_ov002_02156e90(menu);
            SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(menu + 0xec8), 0x18, 0);
            SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(menu + 0xec8), 0x1a, 0);
            SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(menu + 0xec8), 0x1b, 0);
        }
    }
}
#endif
