#include "GameState/GameState.h"
#include <globaldefs.h>

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif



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
    char unknown_476_[0x484 - 0x476];
    short messageId_484_;
    short nextMessageId_486_;
    short activeWindowId_488_;
    short menuCursorTextId_48a_;
    char callUpCursorTextId_48c_[0x49f - 0x48c];
    signed char pageIndex_49f_;
    char unknown_4a0_[0x4a3 - 0x4a0];
    unsigned char state_4a3_;
    unsigned char step_4a4_;
    char unknown_4a5_[0x4a9 - 0x4a5];
    unsigned char listedMemberIndices_4a9_[4];
    unsigned char listedMemberCount_4ad_;
};

extern int gSoundEffectManager_02108760;
extern "C" void OpenMenuLayoutWindow_020813ec(void *, int);
struct KeyRepeat_02081f20_2;
extern "C" void ResetKeyRepeat_0208203c(KeyRepeat_02081f20_2*);
extern "C" int GetMenuLayoutWindowFirstSelectableTextId_02080468(void *, int);
struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760 *, int, int);
struct MenuLayout_0207fe44;
extern "C" void CloseMenuLayoutWindows_0207fe44(MenuLayout_0207fe44*);
extern "C" int CountCharactersOutsideParty_ov003_02160b84(void *);
extern "C" int IsPattyPavoMenuCancelPressed_ov003_02160a68(Struct_ov003_02154af4_3 *);
extern "C" int func_ov003_02160854(Struct_ov003_02154af4_3 *);
extern "C" void GetPattyMemberLimit_ov003_02160c58(Struct_ov003_02154af4_3 *, short *, short *);
extern "C" void SetMenuLayoutWindowPalette_02080c68(void *, int, int);
extern "C" void *func_0205ec34();
extern "C" unsigned char *func_02053c6c(unsigned char *);
extern "C" int GetOwnPartyOrder_02011494(char*, void*);
extern "C" void SetFlag_0206df6c(void *, unsigned char *, int, int);
extern "C" int func_0206dfb0(int, unsigned char *, int);
extern "C" int HasLearnedSkillEntry_02083b00(unsigned char *, int);
extern "C" void LearnSkillEntry_02083acc(unsigned char *, int);
extern "C" void QueuePartyMemberStatusPacket_ov017_021c9e00(int, int, int, int);
extern "C" void func_ov017_021ccfd0(int);

