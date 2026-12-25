#include "GameState/GameState.h"
#include <globaldefs.h>
#include "Input/Input.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct TextWindowManager_0205de24_2;
struct Struct_0205c570;
struct TextWindowManager_0205da38;
struct SoundEffectManager_02108760;
struct TextWindowManager_0205d81c;
struct TextWindowManager_0205dee8;
struct ItemTable_0201099c_10;
extern "C" void SetNextTextWindowBGLayer_0205de24(struct TextWindowManager_0205de24_2 *windowManager, unsigned char isSubScreen,
                                                                        unsigned char bgIndex);
extern "C" int GetCursorIndex_0205d794(struct Struct_0205c570 *windowManager);
extern "C" int IsEntryTouchedAgain_0205da38(struct TextWindowManager_0205da38* windowManager, int arg1);
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760 *manager, int soundEffectIndex, int handle);
extern "C" int IsCancelPressed_ov002_02161b48(char *menu, int isTouchCancelAllowed);
extern "C" void SetTextWindowPalette_0205deb4(struct TextWindowManager_0205d81c *windowManager, int windowId, int palette);
extern "C" void SetCursorTextWindow_0205dee8(struct TextWindowManager_0205dee8 *windowManager, int windowId);
extern "C" unsigned char *func_02053c6c(unsigned char *arg0);
extern "C" int func_ov002_02154f4c(unsigned char *arg0);
extern "C" int func_020dcc20(int arg0, int arg1);
extern "C" int func_020dcbbc(unsigned char *arg0, int arg1, int arg2, int arg3, int arg4);
extern "C" char *FindItemData_020dedd0(struct ItemTable_0201099c_10 *itemTable, int itemId);
extern "C" void ReturnToMenuWindow_ov002_02156ff0(unsigned char *menu, int windowId);
extern "C" int PollWirelessLock_ov002_0215b7d0(char* menu);
extern "C" int IsPartyMemberReachable_020dc920(int memberIndex, int isWirelessStatusChecked, int isPairedZoneAllowed, int isBenediction);
extern "C" void func_ov002_0215b814(char *arg0);
extern "C" void ConfigureMenuCursors_ov002_02161cf0(char *menu);
extern "C" void OpenTargetListWindow_ov002_0215ce94(char *arg0);
extern "C" void ReturnToPreviousMenuWindow_ov002_02156e90(char *menu);
extern "C" void RebuildMenuWindowText_ov002_0215b9a4(char *menu, unsigned char windowId, int hasCursorMark);
extern "C" int func_ov002_0215b720(char *arg0, int arg1);
extern "C" void UseFieldAction_ov002_02157d40(char *menu);
extern "C" void UseFieldItem_ov002_02157634(char *menu);
extern "C" char gSoundEffectManager_02108760[];

