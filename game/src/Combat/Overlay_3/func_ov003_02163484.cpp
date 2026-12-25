#include "GameState/GameState.h"
#include <globaldefs.h>

struct Struct_ov003_0216201c {
#if defined(jpn)
    char unknown_0_[0x2a];
#else
    char unknown1_0_[0x36];
#endif
    short cursorTextId_36_;
};

struct Struct_ov003_02154af4_3 {
#if defined(jpn)
    char unknown_0_[0x1f0];
    char keyRepeat_308_[0x20c - 0x1f0];
    Struct_ov003_0216201c *pMenuLayout_324_;
    char unknown_210_[0x28c - 0x210];
#else
    char unknown1_0_[0x308];
    char keyRepeat_308_[0x324 - 0x308];
    Struct_ov003_0216201c *pMenuLayout_324_;
    char unknown_328_[0x464 - 0x328];
#endif
    unsigned int flags_464_;
    char unknown_468_[0x470 - 0x468];
    short *pCursorTextId_470_;
    short currentTextId_474_;
    char unknown_476_[0x480 - 0x476];
    short selectedMemberId_480_;
    char unknown_482_[0x484 - 0x482];
    short messageId_484_;
    short nextMessageId_486_;
    short activeWindowId_488_;
    char menuCursorTextId_48a_[0x494 - 0x48a];
    short partWithCursorTextId_494_;
    char unknown_496_[0x49f - 0x496];
    signed char pageIndex_49f_;
    char unknown_4a0_[0x4a3 - 0x4a0];
    unsigned char state_4a3_;
    unsigned char step_4a4_;
};

struct Struct_ov003_0216253c {
    signed char id_0_0_ : 6;
    char unknown_1_[0x13f - 1];
    unsigned char presetIndex_13f_0_ : 3;
};

#if defined(jpn)
#define REGION_OFF_464 0x28c
#else
#define REGION_OFF_464 0x64 + 0x400
#endif

extern int gSoundEffectManager_02108760;
struct MenuLayout_02081198;
extern "C" void SetMenuLayoutWindowTransparent_02081198(MenuLayout_02081198*, int, int);
struct MenuLayout_02081164;
extern "C" void SetMenuLayoutWindowFrameless_02081164(MenuLayout_02081164*, int, int);
extern "C" void OpenMenuLayoutWindow_020813ec(void *, int);
struct KeyRepeat_02081f20_2;
extern "C" void ResetKeyRepeat_0208203c(KeyRepeat_02081f20_2*);
extern "C" int GetMenuLayoutWindowFirstSelectableTextId_02080468(void *, int);
struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760 *, int, int);
struct MenuLayout_0207fe44;
extern "C" void CloseMenuLayoutWindows_0207fe44(MenuLayout_0207fe44*);
extern "C" Struct_ov003_0216253c * GetPattyMemberByIndex_ov003_02160bd0(void*, int);
extern "C" int IsPattyPavoMenuCancelPressed_ov003_02160a68(Struct_ov003_02154af4_3 *);
extern "C" int func_ov003_02160854(Struct_ov003_02154af4_3 *);
extern "C" void func_ov003_021612c0(Struct_ov003_02154af4_3 *);
extern "C" int UpdatePattyMenuYesNoChoice_ov003_02161344(Struct_ov003_02154af4_3 *);
extern "C" void SetPattyMenuWindowCursorMark_ov003_02166f80(void*, int, int);
extern "C" void OpenPattyMemberListWindow_ov003_02166220(Struct_ov003_02154af4_3 *);
extern "C" void func_ov003_02166184(Struct_ov003_02154af4_3 *);
extern "C" void func_ov003_021668fc(Struct_ov003_02154af4_3 *);

