#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

struct MenuLayout_0207fe44;
struct KeyRepeat_02081f20_2;
struct SoundEffectManager_02108760;
struct Struct_ov003_02162f40_3;
struct Struct_02018300_3;
struct MenuLayout_02081198;
struct MenuLayout_02081164;
struct Party_02086a04;

struct Struct_ov003_0216201c {
#if defined(jpn)
    char unknown_0_[0x2a];
#else
    char unknown1_0_[0x36];
#endif
    short cursorTextId_36_;
};

struct Struct_ov003_02162f40_4 {
#if defined(jpn)
    char unknown_0_[0x228];
#else
    char unknown1_0_[0x400];
#endif
    unsigned int flags_400_;
};

struct Struct_ov003_02162f40 {
    char unknown_0_[0xf7c];
    unsigned char memberCount_f7c_;
    char unknown_f7d_[0x2c8c - 0xf7d];
    unsigned char pattyMemberCount_2c8c_;
};

struct Struct_ov003_0216253c {
    signed char id_0_0_ : 6;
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
    char menuCursorTextId_48a_[0x490 - 0x48a];
    short vocationCursorTextId_490_;
    short recruitedMemberTextId_492_;
    char partWithCursorTextId_494_[0x49e - 0x494];
    unsigned char multiplayerRole_49e_;
    signed char pageIndex_49f_;
    char unknown_4a0_[0x4a3 - 0x4a0];
    unsigned char state_4a3_;
    unsigned char step_4a4_;
};

static inline Struct_ov003_02162f40 *inline_ov003_02162f40() {
    return (Struct_ov003_02162f40 *) GetParty_02010828(GameState::GetInstance());
}

struct Struct_ov003_02162f40_2 {
    char unknown_0_[0x64];
    Struct_ov003_02162f40_4 unknown_64_;
};

extern "C" void CloseMenuLayoutWindows_0207fe44(MenuLayout_0207fe44 *);
extern "C" void OpenMenuLayoutWindow_020813ec(Struct_ov003_0216201c *, int);
extern "C" int GetMenuLayoutWindowFirstSelectableTextId_02080468(void *, int);
extern "C" void ResetKeyRepeat_0208203c(KeyRepeat_02081f20_2 *);
extern "C" void SetMenuLayoutWindowPalette_02080c68(void *, int, int);
extern "C" int func_ov003_02160854(Struct_ov003_02154af4_3 *);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760 *, int, int);
extern "C" void QueueCompanionCreationTask_ov003_0217e5dc(Struct_ov003_02162f40_3 *, unsigned char);
extern "C" int IsPattyPavoMenuCancelPressed_ov003_02160a68(Struct_ov003_02154af4_3 *);
extern "C" Struct_ov003_0216253c *GetPattyMemberByIndex_ov003_02160bd0(void *, int);
extern "C" void SetMenuLayoutWindowTransparent_02081198(MenuLayout_02081198 *, int, int);
extern "C" void SetMenuLayoutWindowFrameless_02081164(MenuLayout_02081164 *, int, int);
extern "C" void OpenPattyMemberListWindowWithOthers_ov003_02165c9c(Struct_ov003_02154af4_3 *);
extern "C" void SetPattyMenuWindowCursorMark_ov003_02166f80(void *, int, int);
extern "C" int CountCharactersOutsideParty_ov003_02160b84(void *);
extern "C" void func_ov003_021612c0(Struct_ov003_02154af4_3 *);
extern "C" int UpdatePattyMenuYesNoChoice_ov003_02161344(Struct_ov003_02154af4_3 *);
extern "C" void RemovePattyMember_02086a04(Party_02086a04 *, int);
extern "C" int UpdateJoinPattyMember_ov003_02166a90(Struct_ov003_02154af4_3 *, int);
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3 *, int);

extern int gSoundEffectManager_02108760;

