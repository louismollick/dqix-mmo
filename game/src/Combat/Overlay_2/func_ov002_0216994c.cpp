#include <globaldefs.h>
#include "Input/Input.h"

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define RG(u, j) (j)
#define OBJ (menu + 0xe20)
#define APPLY(s, k, t) SetTextWindowText_0205d5d0(s, k, t, 1)
#else
#define RG(u, j) (u)
#define OBJ (menu + 0x2c8 + 0xc00)
#define APPLY(s, k, t) SetTextWindowText_0205d5d0(s, k, t, 1, 0)
#endif

struct Struct_ov002_0215624c_11;
struct Struct_ov002_0215624c_15;
struct Struct_ov002_02155960_2;
struct Struct_ov002_02157d40_7;
struct Struct_ov002_0215bba8_3;

extern "C" int GetSelectedSlotPartyTrick_ov002_0215a9f0(void *menu);
extern "C" char *func_0205ec34();
extern "C" short FindPartyTrickListId_0206e3e8(int flagManager, int trick);
extern "C" void SetNextTextWindowBGLayer_0205de24(struct Struct_ov002_0215624c_11 *windowManager, unsigned char isSubScreen,
                                                                        unsigned char bgIndex);
extern "C" void ConfigureMenuCursors_ov002_02161cf0(char *menu);
extern "C" void OpenPartyTrickListWindow_ov002_021609d4(char *menu);
extern "C" void UpdatePageArrowTouch_ov002_02161b98(char *menu);
extern "C" int GetCursorIndex_0205d794(struct Struct_ov002_0215624c_15 *windowManager);
extern "C" void func_ov002_0215bba8(char *arg0);
struct Struct_ov002_02164748;
extern "C" int IsEntryTouchedAgain_0205da38(struct Struct_ov002_02164748* windowManager, int arg1);
extern "C" int GetPartyTrickListId_ov002_0215a9b4(void *menu, short listIndex);
extern "C" int GetPartyTrickByListId_0206e3d4(int flagManager, int listId);
extern "C" char *FindTextWindow_0205d81c(struct Struct_ov002_02155960_2 *windowManager, int windowId);
extern "C" void PlaySoundEffect_0205eaa0(struct Struct_ov002_02157d40_7 *manager, int soundEffectIndex, int handle);
extern "C" void SetSelectedSlotPartyTrick_ov002_0215a9cc(void *menu, int trick);
extern "C" char *GetMessageWindow_020421a0();
extern "C" void *memset(void *arg0, int arg1, unsigned int arg2);
extern "C" void BuildPartyTricksWindowText_ov002_021607cc(void *menu, void *buffer, int hasFrame);
#if defined(jpn)
struct Struct_ov002_02155960_3;
extern "C" void SetTextWindowVisible_0205def8(struct Struct_ov002_02155960_3 *windowManager, int isVisible, int windowId);
extern "C" int SetTextWindowText_0205d5d0(struct Struct_ov002_0215bba8_3 *, int, int, int);
#else
extern "C" int SetTextWindowText_0205d5d0(struct Struct_ov002_0215bba8_3 *, int, int, int, unsigned char);
#endif
extern "C" void ReturnToPreviousMenuWindow_ov002_02156e90(void *menu);
extern "C" int IsCancelPressed_ov002_02161b48(char *menu, int isTouchCancelAllowed);

extern "C" char gSoundEffectManager_02108760;

struct Struct_ov002_0216994c {
    char unknown_0_[0x68];
    int cursorPage_68_;
};

