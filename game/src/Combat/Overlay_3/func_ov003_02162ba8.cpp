#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Combat/CombatantRecovery.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct MenuLayout_02081198;
struct MenuLayout_02081164;
struct KeyRepeat_02081f20_2;
struct SoundEffectManager_02108760;
struct MenuLayout_0207fe44;

struct Struct_ov003_02162ba8 {
#if defined(jpn)
    unsigned char unknown_0_[0x228];
#else
    unsigned char unknown1_0_[0x400];
#endif
    unsigned int flags_400_;
};
struct Struct_ov003_02162ba8_2 {
    unsigned char unknown_0_[0x64];
    Struct_ov003_02162ba8 unknown_64_;
};
struct Struct_ov003_02162ba8_3 {
    unsigned char unknown_0_[0x56b];
    unsigned char unknown_56b_0_ : 4;
    unsigned char presetIndex_56b_4_ : 4;
};

static inline void inline_02000c9c_10(Struct_ov003_02162ba8 *arg0) {
    arg0->flags_400_ |= 0x800000;
}

extern "C" void SetMenuLayoutWindowTransparent_02081198(MenuLayout_02081198 *, int, int);
extern "C" void SetMenuLayoutWindowFrameless_02081164(MenuLayout_02081164 *, int, int);
extern "C" void OpenMenuLayoutWindow_020813ec(void *, int);
extern "C" int GetMenuLayoutWindowFirstSelectableTextId_02080468(void *, int);
extern "C" void ResetKeyRepeat_0208203c(KeyRepeat_02081f20_2 *);
extern "C" void OpenDropOffMemberListWindow_ov003_02165888(unsigned char *, int);
extern "C" void SetNameTextSizes_ov003_02160794(unsigned char *);
extern "C" int func_ov003_02160854(unsigned char *);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760 *, int, int);
extern "C" int func_ov003_02161544(void *);
extern "C" void CloseMenuLayoutWindows_0207fe44(MenuLayout_0207fe44 *);
extern "C" int IsPattyPavoMenuCancelPressed_ov003_02160a68(unsigned char *);
extern "C" unsigned char *func_02053c6c(unsigned char *);
extern "C" void ResetPartyFollowTrails_ov003_02161480(unsigned char *);
extern "C" void func_ov003_02166f40(unsigned char *);

extern int gSoundEffectManager_02108760;

#if defined(jpn)
#define RO(o) ((o) >= 0x464 ? (o) - 0x1d8 : (o) - 0x118)
#define RO_36 0x2a
#else
#define RO(o) (o)
#define RO_36 0x36
#endif