// USA: UpdateRecruitFriendMenu_ov003_02162f40
extern "C" ARM void UpdateRecruitFriendMenu_ov003_02162f40(Struct_ov003_02154af4_3 *pattyMenu) {
    unsigned char step = pattyMenu->step_4a4_;
    Struct_ov003_0216201c *menuLayout    = pattyMenu->pMenuLayout_324_;

    if (step == 0) {
        CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44 *) menuLayout);
        OpenMenuLayoutWindow_020813ec(menuLayout, 8);
        pattyMenu->activeWindowId_488_   = 8;
        pattyMenu->vocationCursorTextId_490_   = GetMenuLayoutWindowFirstSelectableTextId_02080468(menuLayout, pattyMenu->activeWindowId_488_);
        pattyMenu->currentTextId_474_   = pattyMenu->vocationCursorTextId_490_;
        menuLayout->cursorTextId_36_ = pattyMenu->vocationCursorTextId_490_;
        OpenMenuLayoutWindow_020813ec(menuLayout, pattyMenu->activeWindowId_488_);
        ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2 *) pattyMenu->keyRepeat_308_);
        pattyMenu->step_4a4_ = pattyMenu->step_4a4_ + 1;
    } else if (step == 1) {
        pattyMenu->pCursorTextId_470_ = &pattyMenu->vocationCursorTextId_490_;
        SetMenuLayoutWindowPalette_02080c68(menuLayout, pattyMenu->activeWindowId_488_, 0);
        if (func_ov003_02160854(pattyMenu) != 0) {
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760 *) &gSoundEffectManager_02108760, 1, 0);
            ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2 *) pattyMenu->keyRepeat_308_);
            pattyMenu->pCursorTextId_470_        = 0;
            unsigned char vocation = pattyMenu->vocationCursorTextId_490_ - 0x25;
            Struct_ov003_02162f40_3 *gameResources  = (Struct_ov003_02162f40_3 *) GetGameResources();
            QueueCompanionCreationTask_ov003_0217e5dc(gameResources, vocation);
            CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44 *) menuLayout);
            pattyMenu->state_4a3_  = 0x10;
            pattyMenu->step_4a4_ = pattyMenu->step_4a4_ + 1;
        } else {
            if (IsPattyPavoMenuCancelPressed_ov003_02160a68(pattyMenu) == 0) {
                return;
            }
            ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2 *) pattyMenu->keyRepeat_308_);
            pattyMenu->pCursorTextId_470_ = 0;
            CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44 *) menuLayout);
            pattyMenu->messageId_484_  = 2;
            pattyMenu->state_4a3_  = 1;
            pattyMenu->step_4a4_ = 0;
        }
    } else if (step == 2) {
        pattyMenu->activeWindowId_488_  = 6;
        pattyMenu->recruitedMemberTextId_492_  = GetMenuLayoutWindowFirstSelectableTextId_02080468(menuLayout, pattyMenu->activeWindowId_488_);
        short firstNameTextId = pattyMenu->recruitedMemberTextId_492_;
        pattyMenu->currentTextId_474_  = firstNameTextId;
        int recruitedMemberIndex       = inline_ov003_02162f40()->pattyMemberCount_2c8c_ - 1;
        pattyMenu->pageIndex_49f_  = recruitedMemberIndex / 4;
        pattyMenu->currentTextId_474_  = pattyMenu->currentTextId_474_ + (recruitedMemberIndex & 3);
        pattyMenu->recruitedMemberTextId_492_  = pattyMenu->currentTextId_474_;
        short rowIndex   = (short) (pattyMenu->recruitedMemberTextId_492_ - firstNameTextId) & 3;
        short pattyMemberIndex   = pattyMenu->pageIndex_49f_ * 4 + rowIndex;
        pattyMenu->selectedMemberId_480_  = -1;
        Struct_ov003_0216253c *pattyMember  = GetPattyMemberByIndex_ov003_02160bd0(pattyMenu, pattyMemberIndex);
        if (pattyMember != NULL) {
            pattyMenu->selectedMemberId_480_ = pattyMember->id_0_0_;
        }
        menuLayout->cursorTextId_36_ = pattyMenu->recruitedMemberTextId_492_;
        CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44 *) menuLayout);
        SetMenuLayoutWindowTransparent_02081198((MenuLayout_02081198 *) menuLayout, 5, 1);
        SetMenuLayoutWindowFrameless_02081164((MenuLayout_02081164 *) menuLayout, 5, 1);
        OpenMenuLayoutWindow_020813ec(menuLayout, 5);
        OpenPattyMemberListWindowWithOthers_ov003_02165c9c(pattyMenu);
        SetPattyMenuWindowCursorMark_ov003_02166f80(pattyMenu, pattyMenu->activeWindowId_488_, 1);
        pattyMenu->flags_464_ |= 0x780000;
        if (pattyMenu->flags_464_ & 1) {
            ((Struct_ov003_02162f40_2 *) pattyMenu)->unknown_64_.flags_400_ |= 0x800000;
        }
        pattyMenu->flags_464_ |= 8;
        pattyMenu->step_4a4_ = pattyMenu->step_4a4_ + 1;
        ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2 *) pattyMenu->keyRepeat_308_);
        pattyMenu->pCursorTextId_470_ = 0;
    } else if (step == 3) {
#if defined(jpn)
        int partyLimit = 4;
        if (pattyMenu->multiplayerRole_49e_ == 1) {
            partyLimit = 3;
        }
#else
        int partyLimit = 4;
#endif
        pattyMenu->messageId_484_  = 0x16;
        pattyMenu->step_4a4_ = 4;
        int memberCount       = inline_ov003_02162f40()->memberCount_f7c_;
        int outsidePartyCount       = CountCharactersOutsideParty_ov003_02160b84(pattyMenu);
        if (memberCount + outsidePartyCount >= partyLimit) {
            return;
        }
        pattyMenu->messageId_484_  = 0x15;
        pattyMenu->step_4a4_ = 5;
    } else if (step == 4) {
        CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44 *) menuLayout);
        pattyMenu->flags_464_ |= 0x80000;
        pattyMenu->messageId_484_  = 2;
        pattyMenu->state_4a3_  = 1;
        pattyMenu->step_4a4_ = 0;
    } else if (step == 5) {
        func_ov003_021612c0(pattyMenu);
        pattyMenu->step_4a4_ = pattyMenu->step_4a4_ + 1;
    } else if (step == 6) {
        int joinAnswer = UpdatePattyMenuYesNoChoice_ov003_02161344(pattyMenu);
        if (joinAnswer != -1) {
            if (joinAnswer == 1) {
                CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44 *) menuLayout);
                pattyMenu->flags_464_ |= 0x80000;
#if defined(jpn)
                int joinPartyLimit = 4;
                if (pattyMenu->multiplayerRole_49e_ == 1) {
                    joinPartyLimit = 3;
                }
#else
                int joinPartyLimit = 4;
#endif
                int currentMemberCount = inline_ov003_02162f40()->memberCount_f7c_;
                int currentOutsidePartyCount = CountCharactersOutsideParty_ov003_02160b84(pattyMenu);
                if (currentMemberCount + currentOutsidePartyCount < joinPartyLimit) {
                    pattyMenu->flags_464_ |= 0xa;
                    pattyMenu->messageId_484_  = 8;
                    pattyMenu->step_4a4_ = 10;
                } else {
                    pattyMenu->messageId_484_  = 5;
                    pattyMenu->nextMessageId_486_  = 2;
                    pattyMenu->state_4a3_  = 1;
                    pattyMenu->step_4a4_ = 0;
                }
            }
        } else {
            CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44 *) menuLayout);
            pattyMenu->flags_464_ |= 0x80000;
            pattyMenu->flags_464_ |= 8;
            pattyMenu->messageId_484_  = 0x5a;
            pattyMenu->nextMessageId_486_  = 2;
            pattyMenu->state_4a3_  = 1;
            pattyMenu->step_4a4_ = 0;
        }
    } else if (step == 7) {
        pattyMenu->state_4a3_  = 7;
        pattyMenu->step_4a4_ = 0;
        RemovePattyMember_02086a04((Party_02086a04 *) inline_ov003_02162f40(), (signed char) pattyMenu->selectedMemberId_480_);
    } else if (step == 10) {
        if (UpdateJoinPattyMember_ov003_02166a90(pattyMenu, pattyMenu->selectedMemberId_480_) == 0) {
            return;
        }
        GameObject *protagonist = GameState::GetInstance()->GetProtagonist();
        if (protagonist != NULL) {
            DisablePlayerControl_020397cc((Struct_02018300_3 *) protagonist, 1);
        }
        pattyMenu->step_4a4_ = 7;
    } else if (step == 100) {
        func_ov003_021612c0(pattyMenu);
        pattyMenu->step_4a4_ = 101;
    } else if (step == 101) {
        int recruitAnswer = UpdatePattyMenuYesNoChoice_ov003_02161344(pattyMenu);
        if (recruitAnswer != -1) {
            if (recruitAnswer == 1) {
                pattyMenu->messageId_484_  = 0x13;
                pattyMenu->flags_464_ |= 2;
                pattyMenu->step_4a4_ = 0;
            }
        } else {
            pattyMenu->messageId_484_  = 0x12;
            pattyMenu->nextMessageId_486_  = 2;
            pattyMenu->state_4a3_  = 1;
            pattyMenu->step_4a4_ = 0;
        }
    }
}
