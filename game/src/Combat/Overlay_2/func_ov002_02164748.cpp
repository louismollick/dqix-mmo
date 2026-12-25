#include "GameState/GameState.h"
#include <globaldefs.h>
#include "Input/Input.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct Struct_ov002_0215624c_11;
struct Struct_ov002_0215624c_15;
struct Struct_ov002_02164748;
struct Struct_ov002_02157d40_7;
struct Struct_ov002_02155960_2;
struct Struct_ov002_02164748_2;
struct Struct_ov002_02164748_3;
struct Struct_ov002_02164748_4;
struct Struct_ov002_02164748_5;
extern "C" void SetNextTextWindowBGLayer_0205de24(struct Struct_ov002_0215624c_11 *windowManager, unsigned char isSubScreen,
                                                                        unsigned char bgIndex);
extern "C" int GetCursorIndex_0205d794(struct Struct_ov002_0215624c_15 *windowManager);
extern "C" int IsEntryTouchedAgain_0205da38(struct Struct_ov002_02164748* windowManager, int arg1);
extern "C" void PlaySoundEffect_0205eaa0(struct Struct_ov002_02157d40_7 *manager, int soundEffectIndex, int handle);
extern "C" int IsCancelPressed_ov002_02161b48(char *menu, int isTouchCancelAllowed);
extern "C" void SetTextWindowPalette_0205deb4(struct Struct_ov002_02155960_2 *windowManager, int windowId, int palette);
extern "C" void SetCursorTextWindow_0205dee8(struct Struct_ov002_02164748_2 *windowManager, int windowId);
extern "C" unsigned char *func_02053c6c(unsigned char *arg0);
extern "C" int CountItemsInHolder_ov002_02157108(void *menu, int holder);
extern "C" GameObject *GetPartyMemberBaseByIndex_0200ff1c(GameState *gameState, int index);
extern "C" void *GetParty_02010828(GameState *gameState);
extern "C" void func_02083834(struct Struct_ov002_02164748_3 *arg0, int arg1);
extern "C" int GetHeldItemCount_02083994(struct Struct_ov002_02164748_4 *memberData, int itemId);
extern "C" void AddItemToBag_020a095c(struct Struct_ov002_02164748_5 *bag, int itemId, int count);
extern "C" void ConfigureMenuCursors_ov002_02161cf0(char *menu);
extern "C" void func_ov002_0215bba8(char *arg0);
extern "C" void RemoveItemFromHolder_ov002_0215a7b4(char *menu, int holderIndex, short itemId, int heldItemIndex, int isConsumableOnly);
extern "C" void RebuildMenuWindowText_ov002_0215b9a4(char *menu, unsigned char windowId, int hasCursorMark);
extern "C" void QueuePartyMemberStatusPacket_ov017_021c9e00(int memberIndex, int updateDeathState, int recalculateStats, int redrawPanels);
extern "C" char gSoundEffectManager_02108760[];

#if defined(jpn)
#define RG(u, j) (j)
#else
#define RG(u, j) (u)
#endif

#define FLAG(m) (**(int **) ((char *) (m) + 0x130) & 1)
#define SLOT(f, i) (*(short *) ((f) + (i) * 2 + 0x400 + 0x54))