// USA: UpdateDropOffFriendMenu_ov003_02162ba8
extern "C" ARM void UpdateDropOffFriendMenu_ov003_02162ba8(unsigned char *pattyMenu) {
    GameState *gameState       = GameState::GetInstance();
    unsigned char step = pattyMenu[RO(0x4a4)];
    void *menuLayout            = *(void **) (pattyMenu + RO(0x324));
    short *messageIds           = (short *) (pattyMenu + RO(0x84 + 0x400));

    if (step == 0) {
        *(short *) (pattyMenu + RO(0x482)) = -1;
        *(short *) (pattyMenu + RO(0x488)) = 0x13;
        SetMenuLayoutWindowTransparent_02081198((MenuLayout_02081198 *) menuLayout, 0x12, 1);
        SetMenuLayoutWindowFrameless_02081164((MenuLayout_02081164 *) menuLayout, 0x12, 1);
        OpenMenuLayoutWindow_020813ec(menuLayout, 0x12);
        *(short *) (pattyMenu + RO(0x48e))                = GetMenuLayoutWindowFirstSelectableTextId_02080468(menuLayout, *(short *) (pattyMenu + RO(0x488)));
        *(short *) (pattyMenu + RO(0x474))                = *(short *) (pattyMenu + RO(0x48e));
        *(short *) ((unsigned char *) menuLayout + RO_36) = *(short *) (pattyMenu + RO(0x48e));
        ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2 *) (pattyMenu + RO(0x308)));
        *(int *) (pattyMenu + RO(0x470)) = 0;
        OpenDropOffMemberListWindow_ov003_02165888(pattyMenu, 1);
        *(unsigned int *) (pattyMenu + RO(0x464)) |= 0x580000;
        if (*(unsigned int *) (pattyMenu + RO(0x464)) & 1) {
            ((Struct_ov003_02162ba8_2 *) pattyMenu)->unknown_64_.flags_400_ |= 0x800000;
        }
        pattyMenu[RO(0x4a4)]++;
    } else if (step == 1) {
        SetNameTextSizes_ov003_02160794(pattyMenu);
        *(short **) (pattyMenu + RO(0x470)) = (short *) (pattyMenu + RO(0x8e + 0x400));
        if (*(unsigned int *) (pattyMenu + RO(0x464)) & 0x1000000) {
            *(unsigned int *) (pattyMenu + RO(0x464)) |= 0x580000;
            if (*(unsigned int *) (pattyMenu + RO(0x464)) & 1) {
                ((Struct_ov003_02162ba8_2 *) pattyMenu)->unknown_64_.flags_400_ |= 0x800000;
            }
            OpenDropOffMemberListWindow_ov003_02165888(pattyMenu, 1);
        }
        if (func_ov003_02160854(pattyMenu) != 0) {
            short cursorRow = *(short *) (pattyMenu + RO(0x48e)) - GetMenuLayoutWindowFirstSelectableTextId_02080468(menuLayout, *(short *) (pattyMenu + RO(0x488)));
            if (pattyMenu[RO(0x4ad)] <= cursorRow) return;
            *(short *) (pattyMenu + RO(0x482)) = (pattyMenu + cursorRow)[RO(0x4a9)];
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760 *) &gSoundEffectManager_02108760, 1, 0);
            ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2 *) (pattyMenu + RO(0x308)));
            *(int *) (pattyMenu + RO(0x470)) = 0;
            if (func_ov003_02161544(pattyMenu) == 0) {
                CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44 *) menuLayout);
                *(unsigned int *) (pattyMenu + RO(0x464)) |= 0x80000;
                messageIds[0]       = 0x49;
                messageIds[1]       = 2;
                pattyMenu[RO(0x4a3)] = 1;
                pattyMenu[RO(0x4a4)] = 0;
            } else {
                CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44 *) menuLayout);
                *(unsigned int *) (pattyMenu + RO(0x464)) |= 0x80000;
                pattyMenu[RO(0x4a4)]++;
            }
        } else {
            if (IsPattyPavoMenuCancelPressed_ov003_02160a68(pattyMenu) == 0) return;
            ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2 *) (pattyMenu + RO(0x308)));
            *(int *) (pattyMenu + RO(0x470)) = 0;
            CloseMenuLayoutWindows_0207fe44((MenuLayout_0207fe44 *) menuLayout);
            *(unsigned int *) (pattyMenu + RO(0x464)) |= 0x80000;
            messageIds[0]       = 2;
            pattyMenu[RO(0x4a3)] = 1;
            pattyMenu[RO(0x4a4)] = 0;
        }
    } else if (step == 2) {
        unsigned char savedState = pattyMenu[RO(0x4a3)];
        pattyMenu[RO(0x4a3)]         = 0x10;
        GameObject *partyMember       = GetPartyMemberBaseByIndex_0200ff1c(gameState, *(short *) (pattyMenu + RO(0x482)));
        if (partyMember == 0) return;
        unsigned char *memberData = func_02053c6c((unsigned char *) partyMember);
        pattyMenu[RO(0x4a3)]      = savedState;
        int hasHeldItem            = (*(short *) (memberData + 0x454) > 0);
        if (partyMember->unknown_ac_.unknown_84_->unknown_0_ & 1) {
            messageIds[0]       = 0xc;
            messageIds[1]       = 2;
            pattyMenu[RO(0x4a3)] = 1;
            pattyMenu[RO(0x4a4)] = 0;
        } else {
            int presetIndex = ((Struct_ov003_02162ba8_3 *) memberData)->presetIndex_56b_4_;
            if (presetIndex == 2 || presetIndex == 4) {
                messageIds[0] = 0x54;
                if (hasHeldItem != 0) messageIds[1] = 0xe;
                pattyMenu[RO(0x4a4)] = 5;
            } else if (presetIndex == 3) {
                messageIds[0] = 0x55;
                if (hasHeldItem != 0) messageIds[1] = 0x1f;
                pattyMenu[RO(0x4a4)] = 5;
            } else {
                messageIds[0]       = 0xb;
                pattyMenu[RO(0x4a3)] = 8;
                pattyMenu[RO(0x4a4)] = 0;
                ResetPartyFollowTrails_ov003_02161480(pattyMenu);
                *(unsigned int *) (pattyMenu + RO(0x464)) |= 0x202;
            }
        }
        *(unsigned int *) (pattyMenu + RO(0x464)) |= 0x10;
    } else if (step == 5) {
        ResetPartyFollowTrails_ov003_02161480(pattyMenu);
        func_ov003_02166f40(pattyMenu);
        messageIds[0]       = 2;
        pattyMenu[RO(0x4a3)] = 1;
        pattyMenu[RO(0x4a4)] = 0;
    }
}
