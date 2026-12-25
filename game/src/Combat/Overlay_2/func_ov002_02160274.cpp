#include "GameState/GameState.h"
#include "std_library_functions.h"
#include <globaldefs.h>

extern "C" void GetMemberList_ov002_02157480(void *menu, int *memberList);
extern "C" void SetNextTextWindow_ov002_0215be00(void *menu, int windowId, int x, int y);
extern "C" void BuildSkillPointsRemainingWindowText_ov002_021605d4(void *menu, void *buffer, int arg2);
extern "C" void BuildSkillPointsMemberListWindowText_ov002_0216049c(void *menu, void *buffer, int hasFrame);
extern "C" void RebuildMenuWindowText_ov002_0215b9a4(void *menu, int windowId, int hasCursorMark);
#if defined(jpn)
extern "C" void OpenTextWindow_0205d304(void *windowManager, void *text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins);
#else
extern "C" void OpenTextWindow_0205d304(void *windowManager, void *text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#endif
extern "C" unsigned char gSkillPointsWindowIds_ov002_0216c9f9[];

struct Struct_ov002_02155960_2;
struct Struct_ov002_02155960_3;
struct Struct_ov002_02155960_4 {
    char unknown_0_[0xa8];
    short unknown_a8_;
    short unknown_aa_;
    short unknown_ac_;
    short unknown_ae_;
};
extern "C" struct Struct_ov002_02155960_4 *FindTextWindow_0205d81c(struct Struct_ov002_02155960_2 *windowManager, int windowId);
struct Struct_ov002_0215624c_11;
extern "C" void SetNextTextWindowBGLayer_0205de24(struct Struct_ov002_0215624c_11 *windowManager, unsigned char isSubScreen,
                                                                        unsigned char bgIndex);
extern "C" void SetTextWindowPalette_0205deb4(struct Struct_ov002_02155960_2 *windowManager, int windowId, int palette);
extern "C" void SetTextWindowVisible_0205def8(struct Struct_ov002_02155960_3 *windowManager, int isVisible, int windowId);

struct Struct_ov002_02160274 {
    char unknown_0_[0xbd0];
    char *pTextBuffer_bd0_;
};
struct Struct_ov002_02160274_2 {
    char unknown_0_[0xbb8];
    int activeWindowId_bb8_;
};

static inline int inline_ov002_02160274(int arg0) {
    return (arg0 >= 0 && arg0 <= 3) ? 1 : 0;
}
static inline void inline_ov002_02160274_2(struct Struct_ov002_02155960_4 *arg0, short arg1, short arg2) {
    arg0->unknown_ac_ = arg1;
    arg0->unknown_ae_ = arg2;
}

// USA: OpenSkillPointsWindows_ov002_02160274
extern "C" ARM void OpenSkillPointsWindows_ov002_02160274(char *menu) {
    int memberList[4];
    GameState *gameState = GameState::GetInstance();
    GetMemberList_ov002_02157480(menu, memberList);
    int memberCount = 0;
    for (int i = 0; i < 4; i++) {
        if (inline_ov002_02160274(memberList[i]) && GetPartyMemberBaseByIndex_0200ff1c(gameState, memberList[i]) != NULL) {
            memberCount++;
        }
    }
    int var4 = memberCount * 2;
    if (memberCount == 1) var4++;
#if defined(jpn)
    SetNextTextWindow_ov002_0215be00(menu, 0x21, 0x10, (short) (var4 + 10));
    memset(*(char **) (menu + 0x1000 + 0xa98), 0, 0x800);
    BuildSkillPointsRemainingWindowText_ov002_021605d4(menu, *(char **) (menu + 0x1000 + 0xa98), 0);
    OpenTextWindow_0205d304(menu + 0xe20, *(char **) (menu + 0x1000 + 0xa98), 0, 0, 0, 1, 0);

    SetNextTextWindowBGLayer_0205de24((struct Struct_ov002_0215624c_11 *) (menu + 0xe20), 0, 2);
    SetNextTextWindow_ov002_0215be00(menu, *(int *) (menu + 0x1000 + 0xa80) & 0xff, 0x10, 8);
    memset(*(char **) (menu + 0x1000 + 0xa98), 0, 0x800);
    BuildSkillPointsMemberListWindowText_ov002_0216049c(menu, *(char **) (menu + 0x1000 + 0xa98), 0);
    OpenTextWindow_0205d304(menu + 0xe20, *(char **) (menu + 0x1000 + 0xa98), 0, 1, 0, 1, 0);

    SetTextWindowPalette_0205deb4((struct Struct_ov002_02155960_2 *) (menu + 0xe20), 0x21, 0);
    SetTextWindowVisible_0205def8((struct Struct_ov002_02155960_3 *) (menu + 0xe20), 0, 0x2c);
#else
    SetNextTextWindow_ov002_0215be00(menu, 0x20, 0x10, (short) (var4 + 10));
    memset(((struct Struct_ov002_02160274 *) (menu + 0x1000))->pTextBuffer_bd0_, 0, 0x960);
    BuildSkillPointsRemainingWindowText_ov002_021605d4(menu, ((struct Struct_ov002_02160274 *) (menu + 0x1000))->pTextBuffer_bd0_, 0);
    OpenTextWindow_0205d304(menu + 0xec8, ((struct Struct_ov002_02160274 *) (menu + 0x1000))->pTextBuffer_bd0_, 0, 0, 0, 1, 0, 0);

    SetNextTextWindowBGLayer_0205de24((struct Struct_ov002_0215624c_11 *) (menu + 0xec8), 0, 2);
    SetNextTextWindow_ov002_0215be00(menu, ((struct Struct_ov002_02160274_2 *) (menu + 0x1000))->activeWindowId_bb8_ & 0xff, 0x10, 8);
    memset(((struct Struct_ov002_02160274 *) (menu + 0x1000))->pTextBuffer_bd0_, 0, 0x960);
    BuildSkillPointsMemberListWindowText_ov002_0216049c(menu, ((struct Struct_ov002_02160274 *) (menu + 0x1000))->pTextBuffer_bd0_, 0);
    OpenTextWindow_0205d304(menu + 0xec8, ((struct Struct_ov002_02160274 *) (menu + 0x1000))->pTextBuffer_bd0_, 0, 1, 0, 1, 0, 0);

    SetTextWindowPalette_0205deb4((struct Struct_ov002_02155960_2 *) (menu + 0xec8), 0x20, 0);
    SetTextWindowVisible_0205def8((struct Struct_ov002_02155960_3 *) (menu + 0xec8), 0, 0x29);
    struct Struct_ov002_02155960_4 *miscWindow =
        FindTextWindow_0205d81c((struct Struct_ov002_02155960_2 *) (menu + 0xec8), 0x15);
    if (miscWindow != NULL) {
        int x = miscWindow->unknown_ac_ + miscWindow->unknown_a8_;
        for (int i = 0; i < 2; i++) {
            struct Struct_ov002_02155960_4 *window = FindTextWindow_0205d81c(
                (struct Struct_ov002_02155960_2 *) (menu + 0x2c8 + 0xc00), gSkillPointsWindowIds_ov002_0216c9f9[i]);
            if (window != NULL) {
                inline_ov002_02160274_2(window, x, window->unknown_ae_);
            }
        }
    }
    RebuildMenuWindowText_ov002_0215b9a4(menu, ((struct Struct_ov002_02160274_2 *) (menu + 0x1000))->activeWindowId_bb8_ & 0xff, 0);
#endif
}
