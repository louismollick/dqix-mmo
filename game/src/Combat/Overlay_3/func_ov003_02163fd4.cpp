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
    char unknown_476_[0x484 - 0x476];
    short messageId_484_;
    short nextMessageId_486_;
    short activeWindowId_488_;
    short menuCursorTextId_48a_;
    char callUpCursorTextId_48c_[0x49e - 0x48c];
    unsigned char multiplayerRole_49e_;
    char pageIndex_49f_[0x4a3 - 0x49f];
    unsigned char state_4a3_;
    unsigned char step_4a4_;
};

#if defined(jpn)
#define REGION_OFF_354 0x134
#else
#define REGION_OFF_354 0x354
#endif

extern int gSoundEffectManager_02108760;
extern "C" void OpenMenuLayoutWindow_020813ec(void *, int);
struct KeyRepeat_02081f20_2;
extern "C" void ResetKeyRepeat_0208203c(KeyRepeat_02081f20_2*);
extern "C" int GetMenuLayoutWindowFirstSelectableTextId_02080468(void *, int);
extern "C" char * GetResources_0200fb8c(int*);
struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760 *, int, int);
struct MenuLayout_0207fe44;
extern "C" void CloseMenuLayoutWindows_0207fe44(MenuLayout_0207fe44*);
extern "C" int CountCharactersOutsideParty_ov003_02160b84(void *);
extern "C" int func_ov003_02160b50(void *);
extern "C" int IsPattyPavoMenuCancelPressed_ov003_02160a68(Struct_ov003_02154af4_3 *);
extern "C" int func_ov003_02160854(Struct_ov003_02154af4_3 *);
extern "C" void SetMenuLayoutWindowPalette_02080c68(void *, int, int);
extern "C" void SetPattyMenuWindowCursorMark_ov003_02166f80(void*, int, int);

