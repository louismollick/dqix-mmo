#include "GameState/GameState.h"
#include <globaldefs.h>
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
struct Struct_ov003_0216201c {
    char unknown_0_[0x2a];
    short cursorTextId_36_;
};

struct Struct_ov003_02154af4_3 {
    char unknown_0_[0x1f0];
    char keyRepeat_308_[0x20c - 0x1f0];
    Struct_ov003_0216201c *pMenuLayout_324_;
    char unknown_210_[0x28c - 0x210];
    unsigned int flags_464_;
    char unknown_290_[0x298 - 0x290];
#else
struct Struct_ov003_0216201c {
    char unknown_0_[0x36];
    short cursorTextId_36_;
};

struct Struct_ov003_02154af4_3 {
    char unknown_0_[0x308];
    char keyRepeat_308_[0x324 - 0x308];
    Struct_ov003_0216201c *pMenuLayout_324_;
    char unknown_328_[0x464 - 0x328];
    unsigned int flags_464_;
    char unknown_468_[0x470 - 0x468];
#endif
    short *pCursorTextId_470_;
    short currentTextId_474_;
    char unknown_476_[0x480 - 0x476];
    short selectedMemberId_480_;
    char unknown_482_[0x484 - 0x482];
    short messageId_484_;
    short nextMessageId_486_;
    short activeWindowId_488_;
    char menuCursorTextId_48a_[0x48c - 0x48a];
    short callUpCursorTextId_48c_;
    char unknown_48e_[0x49f - 0x48e];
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

extern int gSoundEffectManager_02108760;
extern "C" unsigned int *func_020d6c00();
struct MenuLayout_02081198;
extern "C" void SetMenuLayoutWindowTransparent_02081198(MenuLayout_02081198*, int, int);
struct MenuLayout_02081164;
extern "C" void SetMenuLayoutWindowFrameless_02081164(MenuLayout_02081164*, int, int);
extern "C" void OpenMenuLayoutWindow_020813ec(void *, int);
extern "C" void OpenPattyMemberListWindowWithOthers_ov003_02165c9c(Struct_ov003_02154af4_3 *);
struct KeyRepeat_02081f20_2;
extern "C" void ResetKeyRepeat_0208203c(KeyRepeat_02081f20_2*);
extern "C" int GetMenuLayoutWindowFirstSelectableTextId_02080468(void *, int);
extern "C" void SetGlobalFlags_020466e4(unsigned int *, unsigned int);
extern "C" void func_ov003_02165bd8(Struct_ov003_02154af4_3 *);
extern "C" void func_ov003_02161438(void*);
extern "C" int func_ov003_02160854(Struct_ov003_02154af4_3 *);
extern "C" int func_ov003_021614e8(int);
struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760 *, int, int);
struct MenuLayout_0207fe44;
extern "C" void CloseMenuLayoutWindows_0207fe44(MenuLayout_0207fe44*);
extern "C" Struct_ov003_0216253c * GetPattyMemberByIndex_ov003_02160bd0(void*, int);
extern "C" int *func_0202ae18();
extern "C" int IsLocalWirelessOn_0202b7d8(int *);
extern "C" int IsNotLocalWirelessGuest_0202c508(int *);
extern "C" void func_ov017_02195540(unsigned char *);
extern "C" int CountCharactersOutsideParty_ov003_02160b84(void *);
extern "C" int IsPattyPavoMenuCancelPressed_ov003_02160a68(Struct_ov003_02154af4_3 *);
extern "C" void func_ov003_021612c0(Struct_ov003_02154af4_3 *);
extern "C" int UpdatePattyMenuYesNoChoice_ov003_02161344(Struct_ov003_02154af4_3 *);
extern "C" void ResetPartyFollowTrails_ov003_02161480(Struct_ov003_02154af4_3 *);
extern "C" int UpdateCallUpPattyMember_ov003_021669f0(Struct_ov003_02154af4_3 *);

// USA: UpdateCallUpFriendMenu_ov003_0216253c
extern "C" ARM void UpdateCallUpFriendMenu_ov003_0216253c(Struct_ov003_02154af4_3 *pattyMenu) {
    Struct_ov003_0216201c *menuLayout    = pattyMenu->pMenuLayout_324_;
    unsigned int *globalFlags  = func_020d6c00();
    unsigned char step = pattyMenu->step_4a4_;

    if (step == 0) {
        pattyMenu->selectedMemberId_480_   = -1;
        pattyMenu->pageIndex_49f_   = 0;
        pattyMenu->activeWindowId_488_   = 6;
        pattyMenu->callUpCursorTextId_48c_   = -1;
        pattyMenu->currentTextId_474_   = pattyMenu->callUpCursorTextId_48c_;
        menuLayout->cursorTextId_36_ = pattyMenu->callUpCursorTextId_48c_;
        SetMenuLayoutWindowTransparent_02081198((MenuLayout_02081198*)menuLayout, 0x15, 1);
        SetMenuLayoutWindowFrameless_02081164((MenuLayout_02081164*)menuLayout, 0x15, 1);
        OpenMenuLayoutWindow_020813ec(menuLayout, 0x15);
        OpenPattyMemberListWindowWithOthers_ov003_02165c9c(pattyMenu);
        ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)pattyMenu->keyRepeat_308_);
        pattyMenu->pCursorTextId_470_ = 0;
        pattyMenu->flags_464_ |= 0x780000;
        if (pattyMenu->flags_464_ & 1) {
            pattyMenu->flags_464_ |= 0x800000;
        }
        pattyMenu->step_4a4_ = pattyMenu->step_4a4_ + 1;
    } else if (step == 1) {
        pattyMenu->messageId_484_ = 0x48;
        pattyMenu->flags_464_ |= 2;
        pattyMenu->step_4a4_ = 4;
    } else if (step == 4) {
        pattyMenu->selectedMemberId_480_   = -1;
        pattyMenu->pageIndex_49f_   = 0;
        pattyMenu->activeWindowId_488_   = 6;
        pattyMenu->callUpCursorTextId_48c_   = GetMenuLayoutWindowFirstSelectableTextId_02080468(menuLayout, pattyMenu->activeWindowId_488_);
        pattyMenu->currentTextId_474_   = pattyMenu->callUpCursorTextId_48c_;
        menuLayout->cursorTextId_36_ = pattyMenu->callUpCursorTextId_48c_;
        SetMenuLayoutWindowTransparent_02081198((MenuLayout_02081198*)menuLayout, 0x15, 1);
        SetMenuLayoutWindowFrameless_02081164((MenuLayout_02081164*)menuLayout, 0x15, 1);
        OpenMenuLayoutWindow_020813ec(menuLayout, 0x15);
        OpenPattyMemberListWindowWithOthers_ov003_02165c9c(pattyMenu);
        pattyMenu->flags_464_ |= 0x780000;
        if (pattyMenu->flags_464_ & 1) {
            pattyMenu->flags_464_ |= 0x800000;
        }
        ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)pattyMenu->keyRepeat_308_);
        pattyMenu->pCursorTextId_470_  = 0;
        pattyMenu->step_4a4_ = pattyMenu->step_4a4_ + 1;
        SetGlobalFlags_020466e4(globalFlags, 0x40);
        pattyMenu->flags_464_ |= 0x400;
    } else if (step == 5) {
        pattyMenu->pCursorTextId_470_ = &pattyMenu->callUpCursorTextId_48c_;
        pattyMenu->flags_464_ |= 1;
        func_ov003_02165bd8(pattyMenu);
        if (pattyMenu->flags_464_ & 0x1000000) {
            pattyMenu->flags_464_ |= 0x780000;
            if (pattyMenu->flags_464_ & 1) {
                pattyMenu->flags_464_ |= 0x800000;
            }
        }
        int pattyMemberIndex = pattyMenu->callUpCursorTextId_48c_ - 0x15 + pattyMenu->pageIndex_49f_ * 4;
        func_ov003_02161438(pattyMenu);
        if (func_ov003_02160854(pattyMenu) != 0) {
            if (pattyMemberIndex == *((unsigned char *)GetParty_02010828(GameState::GetInstance()) + 0x2000 + 0xc8c)) {
                if (func_ov003_021614e8((int) pattyMenu) != 0) {
                    return;
                }
                PlaySoundEffect_0205eaa0((SoundEffectManager_02108760 *) &gSoundEffectManager_02108760, 1, 0);
                ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)pattyMenu->keyRepeat_308_);
                pattyMenu->pCursorTextId_470_ = 0;
                CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44*)menuLayout);
                pattyMenu->flags_464_ |= 0x80000;
                pattyMenu->messageId_484_  = 0x4d;
                pattyMenu->step_4a4_ = 100;
                pattyMenu->flags_464_ |= 0x800;
            }
            Struct_ov003_0216253c *pattyMember = GetPattyMemberByIndex_ov003_02160bd0(pattyMenu, pattyMemberIndex);
            if (pattyMember == NULL) {
                return;
            }
            int pattyMemberId = pattyMember->id_0_0_;
            if (pattyMemberId < 0) {
                return;
            }
            pattyMenu->selectedMemberId_480_ = pattyMemberId;
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760 *) &gSoundEffectManager_02108760, 1, 0);
            ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)pattyMenu->keyRepeat_308_);
            pattyMenu->pCursorTextId_470_ = 0;
            CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44*)menuLayout);
            pattyMenu->flags_464_ |= 0x80000;
            pattyMenu->flags_464_ |= 8;
            unsigned char *gameResources = (unsigned char *) GetGameResources();
            int *wireless           = func_0202ae18();
            if (IsLocalWirelessOn_0202b7d8(wireless) != 0 && IsNotLocalWirelessGuest_0202c508(wireless) != 0) {
                func_ov017_02195540(gameResources);
            }
            int memberCount = *((unsigned char *)GetParty_02010828(GameState::GetInstance()) + 0xf7c);
            int outsidePartyCount = CountCharactersOutsideParty_ov003_02160b84(pattyMenu);
            if (memberCount + outsidePartyCount == 4) {
                CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44*)menuLayout);
                pattyMenu->flags_464_ |= 0x80000;
                pattyMenu->messageId_484_  = 6;
                pattyMenu->nextMessageId_486_  = 2;
                pattyMenu->state_4a3_  = 1;
                pattyMenu->step_4a4_ = 0;
            } else {
                int presetIndex = pattyMember->presetIndex_13f_0_;
                if (presetIndex == 2 || presetIndex == 4) {
                    pattyMenu->messageId_484_  = 0x52;
                    pattyMenu->step_4a4_ = 9;
                    pattyMenu->flags_464_ |= 2;
                    pattyMenu->flags_464_ |= 0x8000;
                } else if (presetIndex == 3) {
                    pattyMenu->messageId_484_  = 0x53;
                    pattyMenu->step_4a4_ = 9;
                    pattyMenu->flags_464_ |= 2;
                    pattyMenu->flags_464_ |= 0x8000;
                } else {
                    pattyMenu->messageId_484_  = 0x3d;
                    pattyMenu->step_4a4_ = 8;
                    pattyMenu->flags_464_ |= 2;
                    pattyMenu->flags_464_ |= 0x8000;
                }
            }
            pattyMenu->flags_464_ |= 0x800;
        } else {
            if (IsPattyPavoMenuCancelPressed_ov003_02160a68(pattyMenu) == 0) {
                return;
            }
            CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44*)menuLayout);
            pattyMenu->flags_464_ |= 0x80000;
            pattyMenu->messageId_484_  = 2;
            pattyMenu->state_4a3_  = 1;
            pattyMenu->step_4a4_ = 0;
            pattyMenu->flags_464_ |= 0x800;
        }
    } else if (step == 6) {
        func_ov003_021612c0(pattyMenu);
        pattyMenu->step_4a4_ = pattyMenu->step_4a4_ + 1;
    } else if (step == 7) {
        int dropOffAnswer = UpdatePattyMenuYesNoChoice_ov003_02161344(pattyMenu);
        if (dropOffAnswer != -1) {
            if (dropOffAnswer == 1) {
                pattyMenu->messageId_484_  = 7;
                pattyMenu->state_4a3_  = 3;
                pattyMenu->step_4a4_ = 0;
                pattyMenu->flags_464_ |= 0x100;
            }
        } else {
            pattyMenu->selectedMemberId_480_  = -1;
            pattyMenu->messageId_484_  = 4;
            pattyMenu->step_4a4_ = 4;
            pattyMenu->flags_464_ &= ~8;
        }
    } else if (step == 8) {
        ResetPartyFollowTrails_ov003_02161480(pattyMenu);
        pattyMenu->step_4a4_ = 10;
    } else if (step == 9) {
        ResetPartyFollowTrails_ov003_02161480(pattyMenu);
        pattyMenu->step_4a4_ = 11;
    } else if (step == 10) {
        if (UpdateCallUpPattyMember_ov003_021669f0(pattyMenu) != 0) {
            pattyMenu->state_4a3_  = 7;
            pattyMenu->step_4a4_ = 0;
        }
    } else if (step == 11) {
        if (UpdateCallUpPattyMember_ov003_021669f0(pattyMenu) != 0) {
            pattyMenu->state_4a3_  = 1;
            pattyMenu->messageId_484_  = 2;
            pattyMenu->step_4a4_ = 0;
        }
    } else if (step == 100) {
        func_ov003_021612c0(pattyMenu);
        pattyMenu->step_4a4_ = pattyMenu->step_4a4_ + 1;
    } else if (step == 101) {
        int recruitAnswer = UpdatePattyMenuYesNoChoice_ov003_02161344(pattyMenu);
        if (recruitAnswer != -1) {
            if (recruitAnswer == 1) {
                pattyMenu->messageId_484_  = 0x4e;
                pattyMenu->state_4a3_  = 4;
                pattyMenu->step_4a4_ = 0;
                pattyMenu->flags_464_ |= 2;
            }
        } else {
            if (*((unsigned char *)GetParty_02010828(GameState::GetInstance()) + 0x2000 + 0xc8c) == 0) {
                pattyMenu->step_4a4_ = 0;
            } else {
                pattyMenu->messageId_484_  = 4;
                pattyMenu->step_4a4_ = 4;
            }
        }
    }
}