// USA: UpdatePartWithFriendMenu_ov003_02163484
extern "C" ARM void UpdatePartWithFriendMenu_ov003_02163484(Struct_ov003_02154af4_3 *pattyMenu) {
    unsigned char step = pattyMenu->step_4a4_;
    Struct_ov003_0216201c *menuLayout    = pattyMenu->pMenuLayout_324_;

    if (step == 0) {
        pattyMenu->selectedMemberId_480_ = -1;
        pattyMenu->activeWindowId_488_ = 6;
        pattyMenu->currentTextId_474_ = -1;
        if (pattyMenu->partWithCursorTextId_494_ < 0) {
            pattyMenu->partWithCursorTextId_494_ = GetMenuLayoutWindowFirstSelectableTextId_02080468(menuLayout, pattyMenu->activeWindowId_488_);
        }
        menuLayout->cursorTextId_36_ = pattyMenu->partWithCursorTextId_494_;
        SetMenuLayoutWindowTransparent_02081198((MenuLayout_02081198*)menuLayout, 0x18, 1);
        SetMenuLayoutWindowFrameless_02081164((MenuLayout_02081164*)menuLayout, 0x18, 1);
        OpenMenuLayoutWindow_020813ec(menuLayout, 0x18);
        SetPattyMenuWindowCursorMark_ov003_02166f80(pattyMenu, pattyMenu->activeWindowId_488_, 0);
        OpenPattyMemberListWindow_ov003_02166220(pattyMenu);
        ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)pattyMenu->keyRepeat_308_);
        pattyMenu->pCursorTextId_470_ = 0;
        pattyMenu->flags_464_ |= 0x780000;
        if (pattyMenu->flags_464_ & 1) {
            *(unsigned int *) ((int) pattyMenu + REGION_OFF_464) |= 0x800000;
        }
        pattyMenu->step_4a4_ = pattyMenu->step_4a4_ + 1;
    } else if (step == 1) {
        pattyMenu->pCursorTextId_470_ = &pattyMenu->partWithCursorTextId_494_;
        pattyMenu->flags_464_ |= 1;
        func_ov003_02166184(pattyMenu);
        if (pattyMenu->flags_464_ & 0x1000000) {
            pattyMenu->flags_464_ |= 0x780000;
            if (pattyMenu->flags_464_ & 1) {
                *(unsigned int *) ((int) pattyMenu + REGION_OFF_464) |= 0x800000;
            }
        }
        if (func_ov003_02160854(pattyMenu) != 0) {
            int pattyMemberIndex = pattyMenu->partWithCursorTextId_494_ - GetMenuLayoutWindowFirstSelectableTextId_02080468(menuLayout, pattyMenu->activeWindowId_488_);
            pattyMemberIndex += pattyMenu->pageIndex_49f_ * 4;
            Struct_ov003_0216253c *pattyMember = GetPattyMemberByIndex_ov003_02160bd0(pattyMenu, pattyMemberIndex);
            if (pattyMember == 0) {
                return;
            }
            if (pattyMember->id_0_0_ < 0) {
                return;
            }
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760 *) &gSoundEffectManager_02108760, 1, 0);
            ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)pattyMenu->keyRepeat_308_);
            pattyMenu->pCursorTextId_470_ = 0;
            int presetIndex      = pattyMember->presetIndex_13f_0_;
            if (presetIndex == 3) {
                SetPattyMenuWindowCursorMark_ov003_02166f80(pattyMenu, pattyMenu->activeWindowId_488_, 1);
                pattyMenu->messageId_484_  = 0x58;
                pattyMenu->step_4a4_ = 0;
            } else if (presetIndex == 2 || presetIndex == 1 || presetIndex == 4) {
                SetPattyMenuWindowCursorMark_ov003_02166f80(pattyMenu, pattyMenu->activeWindowId_488_, 1);
                pattyMenu->messageId_484_  = 0x57;
                pattyMenu->step_4a4_ = 0;
            } else {
                pattyMenu->selectedMemberId_480_ = pattyMember->id_0_0_;
                SetPattyMenuWindowCursorMark_ov003_02166f80(pattyMenu, pattyMenu->activeWindowId_488_, 1);
                pattyMenu->messageId_484_  = 0x19;
                pattyMenu->step_4a4_ = pattyMenu->step_4a4_ + 1;
                pattyMenu->flags_464_ |= 0x20;
            }
        } else if (IsPattyPavoMenuCancelPressed_ov003_02160a68(pattyMenu) != 0) {
            ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)pattyMenu->keyRepeat_308_);
            pattyMenu->pCursorTextId_470_ = 0;
            CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44*)menuLayout);
            pattyMenu->flags_464_ |= 0x80000;
            pattyMenu->messageId_484_  = 2;
            pattyMenu->state_4a3_  = 1;
            pattyMenu->step_4a4_ = 0;
        }
    } else if (step == 2) {
        func_ov003_021612c0(pattyMenu);
        pattyMenu->step_4a4_ = pattyMenu->step_4a4_ + 1;
    } else if (step == 3) {
        int confirmAnswer = UpdatePattyMenuYesNoChoice_ov003_02161344(pattyMenu);
        if (confirmAnswer != -1) {
            if (confirmAnswer == 1) {
                pattyMenu->messageId_484_  = 0x1a;
                pattyMenu->step_4a4_ = pattyMenu->step_4a4_ + 1;
                pattyMenu->flags_464_ |= 0x20;
            }
        } else {
            CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44*)menuLayout);
            pattyMenu->messageId_484_  = 0x1c;
            pattyMenu->nextMessageId_486_  = 2;
            pattyMenu->state_4a3_  = 1;
            pattyMenu->step_4a4_ = 0;
            pattyMenu->flags_464_ |= 0x80000;
            pattyMenu->step_4a4_ = 0;
        }
    } else if (step == 4) {
        CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44*)menuLayout);
        pattyMenu->flags_464_ |= 0x80000;
        pattyMenu->messageId_484_  = 2;
        pattyMenu->state_4a3_  = 1;
        pattyMenu->step_4a4_ = 0;
        func_ov003_021668fc(pattyMenu);
    } else if (step == 5) {
        CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44*)menuLayout);
        pattyMenu->flags_464_ |= 0x80000;
        pattyMenu->messageId_484_  = 2;
        pattyMenu->state_4a3_  = 1;
        pattyMenu->step_4a4_ = 0;
    } else if (step == 100) {
        func_ov003_021612c0(pattyMenu);
        pattyMenu->step_4a4_ = 0x65;
    } else if (step == 101) {
        int partWithAnswer = UpdatePattyMenuYesNoChoice_ov003_02161344(pattyMenu);
        if (partWithAnswer != -1) {
            if (partWithAnswer == 1) {
                pattyMenu->messageId_484_  = 0x18;
                pattyMenu->step_4a4_ = 0;
            }
        } else {
            pattyMenu->messageId_484_  = 0x1c;
            pattyMenu->nextMessageId_486_  = 2;
            pattyMenu->state_4a3_  = 1;
            pattyMenu->step_4a4_ = 0;
        }
    }
}