// USA: UpdateRapportalMenu_ov003_02163fd4
extern "C" ARM void UpdateRapportalMenu_ov003_02163fd4(Struct_ov003_02154af4_3 *pattyMenu) {
    unsigned char step = pattyMenu->step_4a4_;
    Struct_ov003_0216201c *menuLayout    = pattyMenu->pMenuLayout_324_;

    if (step == 0) {
        CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44*)menuLayout);
        int roleWindowId    = -1;
        pattyMenu->multiplayerRole_49e_ = func_ov003_02160b50(pattyMenu);
        switch (pattyMenu->multiplayerRole_49e_) {
            case 0: pattyMenu->activeWindowId_488_ = 0x19; break;
            case 1:
                pattyMenu->activeWindowId_488_ = 0x1a;
                roleWindowId        = 0;
                break;
            case 2:
                pattyMenu->activeWindowId_488_ = 0x1b;
                roleWindowId        = 1;
                break;
        }
        OpenMenuLayoutWindow_020813ec(menuLayout, roleWindowId);
        pattyMenu->menuCursorTextId_48a_   = GetMenuLayoutWindowFirstSelectableTextId_02080468(menuLayout, pattyMenu->activeWindowId_488_);
        pattyMenu->currentTextId_474_   = pattyMenu->menuCursorTextId_48a_;
        menuLayout->cursorTextId_36_ = pattyMenu->menuCursorTextId_48a_;
        OpenMenuLayoutWindow_020813ec(menuLayout, pattyMenu->activeWindowId_488_);
        ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)pattyMenu->keyRepeat_308_);
        pattyMenu->step_4a4_ = pattyMenu->step_4a4_ + 1;
        pattyMenu->flags_464_ &= ~0x300;
        *(unsigned char *) (GetResources_0200fb8c((int*)GameState::GetInstance()) + 0x4000 + REGION_OFF_354) = 0xa;
    } else if (step == 1) {
        pattyMenu->pCursorTextId_470_ = &pattyMenu->menuCursorTextId_48a_;
        SetMenuLayoutWindowPalette_02080c68(menuLayout, pattyMenu->activeWindowId_488_, 0);
        short *messageIds = &pattyMenu->messageId_484_;
        if (func_ov003_02160854(pattyMenu) != 0) {
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760 *) &gSoundEffectManager_02108760, 1, 0);
            ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)pattyMenu->keyRepeat_308_);
            pattyMenu->pCursorTextId_470_ = 0;
            switch (pattyMenu->menuCursorTextId_48a_) {
                case 0xa6:
                    if ((int) *((unsigned char *)GetParty_02010828(GameState::GetInstance()) + 0xf7c) > 1) {
                        messageIds[0]        = 3;
                        messageIds[1]        = 4;
                        pattyMenu->state_4a3_  = 0xb;
                        pattyMenu->step_4a4_ = 0;
                    } else {
                        CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44*)menuLayout);
                        messageIds[0]        = 3;
                        pattyMenu->state_4a3_  = 0xb;
                        pattyMenu->step_4a4_ = 2;
                    }
                    break;
                case 0xa7:
                    if (*((unsigned char *)GetParty_02010828(GameState::GetInstance()) + 0xf7c) == 4) {
                        messageIds[0] = 0x14;
                        messageIds[1] = 1;
                    } else {
                        CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44*)menuLayout);
                        pattyMenu->state_4a3_  = 0xd;
                        pattyMenu->step_4a4_ = 0xb;
                    }
                    break;
                case 0xa9:
                    SetPattyMenuWindowCursorMark_ov003_02166f80(pattyMenu, pattyMenu->activeWindowId_488_, 1);
                    if (CountCharactersOutsideParty_ov003_02160b84(pattyMenu) == 0) {
                        pattyMenu->state_4a3_  = 0xe;
                        pattyMenu->step_4a4_ = 0;
                    } else {
                        messageIds[0]        = 0x1f;
                        messageIds[1]        = 1;
                        pattyMenu->step_4a4_ = 2;
                    }
                    break;
                case 0xaa:
                    SetPattyMenuWindowCursorMark_ov003_02166f80(pattyMenu, pattyMenu->activeWindowId_488_, 1);
                    messageIds[0]        = 0x11;
                    pattyMenu->state_4a3_  = 0xc;
                    pattyMenu->step_4a4_ = 0;
                    break;
                case 0xc0:
                case 0xc2:
                    pattyMenu->flags_464_ |= 0x2000;
                    SetPattyMenuWindowCursorMark_ov003_02166f80(pattyMenu, pattyMenu->activeWindowId_488_, 1);
                    messageIds[0] = 0x31;
                    messageIds[1] = 1;
                    break;
                case 0xc1:
                case 0xc3:
                    pattyMenu->flags_464_ |= 0x2000;
                    SetPattyMenuWindowCursorMark_ov003_02166f80(pattyMenu, pattyMenu->activeWindowId_488_, 1);
                    messageIds[0] = 0x32;
                    messageIds[1] = 1;
                    break;
                case 0xa8:
                    pattyMenu->flags_464_ |= 0x2000;
                    SetPattyMenuWindowCursorMark_ov003_02166f80(pattyMenu, pattyMenu->activeWindowId_488_, 1);
                    messageIds[0] = 0x10;
                    messageIds[1] = 1;
                    break;
                case 0xab:
                    pattyMenu->flags_464_ |= 0x2000;
                    SetPattyMenuWindowCursorMark_ov003_02166f80(pattyMenu, pattyMenu->activeWindowId_488_, 1);
                    messageIds[0] = 0x1e;
                    messageIds[1] = 1;
                    break;
                case 0xbb:
                case 0xbc:
                case 0xbd:
                    CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44*)menuLayout);
                    messageIds[0] = 0x2d;
                    break;
            }
            SetMenuLayoutWindowPalette_02080c68(menuLayout, pattyMenu->activeWindowId_488_, 1);
        } else if (IsPattyPavoMenuCancelPressed_ov003_02160a68(pattyMenu) != 0) {
            CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44*)menuLayout);
            messageIds[0] = 0x2d;
        }
    } else if (step == 2) {
        SetPattyMenuWindowCursorMark_ov003_02166f80(pattyMenu, pattyMenu->activeWindowId_488_, 0);
        pattyMenu->step_4a4_ = 1;
    }
}
