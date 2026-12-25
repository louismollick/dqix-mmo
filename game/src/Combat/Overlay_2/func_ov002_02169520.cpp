#include <globaldefs.h>
#include "Input/Input.h"

struct Struct_ov002_0215624c_11;
struct Struct_ov002_0215624c_15;
struct Struct_ov002_02164748;
struct Struct_ov002_02157d40_7;

extern "C" void SetNextTextWindowBGLayer_0205de24(struct Struct_ov002_0215624c_11 *windowManager, unsigned char isSubScreen,
                                                                        unsigned char bgIndex);
extern "C" int GetCursorIndex_0205d794(struct Struct_ov002_0215624c_15 *windowManager);
extern "C" int IsEntryTouchedAgain_0205da38(struct Struct_ov002_02164748* windowManager, int arg1);
extern "C" void PlaySoundEffect_0205eaa0(struct Struct_ov002_02157d40_7 *manager, int soundEffectIndex, int handle);
extern "C" int GetMemberListEntry_ov002_021574d4(void *menu, int listIndex);
extern "C" int IsCancelPressed_ov002_02161b48(char *menu, int isTouchCancelAllowed);
extern "C" void ConfigureMenuCursors_ov002_02161cf0(void *menu);
extern "C" void OpenSkillPointsWindows_ov002_02160274(void *menu);
extern "C" void ReturnToPreviousMenuWindow_ov002_02156e90(void *menu);
extern char gSoundEffectManager_02108760[];
#if defined(jpn)
extern "C" void func_ov002_0215bba8(char *arg0);
#endif

#if defined(jpn)
enum { Enum_ov002_02169520_0 = -0x138, Enum_ov002_02169520_0_2 = -0xa8, Enum_ov002_02169520_0_3 = -0x1d0, Enum_ov002_02169520_30 = 0x1f };
#else
enum { Enum_ov002_02169520_0 = 0, Enum_ov002_02169520_0_2 = 0, Enum_ov002_02169520_0_3 = 0, Enum_ov002_02169520_30 = 0x1e };
#endif

// USA: UpdateSkillPointsMemberListWindow_ov002_02169520
extern "C" ARM void UpdateSkillPointsMemberListWindow_ov002_02169520(char *menu) {
    int step = *(int *) (menu + 0x1bc0 + Enum_ov002_02169520_0);
    if (step == 0) {
        *(short *) (menu + 0x1c08 + Enum_ov002_02169520_0) = 0;
        SetNextTextWindowBGLayer_0205de24((struct Struct_ov002_0215624c_11 *) (menu + 0xec8 + Enum_ov002_02169520_0_2), 0, 2);
        ConfigureMenuCursors_ov002_02161cf0(menu);
        OpenSkillPointsWindows_ov002_02160274(menu);
        (*(int *) (menu + 0x1bc0 + Enum_ov002_02169520_0))++;
        return;
    }
    if (step != 1) return;
    *(int *) (menu + 0x247c + Enum_ov002_02169520_0_3) |= 4;
    short previousCursorIndex                  = *(short *) (menu + 0x1c08 + Enum_ov002_02169520_0);
    *(short *) (menu + 0x1c08 + Enum_ov002_02169520_0) = GetCursorIndex_0205d794((struct Struct_ov002_0215624c_15 *) (menu + 0xec8 + Enum_ov002_02169520_0_2));
    if (previousCursorIndex != *(short *) (menu + 0x1c08 + Enum_ov002_02169520_0)) *(int *) (menu + 0x1bcc + Enum_ov002_02169520_0) = 1;
    *(signed char *) (menu + 0x1c20 + Enum_ov002_02169520_0) = GetMemberListEntry_ov002_021574d4(menu, *(short *) (menu + 0x1c08 + Enum_ov002_02169520_0));
#if defined(jpn)
    func_ov002_0215bba8(menu);
#endif
    int isConfirmKeyPressed                      = g_keyManager.TestKeysPressed(0x601);
    int isConfirmed = (isConfirmKeyPressed | IsEntryTouchedAgain_0205da38((struct Struct_ov002_02164748*)(menu + 0xec8 + Enum_ov002_02169520_0_2), 0x14)) ? 1 : 0;
    if (isConfirmed) {
        *(unsigned char *) (menu + 0xf80 + Enum_ov002_02169520_0_2) = *(int *) (menu + 0x1bb8 + Enum_ov002_02169520_0);
        *(int *) (menu + 0x247c + Enum_ov002_02169520_0_3) &= ~4;
        PlaySoundEffect_0205eaa0((struct Struct_ov002_02157d40_7 *) gSoundEffectManager_02108760, 1, 0);
        int isValidMember                     = 0;
        *(short *) (menu + 0x1c12 + Enum_ov002_02169520_0) = isValidMember;
        int memberIndex                    = *(signed char *) (menu + 0x1c20 + Enum_ov002_02169520_0);
        if (memberIndex >= 0 && memberIndex <= 3) isValidMember = 1;
        if (!isValidMember) return;
        *(short *) (menu + 0x1c28 + Enum_ov002_02169520_0) = memberIndex;
        *(int *) (menu + 0x1bb8 + Enum_ov002_02169520_0)   = Enum_ov002_02169520_30;
        *(int *) (menu + 0x1bc0 + Enum_ov002_02169520_0)   = 0;
        return;
    }
    if (IsCancelPressed_ov002_02161b48(menu, 1)) {
        *(short *) (menu + 0x1c08 + Enum_ov002_02169520_0)       = -1;
        *(signed char *) (menu + 0x1c20 + Enum_ov002_02169520_0) = -1;
        ReturnToPreviousMenuWindow_ov002_02156e90(menu);
    }
}