// USA: UpdatePartyPlanningMenu_ov003_0216201c
extern "C" ARM void UpdatePartyPlanningMenu_ov003_0216201c(Struct_ov003_02154af4_3 *pattyMenu) {
    GameState *gameState        = GameState::GetInstance();
    unsigned char *party    = (unsigned char *)GetParty_02010828(gameState);
    unsigned char *flagManager  = (unsigned char *) func_0205ec34();
    unsigned char *firstMemberData = func_02053c6c((unsigned char *) gameState->GetPartyMemberByIndex(0));
    unsigned char step  = pattyMenu->step_4a4_;
    Struct_ov003_0216201c *menuLayout     = pattyMenu->pMenuLayout_324_;

    if (step == 0) {
        CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44*)menuLayout);
        pattyMenu->activeWindowId_488_ = 0x1e;
        if (*((unsigned char *)GetParty_02010828(GameState::GetInstance()) + 0xf7c) == 1) {
            pattyMenu->activeWindowId_488_ = 0x1d;
        }
        pattyMenu->menuCursorTextId_48a_   = GetMenuLayoutWindowFirstSelectableTextId_02080468(menuLayout, pattyMenu->activeWindowId_488_);
        pattyMenu->currentTextId_474_   = pattyMenu->menuCursorTextId_48a_;
        menuLayout->cursorTextId_36_ = pattyMenu->menuCursorTextId_48a_;
        OpenMenuLayoutWindow_020813ec(menuLayout, pattyMenu->activeWindowId_488_);
        ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)pattyMenu->keyRepeat_308_);
        pattyMenu->pCursorTextId_470_  = 0;
        pattyMenu->step_4a4_ = pattyMenu->step_4a4_ + 1;
        pattyMenu->flags_464_ &= ~0x300;
    } else if (step == 1) {
        pattyMenu->pCursorTextId_470_ = &pattyMenu->menuCursorTextId_48a_;
        SetMenuLayoutWindowPalette_02080c68(menuLayout, pattyMenu->activeWindowId_488_, 0);
        if (func_ov003_02160854(pattyMenu) != 0) {
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760 *) &gSoundEffectManager_02108760, 1, 0);
            ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)pattyMenu->keyRepeat_308_);
            pattyMenu->pCursorTextId_470_ = 0;
            switch (pattyMenu->menuCursorTextId_48a_) {
                case 0xb4:
                case 0xb7:
                    int characterCount = CountCharactersOutsideParty_ov003_02160b84(pattyMenu);
                    characterCount += party[0xf7c];
                    if (characterCount == 4) {
                        pattyMenu->messageId_484_ = 6;
                        pattyMenu->nextMessageId_486_ = 2;
                    } else if (*((unsigned char *)GetParty_02010828(GameState::GetInstance()) + 0x2000 + 0xc8c) == 0) {
                        CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44*)menuLayout);
                        pattyMenu->state_4a3_  = 2;
                        pattyMenu->step_4a4_ = 0;
                    } else {
                        CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44*)menuLayout);
                        pattyMenu->messageId_484_  = 0x4c;
                        pattyMenu->state_4a3_  = 2;
                        pattyMenu->step_4a4_ = 4;
                    }
                    break;
                case 0xb8: {
                    int orderCount           = GetOwnPartyOrder_02011494((char*)GameState::GetInstance(), &pattyMenu->listedMemberIndices_4a9_);
                    pattyMenu->listedMemberCount_4ad_       = orderCount;
                    unsigned char listedMemberCount = pattyMenu->listedMemberCount_4ad_;
                    unsigned char i;
                    unsigned char *memberIndexCursor = pattyMenu->listedMemberIndices_4a9_;
                    for (i = 0; i < listedMemberCount - 1; i++) {
                        if (*memberIndexCursor == 0) {
                            *memberIndexCursor   = memberIndexCursor[1];
                            memberIndexCursor[1] = 0;
                        }
                        memberIndexCursor++;
                    }
                    short pattyMemberLimit;
                    short freeSlotCount;
                    pattyMenu->listedMemberCount_4ad_ = pattyMenu->listedMemberCount_4ad_ - 1;
                    GetPattyMemberLimit_ov003_02160c58(pattyMenu, &pattyMemberLimit, &freeSlotCount);
                    if (*((unsigned char *)GetParty_02010828(GameState::GetInstance()) + 0xf7c) == 1) {
                        pattyMenu->messageId_484_ = 0x10;
                        pattyMenu->nextMessageId_486_ = 2;
                    } else if (freeSlotCount == 0) {
                        pattyMenu->messageId_484_ = 0x45;
                        pattyMenu->nextMessageId_486_ = 2;
                    } else {
                        CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44*)menuLayout);
                        pattyMenu->messageId_484_  = 0xa;
                        pattyMenu->state_4a3_  = 3;
                        pattyMenu->step_4a4_ = 0;
                    }
                    break;
                }
                case 0xbe:
                case 0xbf: {
                    short recruitLimit;
                    short recruitableCount;
                    GetPattyMemberLimit_ov003_02160c58(pattyMenu, &recruitLimit, &recruitableCount);
                    recruitableCount = recruitableCount - (party[0xf7c] - 1);
                    if (recruitableCount > 0) {
                        CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44*)menuLayout);
                        pattyMenu->state_4a3_ = 4;
                        pattyMenu->messageId_484_ = 0x13;
                        pattyMenu->flags_464_ |= 2;
                        pattyMenu->step_4a4_ = 0;
                    } else {
                        pattyMenu->messageId_484_ = 0x17;
                        pattyMenu->nextMessageId_486_ = 2;
                    }
                    break;
                }
                case 0xb5:
                case 0xb9:
                    if (*((unsigned char *)GetParty_02010828(GameState::GetInstance()) + 0x2000 + 0xc8c) != 0) {
                        CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44*)menuLayout);
                        pattyMenu->state_4a3_ = 5;
                        pattyMenu->pageIndex_49f_ = 0;
                        SetFlag_0206df6c(flagManager, flagManager + 0x8c, 0x785, 1);
                        pattyMenu->messageId_484_  = 0x1d;
                        pattyMenu->step_4a4_ = 0x64;
                    } else {
                        pattyMenu->messageId_484_ = 0x1b;
                        pattyMenu->nextMessageId_486_ = 2;
                    }
                    break;
                case 0xb6:
                case 0xba:
                    CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44*)menuLayout);
                    if (func_0206dfb0((int) flagManager, flagManager + 0x8c, 0x784) != 0 && firstMemberData != 0 &&
                        HasLearnedSkillEntry_02083b00(firstMemberData, 0x11e) == 0)
                    {
                        pattyMenu->messageId_484_ = 0x59;
                        if (firstMemberData != 0) {
                            LearnSkillEntry_02083acc(firstMemberData, 0x11e);
                        }
                        QueuePartyMemberStatusPacket_ov017_021c9e00(0, 0, 0, 0);
                        func_ov017_021ccfd0(0);
                    } else {
                        pattyMenu->messageId_484_ = 0x44;
                    }
                    break;
            }
            SetMenuLayoutWindowPalette_02080c68(menuLayout, pattyMenu->activeWindowId_488_, 1);
        } else if (IsPattyPavoMenuCancelPressed_ov003_02160a68(pattyMenu) != 0) {
            CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44*)menuLayout);
            if (func_0206dfb0((int) flagManager, flagManager + 0x8c, 0x784) != 0 && firstMemberData != 0 &&
                HasLearnedSkillEntry_02083b00(firstMemberData, 0x11e) == 0)
            {
                pattyMenu->messageId_484_ = 0x59;
                if (firstMemberData != 0) {
                    LearnSkillEntry_02083acc(firstMemberData, 0x11e);
                }
                QueuePartyMemberStatusPacket_ov017_021c9e00(0, 0, 0, 0);
                func_ov017_021ccfd0(0);
            } else {
                pattyMenu->messageId_484_ = 0x44;
            }
        }
    }
}
