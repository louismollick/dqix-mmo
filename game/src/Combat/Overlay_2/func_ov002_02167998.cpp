#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Input/Input.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define RG(u, j) (j)
#define OBJ (menu + 0xe20)
#else
#define RG(u, j) (u)
#define OBJ (menu + 0x2c8 + 0xc00)
#endif

class GameState;
struct Struct_ov002_0215624c_11;
struct Struct_ov002_0215624c_15;
struct Struct_ov002_02155960_2;
struct Struct_ov002_02155960_3;
struct Struct_ov002_02155960_4;
struct Struct_ov002_02167998;
struct Struct_ov002_02167998_2;
struct Struct_ov002_02157d40_7;
struct Struct_ov002_02164748;

struct Struct_ov002_02167998_3 {
    int column_0_;
    int row_4_;
};

struct Struct_ov002_02167998_4 {
    unsigned int unknown_0_0_ : 30;
    unsigned int unknown_3_6_ : 1;
    unsigned int unknown_3_7_ : 1;
};

extern "C" int GetProtagonistObjectIndex_020100a8(GameState *gameState);
extern "C" void SetTextWindowVisible_0205def8(struct Struct_ov002_02155960_3 *windowManager, int isVisible, int windowId);
extern "C" void SetNextTextWindowBGLayer_0205de24(struct Struct_ov002_0215624c_11 *windowManager, unsigned char isSubScreen,
                                                                        unsigned char bgIndex);
extern "C" struct Struct_ov002_02155960_4 *FindTextWindow_0205d81c(struct Struct_ov002_02155960_2 *windowManager, int windowId);
extern "C" void GetTextWindowEntryRect_0204c610(struct Struct_ov002_02167998 *textWindow, int entryIndex, short *outX, short *outY, short *outWidth, short *outHeight);
extern "C" void SetTextWindowEntryRect_0204c654(Struct_ov002_02167998_2*, int, short, short, short, short);
extern "C" int GetCursorIndex_0205d794(struct Struct_ov002_0215624c_15 *windowManager);
extern "C" void SetCursorIndex_0205d7a0(unsigned char *windowManager, int index);
extern "C" int IsEntryTouchedAgain_0205da38(struct Struct_ov002_02164748 *windowManager, int arg1);
extern "C" void PlaySoundEffect_0205eaa0(struct Struct_ov002_02157d40_7 *manager, int soundEffectIndex, int handle);
extern "C" int IsCancelPressed_ov002_02161b48(char *menu, int isTouchCancelAllowed);
extern "C" unsigned char *func_02053c6c(unsigned char *arg0);
extern "C" void ConfigureMenuCursors_ov002_02161cf0(void *menu);
extern "C" void OpenTacticsWindows_ov002_0215f6a4(void *menu);
extern "C" void LoadPartyColorContrastColors_ov002_02161a8c(void);
extern "C" void func_ov002_021619b4(int arg0, int arg1, int arg2);
extern "C" void RebuildMenuWindowText_ov002_0215b9a4(void *menu, int windowId, int hasCursorMark);
extern "C" void ReturnToPreviousMenuWindow_ov002_02156e90(void *menu);

extern unsigned char gTacticsHiddenWindowIds_ov002_0216cc98[];
extern char gSoundEffectManager_02108760[];