// USA: UpdatePartyTrickListWindow_ov002_0216994c
extern "C" ARM void UpdatePartyTrickListWindow_ov002_0216994c(char *menu) {
    int step = *(int *) (menu + RG(0x1bc0, 0x1a88));
    if (step == 0) {
        *(unsigned int *) (menu + RG(0x247c, 0x22ac)) &= ~4;
        int currentTrick                    = GetSelectedSlotPartyTrick_ov002_0215a9f0(menu);
        *(short *) (menu + RG(0x1c0c, 0x1ad4)) = FindPartyTrickListId_0206e3e8((int) func_0205ec34(), currentTrick) - 1;
        if (*(short *) (menu + RG(0x1c0c, 0x1ad4)) < 0) {
            *(short *) (menu + RG(0x1c0c, 0x1ad4)) = 0;
        }
        SetNextTextWindowBGLayer_0205de24((struct Struct_ov002_0215624c_11 *) OBJ, 0, 3);
        ConfigureMenuCursors_ov002_02161cf0(menu);
        OpenPartyTrickListWindow_ov002_021609d4(menu);
        *(int *) (menu + RG(0x1bc0, 0x1a88)) += 1;
        return;
    }
    if (step != 1) {
        return;
    }
#if defined(jpn)
    SetTextWindowVisible_0205def8((struct Struct_ov002_02155960_3 *) OBJ, 0, 0x22);
    SetTextWindowVisible_0205def8((struct Struct_ov002_02155960_3 *) OBJ, 0, 0x23);
#endif
    *(unsigned int *) (menu + RG(0x247c, 0x22ac)) |= 4;
    UpdatePageArrowTouch_ov002_02161b98(menu);
    *(short *) (menu + RG(0x1c0c, 0x1ad4)) =
        GetCursorIndex_0205d794((struct Struct_ov002_0215624c_15 *) OBJ);
    struct Struct_ov002_0216994c *windowManager = (struct Struct_ov002_0216994c *) OBJ + 1;
    windowManager--;
    int cursorPage = windowManager->cursorPage_68_;
    if (*(unsigned char *) (menu + RG(0x2484, 0x22b4)) != cursorPage) {
        func_ov002_0215bba8(menu);
    }
    int isConfirmKeyPressed  = g_keyManager.TestKeysPressed(0x601);
    int isEntryTouchedAgain  = IsEntryTouchedAgain_0205da38((struct Struct_ov002_02164748*)OBJ, 0x14);
    int isConfirmed = (isConfirmKeyPressed | isEntryTouchedAgain) ? 1 : 0;
    if (isConfirmed) {
        int trickListId = GetPartyTrickListId_ov002_0215a9b4(menu, *(short *) (menu + RG(0x1c0c, 0x1ad4)));
        int trick  = GetPartyTrickByListId_0206e3d4((int) func_0205ec34(), trickListId);
        int bit  = 1;
        int isSelectable   = bit;
        if (trick >= 0 && *(short *) (menu + RG(0x1c0c, 0x1ad4)) != 0x1f) {
            isSelectable = 0;
            if (*(unsigned int *) (menu + RG(0x2480, 0x22b0)) & (bit << (trick - 1))) {
                isSelectable = bit;
            }
        }
        if (!isSelectable) {
            return;
        }
        *(unsigned int *) (menu + RG(0x247c, 0x22ac)) &= ~4;
        unsigned char *slotWindow = (unsigned char *) FindTextWindow_0205d81c(
            (struct Struct_ov002_02155960_2 *) OBJ, RG(0x21, 0x24));
        if (slotWindow == 0) {
            return;
        }
        PlaySoundEffect_0205eaa0((struct Struct_ov002_02157d40_7 *) &gSoundEffectManager_02108760, 1, 0);
        SetSelectedSlotPartyTrick_ov002_0215a9cc(menu, trick);
        void *buffer = *(void **) (GetMessageWindow_020421a0() + RG(0x5c, 0x28));
        memset(buffer, 0, RG(0x960, 0x800));
        BuildPartyTricksWindowText_ov002_021607cc(menu, buffer, (slotWindow[0xc5] & 2) ? 1 : 0);
        APPLY((struct Struct_ov002_0215bba8_3 *) OBJ, RG(0x21, 0x24), (int) buffer);
        ReturnToPreviousMenuWindow_ov002_02156e90(menu);
        return;
    }
    if (IsCancelPressed_ov002_02161b48(menu, 1)) {
        *(unsigned int *) (menu + RG(0x247c, 0x22ac)) &= ~4;
        *(short *) (menu + RG(0x1c0c, 0x1ad4)) = 0;
        ReturnToPreviousMenuWindow_ov002_02156e90(menu);
    }
}