// USA: UpdateTargetItemListWindow_ov002_02164748
extern "C" ARM void UpdateTargetItemListWindow_ov002_02164748(char *menu) {
    int step = *(int *) (menu + RG(0x1000 + 0xbc0, 0x1a88));
    if (step == 0) {
        *(short *) (menu + RG(0x1b00 + 0xf4, 0x1abc)) = CountItemsInHolder_ov002_02157108(menu, *(signed char *) (menu + RG(0x1c00 + 0x21, 0x1ae9))) & 7;
        SetNextTextWindowBGLayer_0205de24((struct Struct_ov002_0215624c_11 *) (menu + RG(0x2c8 + 0xc00, 0xe20)), 0, 3);
        SetTextWindowPalette_0205deb4((struct Struct_ov002_02155960_2 *) (menu + RG(0x2c8 + 0xc00, 0xe20)), RG(9, 0xa), 1);
        SetTextWindowPalette_0205deb4((struct Struct_ov002_02155960_2 *) (menu + RG(0x2c8 + 0xc00, 0xe20)), RG(0xd, 0xe), 0);
        ConfigureMenuCursors_ov002_02161cf0(menu);
        *(int *) (menu + RG(0x1000 + 0xbc8, 0x1a90)) = 1;
        func_ov002_0215bba8(menu);
        *(int *) (menu + RG(0x1000 + 0xbc0, 0x1a88)) += 1;
    } else if (step == 1) {
        *(unsigned int *) (menu + RG(0x2000 + 0x47c, 0x22ac)) |= 4;
        short previousCursorIndex = *(short *) (menu + RG(0x1b00 + 0xf4, 0x1abc));
        *(short *) (menu + RG(0x1b00 + 0xf4, 0x1abc)) =
            GetCursorIndex_0205d794((struct Struct_ov002_0215624c_15 *) (menu + RG(0x2c8 + 0xc00, 0xe20)));
        if (previousCursorIndex != *(short *) (menu + RG(0x1b00 + 0xf4, 0x1abc))) return;
        int isConfirmKeyPressed = g_keyManager.TestKeysPressed(0x601);
        int isEntryTouchedAgain = IsEntryTouchedAgain_0205da38((struct Struct_ov002_02164748*)(menu + RG(0x2c8 + 0xc00, 0xe20)), 0x14);
        if ((isConfirmKeyPressed | isEntryTouchedAgain) ? 1 : 0) {
            PlaySoundEffect_0205eaa0((struct Struct_ov002_02157d40_7 *) gSoundEffectManager_02108760, 1, 0);
            GameState *gameState = GameState::GetInstance();
            GameObject *targetMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, *(signed char *) (menu + RG(0x1c00 + 0x21, 0x1ae9)));
            if (targetMember == NULL) return;
            unsigned char *targetMemberData = func_02053c6c((unsigned char *) targetMember);
            GameObject *sourceMember     = GetPartyMemberBaseByIndex_0200ff1c(gameState, *(signed char *) (menu + RG(0x1c00 + 0x20, 0x1ae8)));
            if (sourceMember == NULL && *(signed char *) (menu + RG(0x1c00 + 0x20, 0x1ae8)) != 4) return;
            int isHeldItemCheckNeeded                          = 0;
            short replacedItemId                           = SLOT(targetMemberData, *(short *) (menu + RG(0x1b00 + 0xf4, 0x1abc)));
            *(short *) (menu + RG(0x1c00 + 0x24, 0x1aec)) = replacedItemId;
            if (replacedItemId <= 0) {
                RemoveItemFromHolder_ov002_0215a7b4(menu, *(signed char *) (menu + RG(0x1c00 + 0x20, 0x1ae8)), *(short *) (menu + RG(0x1c00 + 0x22, 0x1aea)),
                                    *(short *) (menu + RG(0x1b00 + 0xe8, 0x1ab0)), 0);
                func_02083834((struct Struct_ov002_02164748_3 *) targetMemberData,
                                                                 *(short *) (menu + RG(0x1c00 + 0x22, 0x1aea)));
                int holderIndex = *(signed char *) (menu + RG(0x1c00 + 0x20, 0x1ae8));
                if (holderIndex == 4) {
                    if (FLAG(targetMember))
                        *(short *) (menu + RG(0x1c00 + 0x28, 0x1af0)) = 0x236b;
                    else
                        *(short *) (menu + RG(0x1c00 + 0x28, 0x1af0)) = 0x236a;
                } else if (holderIndex == *(signed char *) (menu + RG(0x1c00 + 0x21, 0x1ae9))) {
                    if (FLAG(sourceMember))
                        *(short *) (menu + RG(0x1c00 + 0x28, 0x1af0)) = 0x2364;
                    else
                        *(short *) (menu + RG(0x1c00 + 0x28, 0x1af0)) = 0x2363;
                } else {
                    if ((**(int **) ((char *) sourceMember + 0x130) & 1) && FLAG(targetMember))
                        *(short *) (menu + RG(0x1c00 + 0x28, 0x1af0)) = 0x2360;
                    else if (!(**(int **) ((char *) sourceMember + 0x130) & 1U) && FLAG(targetMember))
                        *(short *) (menu + RG(0x1c00 + 0x28, 0x1af0)) = 0x235f;
                    else if ((**(int **) ((char *) sourceMember + 0x130) & 1L) && !FLAG(targetMember))
                        *(short *) (menu + RG(0x1c00 + 0x28, 0x1af0)) = 0x235e;
                    else
                        *(short *) (menu + RG(0x1c00 + 0x28, 0x1af0)) = 0x235b;
                    isHeldItemCheckNeeded = 1;
                }
            } else if (replacedItemId > 0) {
                isHeldItemCheckNeeded = 1;
                if (*(signed char *) (menu + RG(0x1c00 + 0x20, 0x1ae8)) == 4) {
                    void *bag = GetParty_02010828(gameState);
                    RemoveItemFromHolder_ov002_0215a7b4(menu, *(signed char *) (menu + RG(0x1c00 + 0x20, 0x1ae8)), *(short *) (menu + RG(0x1c00 + 0x22, 0x1aea)),
                                        *(short *) (menu + RG(0x1b00 + 0xe8, 0x1ab0)), 0);
                    AddItemToBag_020a095c((struct Struct_ov002_02164748_5 *) bag,
                                                                      *(short *) (menu + RG(0x1c00 + 0x24, 0x1aec)), isHeldItemCheckNeeded);
                    SLOT(targetMemberData, *(short *) (menu + RG(0x1b00 + 0xf4, 0x1abc))) = *(short *) (menu + RG(0x1c00 + 0x22, 0x1aea));
                    if (FLAG(targetMember))
                        *(short *) (menu + RG(0x1c00 + 0x28, 0x1af0)) = 0x236d;
                    else
                        *(short *) (menu + RG(0x1c00 + 0x28, 0x1af0)) = 0x236c;
                } else {
                    GameObject *swapSourceMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, *(signed char *) (menu + RG(0x1c00 + 0x20, 0x1ae8)));
                    if (swapSourceMember == NULL) return;
                    unsigned char *swapSourceData                           = func_02053c6c((unsigned char *) swapSourceMember);
                    SLOT(swapSourceData, *(short *) (menu + RG(0x1b00 + 0xe8, 0x1ab0))) = *(short *) (menu + RG(0x1c00 + 0x24, 0x1aec));
                    SLOT(targetMemberData, *(short *) (menu + RG(0x1b00 + 0xf4, 0x1abc))) = *(short *) (menu + RG(0x1c00 + 0x22, 0x1aea));
                    if (*(signed char *) (menu + RG(0x1c00 + 0x20, 0x1ae8)) == *(signed char *) (menu + RG(0x1c00 + 0x21, 0x1ae9))) {
                        if (FLAG(swapSourceMember))
                            *(short *) (menu + RG(0x1c00 + 0x28, 0x1af0)) = 0x2364;
                        else
                            *(short *) (menu + RG(0x1c00 + 0x28, 0x1af0)) = 0x2363;
                    } else if (FLAG(swapSourceMember) && FLAG(targetMember)) {
                        *(short *) (menu + RG(0x1c00 + 0x28, 0x1af0)) = 0x235d;
                    } else {
                        *(short *) (menu + RG(0x1c00 + 0x28, 0x1af0)) = 0x235c;
                    }
                }
            }
            if (isHeldItemCheckNeeded) {
                int isSameItem = 0;
                int holderIndex  = *(signed char *) (menu + RG(0x1c00 + 0x20, 0x1ae8));
                if (holderIndex != *(signed char *) (menu + RG(0x1c00 + 0x21, 0x1ae9)) &&
                    *(short *) (menu + RG(0x1c00 + 0x22, 0x1aea)) == *(short *) (menu + RG(0x1c00 + 0x24, 0x1aec)))
                    isSameItem = 1;
                if (*(short *) (menu + RG(0x1c00 + 0x22, 0x1aea)) == 0x570a && holderIndex != 4) {
                    short sourceHeldItemCount = GetHeldItemCount_02083994(
                        (struct Struct_ov002_02164748_4 *) func_02053c6c((unsigned char *) sourceMember), 0x570a);
                    if (sourceHeldItemCount == 0 || (sourceHeldItemCount == 1 && isSameItem)) {
                        *(unsigned char *) (*(char **) ((char *) sourceMember + 0x130) + 8) = 0;
                        QueuePartyMemberStatusPacket_ov017_021c9e00(sourceMember->obj3D_.unknown_4_, 0, 0, 1);
                    }
                }
                if (*(short *) (menu + RG(0x1c00 + 0x24, 0x1aec)) == 0x570a) {
                    short targetHeldItemCount = GetHeldItemCount_02083994((struct Struct_ov002_02164748_4 *) targetMemberData, 0x570a);
                    if (targetHeldItemCount == 0 || (targetHeldItemCount == 1 && isSameItem)) {
                        *(unsigned char *) (*(char **) ((char *) targetMember + 0x130) + 8) = 0;
                        QueuePartyMemberStatusPacket_ov017_021c9e00(targetMember->obj3D_.unknown_4_, 0, 0, 1);
                    }
                }
            }
            *(unsigned int *) (menu + RG(0x2000 + 0x47c, 0x22ac)) &= ~4;
            RebuildMenuWindowText_ov002_0215b9a4(menu, *(int *) (menu + RG(0x1000 + 0xbb8, 0x1a80)) & 0xff, 1);
            *(short *) (menu + RG(0x1c00 + 0x2a, 0x1af2))          = -1;
            *(int *) (menu + RG(0x1000 + 0xbb8, 0x1a80))           = RG(0x26, 0x29);
            *(int *) (menu + RG(0x1000 + 0xbbc, 0x1a84))           = 5;
            *(int *) (menu + RG(0x1000 + 0xbc0, 0x1a88))           = 0;
            *(unsigned char *) (menu + RG(0x2000 + 0x478, 0x22a8)) = 1;
        } else if (IsCancelPressed_ov002_02161b48(menu, 1)) {
            *(short *) (menu + RG(0x1b00 + 0xf4, 0x1abc)) = -1;
            *(int *) (menu + RG(0x1000 + 0xbb8, 0x1a80))  = RG(9, 0xa);
            ConfigureMenuCursors_ov002_02161cf0(menu);
            SetTextWindowPalette_0205deb4((struct Struct_ov002_02155960_2 *) (menu + RG(0x2c8 + 0xc00, 0xe20)), RG(9, 0xa), 0);
            SetCursorTextWindow_0205dee8((struct Struct_ov002_02164748_2 *) (menu + RG(0x2c8 + 0xc00, 0xe20)), RG(9, 0xa));
            *(int *) (menu + RG(0x1000 + 0xbc8, 0x1a90)) = 1;
            *(int *) (menu + RG(0x1000 + 0xbcc, 0x1a94)) = 1;
            RebuildMenuWindowText_ov002_0215b9a4(menu, *(int *) (menu + RG(0x1000 + 0xbb8, 0x1a80)) & 0xff, 0);
        }
    }
}