// USA: UpdateTacticsWindow_ov002_02167998
extern "C" ARM void UpdateTacticsWindow_ov002_02167998(char *menu) {
    unsigned char *windowManager = (unsigned char *) OBJ;
    int previousRow;
    short cursorIndex;
    int isLastRow;
    int isMemberRow;
    GameState *gameState = GameState::GetInstance();
    int step     = *(int *) (menu + RG(0x1bc0, 0x1a88));
    if (step == 0) {
#if !defined(jpn)
        menu[0x1c34] = 0;
#endif
        for (int i = 0; i < 5; i++) {
            SetTextWindowVisible_0205def8((struct Struct_ov002_02155960_3 *) windowManager, 0, gTacticsHiddenWindowIds_ov002_0216cc98[i]);
        }
        menu[RG(0x1c20, 0x1ae8)]               = GetProtagonistObjectIndex_020100a8(gameState);
        *(short *) (menu + RG(0x1c02, 0x1aca)) = 0;
        SetNextTextWindowBGLayer_0205de24((struct Struct_ov002_0215624c_11 *) windowManager, 0, 2);
        ConfigureMenuCursors_ov002_02161cf0(menu);
        OpenTacticsWindows_ov002_0215f6a4(menu);
        (*(int *) (menu + RG(0x1bc0, 0x1a88)))++;
        LoadPartyColorContrastColors_ov002_02161a8c();
#if !defined(jpn)
        func_ov002_021619b4(*(signed char *) (menu + 0x1c20), *(int *) (menu + 0x1a68), *(int *) (menu + 0x1bd8));
#endif
        return;
    }
    if (step != 1) return;
    *(int *) (menu + RG(0x247c, 0x22ac)) |= 4;
    struct Struct_ov002_02155960_4 *listWindow = FindTextWindow_0205d81c((struct Struct_ov002_02155960_2 *) windowManager, RG(0x18, 0x19));
    if (listWindow != 0) {
        short lastRowEntryIndex = *(signed char *) (menu + RG(0x1c73, 0x1b37));
        short entryX, entryY, entryWidth, entryHeight;
        GetTextWindowEntryRect_0204c610((struct Struct_ov002_02167998 *) listWindow, lastRowEntryIndex, &entryX, &entryY, &entryWidth, &entryHeight);
        lastRowEntryIndex += *(signed char *) (menu + RG(0x1c73, 0x1b37)) + 1;
        SetTextWindowEntryRect_0204c654((struct Struct_ov002_02167998_2 *) listWindow, lastRowEntryIndex, entryX, entryY, entryWidth, entryHeight);
        lastRowEntryIndex += *(signed char *) (menu + RG(0x1c73, 0x1b37)) + 1;
        SetTextWindowEntryRect_0204c654((struct Struct_ov002_02167998_2 *) listWindow, lastRowEntryIndex, entryX, entryY, entryWidth, entryHeight);
    }
    int column;
    int row;
    short previousCursorIndex = *(short *) (menu + RG(0x1c02, 0x1aca));
    previousRow         = previousCursorIndex % (*(signed char *) (menu + RG(0x1c73, 0x1b37)) + 1);
    Struct_ov002_02167998_3 *cursorCell = (Struct_ov002_02167998_3 *) (windowManager + 0x6c);
    column        = cursorCell->column_0_;
    row         = cursorCell->row_4_;
    *(short *) (menu + RG(0x1c02, 0x1aca)) = GetCursorIndex_0205d794((struct Struct_ov002_0215624c_15 *) windowManager);
    if (previousCursorIndex != *(short *) (menu + RG(0x1c02, 0x1aca))) {
        if (previousRow == row && row == *(signed char *) (menu + RG(0x1c73, 0x1b37)) && g_touchInput.pressed_ == 0) {
            row--;
            cursorIndex = column * (*(signed char *) (menu + RG(0x1c73, 0x1b37)) + 1) + row;
            SetCursorIndex_0205d7a0(windowManager, cursorIndex);
            *(short *) (menu + RG(0x1c02, 0x1aca)) = cursorIndex;
        }
        menu[RG(0x1c20, 0x1ae8)] = -1;
        if (row < *(signed char *) (menu + RG(0x1c73, 0x1b37))) {
            menu[RG(0x1c20, 0x1ae8)] = *(signed char *) (menu + row + RG(0x1c6e, 0x1b32));
        }
#if defined(jpn)
        RebuildMenuWindowText_ov002_0215b9a4(menu, 0x1b, 0);
        RebuildMenuWindowText_ov002_0215b9a4(menu, 0x1c, 0);
#else
        menu[0x1c34] = 1;
#endif
    }
    isLastRow  = row == *(signed char *) (menu + RG(0x1c73, 0x1b37));
    isMemberRow = !isLastRow;
    SetTextWindowVisible_0205def8((struct Struct_ov002_02155960_3 *) windowManager, isMemberRow, RG(0x1a, 0x1b));
    SetTextWindowVisible_0205def8((struct Struct_ov002_02155960_3 *) windowManager, isMemberRow, RG(0x1b, 0x1c));
    if (previousCursorIndex != *(short *) (menu + RG(0x1c02, 0x1aca))) return;
    int isConfirmKeyPressed = g_keyManager.TestKeysPressed(0x601);
    int isConfirmed = (isConfirmKeyPressed | IsEntryTouchedAgain_0205da38((struct Struct_ov002_02164748 *) OBJ, 0x14)) ? 1 : 0;
    if (isConfirmed) {
        if (row == *(signed char *) (menu + RG(0x1c73, 0x1b37))) {
            PlaySoundEffect_0205eaa0((struct Struct_ov002_02157d40_7 *) gSoundEffectManager_02108760, 1, 0);
            for (int i = 0; i < 5; i++) {
                SetTextWindowVisible_0205def8((struct Struct_ov002_02155960_3 *) windowManager, 1, gTacticsHiddenWindowIds_ov002_0216cc98[i]);
            }
            *(short *) (menu + RG(0x1c02, 0x1aca)) = -1;
            ReturnToPreviousMenuWindow_ov002_02156e90(menu);
            ReturnToPreviousMenuWindow_ov002_02156e90(menu);
            ReturnToPreviousMenuWindow_ov002_02156e90(menu);
            return;
        }
        int memberIndex       = *(signed char *) (menu + RG(0x1c20, 0x1ae8));
        unsigned char *member = (unsigned char *)gameState->GetPartyMemberByIndex(memberIndex);
        if (member == 0) return;
        switch (column) {
        case 0:
            if (memberIndex == GetProtagonistObjectIndex_020100a8(gameState)) return;
            RebuildMenuWindowText_ov002_0215b9a4(menu, *(int *) (menu + RG(0x1bb8, 0x1a80)) & 0xff, 1);
            PlaySoundEffect_0205eaa0((struct Struct_ov002_02157d40_7 *) gSoundEffectManager_02108760, 1, 0);
            *(int *) (menu + RG(0x1bb8, 0x1a80))   = RG(0x19, 0x1a);
            *(int *) (menu + RG(0x1bc0, 0x1a88))   = 0;
            *(short *) (menu + RG(0x1c04, 0x1acc)) = (signed char) *(int *) (func_02053c6c(member) + RG(0x94c, 0x8b4));
            break;
        case 1: {
            struct Struct_ov002_02167998_4 *positionField = (struct Struct_ov002_02167998_4 *) (*(unsigned char **) (member + 0x134) + 0x3c);
            unsigned short position = positionField->unknown_3_6_;
            position++;
            position %= 2;
            positionField->unknown_3_6_ = position;
            RebuildMenuWindowText_ov002_0215b9a4(menu, *(int *) (menu + RG(0x1bb8, 0x1a80)) & 0xff, 0);
            PlaySoundEffect_0205eaa0((struct Struct_ov002_02157d40_7 *) gSoundEffectManager_02108760, 1, 0);
            break;
        }
        case 2: {
            unsigned char *memberData = func_02053c6c(member);
            windowManager[0xb8]        = *(int *) (menu + RG(0x1bb8, 0x1a80));
            *(int *) (menu + RG(0x247c, 0x22ac)) &= ~4;
            PlaySoundEffect_0205eaa0((struct Struct_ov002_02157d40_7 *) gSoundEffectManager_02108760, 1, 0);
            *(int *) (menu + RG(0x1bb8, 0x1a80))   = RG(0x1c, 0x1d);
            *(int *) (menu + RG(0x1bc0, 0x1a88))   = 0;
            *(short *) (menu + RG(0x1c06, 0x1ace)) = memberData[0x56a];
            break;
        }
        }
        return;
    }
    if (IsCancelPressed_ov002_02161b48(menu, 1)) {
        for (int i = 0; i < 5; i++) {
            SetTextWindowVisible_0205def8((struct Struct_ov002_02155960_3 *) windowManager, 1, gTacticsHiddenWindowIds_ov002_0216cc98[i]);
        }
        *(short *) (menu + RG(0x1c02, 0x1aca)) = -1;
        ReturnToPreviousMenuWindow_ov002_02156e90(menu);
        ReturnToPreviousMenuWindow_ov002_02156e90(menu);
        ReturnToPreviousMenuWindow_ov002_02156e90(menu);
    }
}