// USA: UpdateTargetListWindow_ov002_02163664
#if defined(jpn)
extern "C" ARM void UpdateTargetListWindow_ov002_02163664(char *menu) {
    int step = *(int *) (menu + 0x1a88);
    if (step == 0) {
        *(short *) (menu + 0x1ab4) = func_ov002_02154f4c((unsigned char *) menu);
        GameObject *protagonist = GameState::GetInstance()->GetProtagonist();
        if (protagonist != NULL) {
            short lastTargetIndex = *(short *) (func_02053c6c((unsigned char *) protagonist) + 0x800 + 0xc6);
            for (int i = 0; i < *(unsigned char *) (menu + 0x1000 + 0xb31); i++) {
                if (lastTargetIndex == *(unsigned char *) (menu + i + 0x1000 + 0xb2c)) {
                    *(short *) (menu + 0x1ab4) = i;
                    break;
                }
            }
        }
        if (*(short *) (menu + 0x1aee) != -1) *(short *) (menu + 0x1ab4) = 0;
        func_ov002_0215b814(menu);
        SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2 *) (menu + 0xe20), 0, 3);
        ConfigureMenuCursors_ov002_02161cf0(menu);
        OpenTargetListWindow_ov002_0215ce94(menu);
        *(int *) (menu + 0x1a88) += 1;
    } else if (step == 1) {
        *(unsigned int *) (menu + 0x22ac) |= 4;
        short previousCursorIndex = *(short *) (menu + 0x1ab4);
        *(short *) (menu + 0x1ab4) =
            GetCursorIndex_0205d794((struct Struct_0205c570 *) (menu + 0xe20));
        if (previousCursorIndex != *(short *) (menu + 0x1ab4)) *(int *) (menu + 0x1a94) = 1;
        int memberCount              = *(unsigned char *) (menu + 0x1b31);
        unsigned char *memberList = (unsigned char *) (menu + 0x32c + 0x1800);
        unsigned char targetScope = *(unsigned char *) (menu + 0x1b48);
        if (targetScope == 7) {
            memberCount   = *(unsigned char *) (menu + 0x1b37);
            memberList = (unsigned char *) (menu + 0x32 + 0x1b00);
        }
        if (targetScope != 7 && !func_020dcc20(memberCount, 0)) {
            *(short *) (menu + 0x1ab4) = -1;
            ReturnToPreviousMenuWindow_ov002_02156e90(menu);
            return;
        }
        int isBenediction = 0;
        if (*(short *) (menu + 0x1aee) == 0xd1) isBenediction = 1;
        if (*(unsigned char *) (menu + 0x1b88) != 0 || func_020dcbbc(memberList, memberCount, 1, 1, isBenediction)) {
            *(int *) (menu + 0x1a94) = 1;
            RebuildMenuWindowText_ov002_0215b9a4(menu, *(int *) (menu + 0x1a80) & 0xff, 0);
        }
        if (previousCursorIndex != *(short *) (menu + 0x1ab4)) return;
        int isConfirmKeyPressed = g_keyManager.TestKeysPressed(0x601);
        int isEntryTouchedAgain = IsEntryTouchedAgain_0205da38((struct TextWindowManager_0205da38*)(menu + 0xe20), 0x14);
        if ((isConfirmKeyPressed | isEntryTouchedAgain) ? 1 : 0) {
            if (!IsPartyMemberReachable_020dc920(memberList[*(short *) (menu + 0x1ab4)], 1, 1, isBenediction)) return;
            func_ov002_0215b814(menu);
            *(unsigned char *) (menu + 0xed8)          = *(int *) (menu + 0x1a80);
            *(unsigned char *) (menu + 0x1ae9) = memberList[*(short *) (menu + 0x1ab4)];
            PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) gSoundEffectManager_02108760, 1, 0);
            *(unsigned int *) (menu + 0x22ac) &= ~4;
            RebuildMenuWindowText_ov002_0215b9a4(menu, 0x11, 1);
            SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c *) (menu + 0xe20), 0x11, 1);
            SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c *) (menu + 0xe20), 0x14, 1);
            SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c *) (menu + 0xe20), 8, 1);
            SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c *) (menu + 0xe20), 9, 1);
            if (*(short *) (menu + 0x1aee) != -1) {
                if (func_ov002_0215b720(menu, *(short *) (menu + 0x1aee))) {
                    *(int *) (menu + 0x1a88) = 2;
                    return;
                }
                UseFieldAction_ov002_02157d40(menu);
                return;
            }
            char *item = FindItemData_020dedd0((struct ItemTable_0201099c_10 *) (menu + 0x750),
                                                                        *(short *) (menu + 0x1aea));
            if (item != NULL && func_ov002_0215b720(menu, *(short *) (item + 0x14))) {
                *(int *) (menu + 0x1a88) = 2;
                return;
            }
            GameObject *protagonist = GameState::GetInstance()->GetProtagonist();
            if (protagonist != NULL) {
                short targetIndex                                                        = *(signed char *) (menu + 0x1ae9);
                *(short *) (func_02053c6c((unsigned char *) protagonist) + 0x800 + 0xc6) = targetIndex;
            }
            UseFieldItem_ov002_02157634(menu);
        } else if (IsCancelPressed_ov002_02161b48(menu, 1)) {
            if (*(short *) (menu + 0x1aee) != -1) {
                *(int *) (menu + 0x1a80) = 0x12;
                ReturnToMenuWindow_ov002_02156ff0((unsigned char *) menu, 0x14);
                SetCursorTextWindow_0205dee8((struct TextWindowManager_0205dee8 *) (menu + 0xe20), 0x12);
                SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c *) (menu + 0xe20), 0x12, 0);
                *(int *) (menu + 0x1a88) = 1;
                *(int *) (menu + 0x1a80) = 0x12;
                ConfigureMenuCursors_ov002_02161cf0(menu);
            } else {
                ReturnToPreviousMenuWindow_ov002_02156e90(menu);
            }
            *(short *) (menu + 0x1ab4) = -1;
        }
    } else if (step == 2) {
        int lockResult = PollWirelessLock_ov002_0215b7d0(menu);
        if (lockResult > 0) {
            *(unsigned char *) (menu + 0xed8) = *(int *) (menu + 0x1a80);
            if (*(short *) (menu + 0x1aee) != -1) {
                UseFieldAction_ov002_02157d40(menu);
                return;
            }
            GameObject *protagonist = GameState::GetInstance()->GetProtagonist();
            if (protagonist != NULL) {
                short targetIndex                                                        = *(signed char *) (menu + 0x1ae9);
                *(short *) (func_02053c6c((unsigned char *) protagonist) + 0x800 + 0xc6) = targetIndex;
            }
            UseFieldItem_ov002_02157634(menu);
        } else if (lockResult < 0) {
            if (*(short *) (menu + 0x1aee) != -1) {
                *(short *) (menu + 0x1af0) = 0x232d;
                *(short *) (menu + 0x22b8) = 0x232b;
                *(int *) (menu + 0x1a84)  = 0x12;
            } else {
                *(short *) (menu + 0x1af0) = 0x7918;
                *(short *) (menu + 0x22b8) = 0x7919;
                *(int *) (menu + 0x1a84)  = 5;
            }
            *(short *) (menu + 0x1af2)          = -1;
            *(unsigned char *) (menu + 0x22ba) = 1;
            *(int *) (menu + 0x1a80)           = 0x29;
            *(int *) (menu + 0x1a88)           = 0;
        }
    }
}
#else
extern "C" ARM void UpdateTargetListWindow_ov002_02163664(char *menu) {
    int step = *(int *) (menu + 0x1000 + 0xbc0);
    if (step == 0) {
        *(short *) (menu + 0x1b00 + 0xec) = func_ov002_02154f4c((unsigned char *) menu);
        int memberCount                             = *(unsigned char *) (menu + 0x1000 + 0xc6d);
        unsigned char *memberList                = (unsigned char *) (menu + 0x68 + 0x1c00);
        if (*(short *) (menu + 0x1c00 + 0x26) < 0 && *(unsigned char *) (menu + 0x1000 + 0xc84) == 7) {
            memberCount   = *(unsigned char *) (menu + 0x1000 + 0xc73);
            memberList = (unsigned char *) (menu + 0x6e + 0x1c00);
        }
        GameObject *protagonist = GameState::GetInstance()->GetProtagonist();
        if (protagonist != NULL) {
            int isTargetFound = 0;
            short lastTargetIndex   = *(short *) (func_02053c6c((unsigned char *) protagonist) + 0x900 + 0x5e);
            for (int i = 0; i < memberCount; i++) {
                if (lastTargetIndex == memberList[i]) {
                    *(short *) (menu + 0x1b00 + 0xec) = i;
                    isTargetFound                             = 1;
                    break;
                }
            }
            if (!isTargetFound) *(short *) (menu + 0x1b00 + 0xec) = 0;
        }
        if (*(short *) (menu + 0x1c00 + 0x26) != -1) *(short *) (menu + 0x1b00 + 0xec) = 0;
        func_ov002_0215b814(menu);
        SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2 *) (menu + 0x2c8 + 0xc00), 0, 3);
        ConfigureMenuCursors_ov002_02161cf0(menu);
        OpenTargetListWindow_ov002_0215ce94(menu);
        *(int *) (menu + 0x1000 + 0xbc0) += 1;
    } else if (step == 1) {
        *(unsigned int *) (menu + 0x2000 + 0x47c) |= 4;
        short previousCursorIndex = *(short *) (menu + 0x1b00 + 0xec);
        *(short *) (menu + 0x1b00 + 0xec) =
            GetCursorIndex_0205d794((struct Struct_0205c570 *) (menu + 0x2c8 + 0xc00));
        if (previousCursorIndex != *(short *) (menu + 0x1b00 + 0xec)) *(int *) (menu + 0x1000 + 0xbcc) = 1;
        int memberCount              = *(unsigned char *) (menu + 0x1000 + 0xc6d);
        unsigned char *memberList = (unsigned char *) (menu + 0x68 + 0x1c00);
        unsigned char targetScope = *(unsigned char *) (menu + 0x1000 + 0xc84);
        if (targetScope == 7) {
            memberCount   = *(unsigned char *) (menu + 0x1000 + 0xc73);
            memberList = (unsigned char *) (menu + 0x6e + 0x1c00);
        }
        if (targetScope != 7 && !func_020dcc20(memberCount, 0)) {
            *(short *) (menu + 0x1b00 + 0xec) = -1;
            ReturnToPreviousMenuWindow_ov002_02156e90(menu);
            return;
        }
        int isBenediction = 0;
        if (*(short *) (menu + 0x1c00 + 0x26) == 0xd1) isBenediction = 1;
        if (*(unsigned char *) (menu + 0x1000 + 0xcc4) != 0 || func_020dcbbc(memberList, memberCount, 1, 1, isBenediction)) {
            *(int *) (menu + 0x1000 + 0xbcc) = 1;
            RebuildMenuWindowText_ov002_0215b9a4(menu, *(int *) (menu + 0x1000 + 0xbb8) & 0xff, 0);
        }
        if (previousCursorIndex != *(short *) (menu + 0x1b00 + 0xec)) return;
        int isConfirmKeyPressed = g_keyManager.TestKeysPressed(0x601);
        int isEntryTouchedAgain = IsEntryTouchedAgain_0205da38((struct TextWindowManager_0205da38*)(menu + 0x2c8 + 0xc00), 0x14);
        if ((isConfirmKeyPressed | isEntryTouchedAgain) ? 1 : 0) {
            if (!IsPartyMemberReachable_020dc920(memberList[*(short *) (menu + 0x1b00 + 0xec)], 1, 1, isBenediction)) return;
            func_ov002_0215b814(menu);
            *(unsigned char *) (menu + 0xf80)          = *(int *) (menu + 0x1000 + 0xbb8);
            *(unsigned char *) (menu + 0x1000 + 0xc21) = memberList[*(short *) (menu + 0x1b00 + 0xec)];
            PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) gSoundEffectManager_02108760, 1, 0);
            *(unsigned int *) (menu + 0x2000 + 0x47c) &= ~4;
            RebuildMenuWindowText_ov002_0215b9a4(menu, 0x10, 1);
            SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c *) (menu + 0x2c8 + 0xc00), 0x10, 1);
            SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c *) (menu + 0x2c8 + 0xc00), 0x13, 1);
            SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c *) (menu + 0x2c8 + 0xc00), 7, 1);
            SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c *) (menu + 0x2c8 + 0xc00), 8, 1);
            if (*(short *) (menu + 0x1c00 + 0x26) != -1) {
                if (func_ov002_0215b720(menu, *(short *) (menu + 0x1c00 + 0x26))) {
                    *(int *) (menu + 0x1000 + 0xbc0) = 2;
                    return;
                }
                UseFieldAction_ov002_02157d40(menu);
                return;
            }
            char *item = FindItemData_020dedd0((struct ItemTable_0201099c_10 *) (menu + 0x3ec + 0x400),
                                                                        *(short *) (menu + 0x1c00 + 0x22));
            if (item != NULL && func_ov002_0215b720(menu, *(short *) (item + 0x14))) {
                *(int *) (menu + 0x1000 + 0xbc0) = 2;
                return;
            }
            GameObject *protagonist = GameState::GetInstance()->GetProtagonist();
            if (protagonist != NULL) {
                short targetIndex                                                        = *(signed char *) (menu + 0x1c00 + 0x21);
                *(short *) (func_02053c6c((unsigned char *) protagonist) + 0x900 + 0x5e) = targetIndex;
            }
            UseFieldItem_ov002_02157634(menu);
        } else if (IsCancelPressed_ov002_02161b48(menu, 1)) {
            if (*(short *) (menu + 0x1c00 + 0x26) != -1) {
                *(int *) (menu + 0x1000 + 0xbb8) = 0x11;
                ReturnToMenuWindow_ov002_02156ff0((unsigned char *) menu, 0x13);
                SetCursorTextWindow_0205dee8((struct TextWindowManager_0205dee8 *) (menu + 0x2c8 + 0xc00), 0x11);
                SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c *) (menu + 0x2c8 + 0xc00), 0x11, 0);
                *(int *) (menu + 0x1000 + 0xbc0) = 1;
                *(int *) (menu + 0x1000 + 0xbb8) = 0x11;
                ConfigureMenuCursors_ov002_02161cf0(menu);
            } else {
                ReturnToPreviousMenuWindow_ov002_02156e90(menu);
            }
            *(short *) (menu + 0x1b00 + 0xec) = -1;
        }
    } else if (step == 2) {
        int lockResult = PollWirelessLock_ov002_0215b7d0(menu);
        if (lockResult > 0) {
            *(unsigned char *) (menu + 0xf80) = *(int *) (menu + 0x1000 + 0xbb8);
            if (*(short *) (menu + 0x1c00 + 0x26) != -1) {
                UseFieldAction_ov002_02157d40(menu);
                return;
            }
            GameObject *protagonist = GameState::GetInstance()->GetProtagonist();
            if (protagonist != NULL) {
                short targetIndex                                                        = *(signed char *) (menu + 0x1c00 + 0x21);
                *(short *) (func_02053c6c((unsigned char *) protagonist) + 0x900 + 0x5e) = targetIndex;
            }
            UseFieldItem_ov002_02157634(menu);
        } else if (lockResult < 0) {
            if (*(short *) (menu + 0x1c00 + 0x26) != -1) {
                *(short *) (menu + 0x1c00 + 0x28) = 0x232d;
                *(short *) (menu + 0x2400 + 0x88) = 0x232b;
                *(int *) (menu + 0x1000 + 0xbbc)  = 0x11;
            } else {
                *(short *) (menu + 0x1c00 + 0x28) = 0x7918;
                *(short *) (menu + 0x2400 + 0x88) = 0x7919;
                *(int *) (menu + 0x1000 + 0xbbc)  = 5;
            }
            *(short *) (menu + 0x1c00 + 0x2a)          = -1;
            *(unsigned char *) (menu + 0x2000 + 0x48a) = 1;
            *(int *) (menu + 0x1000 + 0xbb8)           = 0x26;
            *(int *) (menu + 0x1000 + 0xbc0)           = 0;
        }
    }
}
#endif
