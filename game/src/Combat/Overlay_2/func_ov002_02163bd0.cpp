#include "GameState/GameState.h"
#include <globaldefs.h>
#include "Input/Input.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define REGIONAL_OFFSET(jp, us) jp
enum { Enum_ov002_02163bd0_13 = 0xe, Enum_ov002_02163bd0_38 = 0x29 };
#else
#define REGIONAL_OFFSET(jp, us) us
enum { Enum_ov002_02163bd0_13 = 0xd, Enum_ov002_02163bd0_38 = 0x26 };
#endif

struct TextWindowManager_0205de24_2;
struct Struct_0205c570;
struct TextWindowManager_0205da38;
struct SoundEffectManager_02108760;
struct TextWindowManager_0205d81c;
struct TextWindowManager_0205dee8;
struct TextWindowManager_0205def8;
struct Party_02048150;
struct ItemBag_0207cf30_3;
struct ItemBag_02061c04_23;
struct ItemBag_0207cf30_4;
struct PartyMemberData_02083994;
struct ItemTable_0201099c_10;
extern "C" int func_ov002_02154f4c(unsigned char *arg0);
extern "C" void *func_02053c6c(unsigned char *arg0);
extern "C" void SetNextTextWindowBGLayer_0205de24(struct TextWindowManager_0205de24_2 *windowManager, unsigned char isSubScreen,
                                                                        unsigned char bgIndex);
extern "C" int GetCursorIndex_0205d794(struct Struct_0205c570 *windowManager);
extern "C" int func_020dcc20(int arg0, int arg1);
extern "C" void *GetParty_02010828(GameState *gameState);
extern "C" int IsInParty_02086ef0(struct Party_02048150 *party, int objectIndex);
extern "C" void SetTextWindowVisible_0205def8(struct TextWindowManager_0205def8 *windowManager, int isVisible, int windowId);
extern "C" int IsTextWindowTouched_0205df38(void *windowManager, int windowId);
extern "C" int func_020dcbbc(unsigned char *arg0, int arg1, int arg2, int arg3, int arg4);
extern "C" void SetTextWindowPalette_0205deb4(struct TextWindowManager_0205d81c *windowManager, int windowId, int palette);
extern "C" int IsEntryTouchedAgain_0205da38(struct TextWindowManager_0205da38* windowManager, int arg1);
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760 *manager, int soundEffectIndex, int handle);
extern "C" int GetBagItemCount_020a0b3c(struct ItemBag_0207cf30_3 *bag, int itemId);
extern "C" int RemoveItemFromBag_020a0a08(ItemBag_02061c04_23*, int, int);
extern "C" int AddItemToBag_020a095c(struct ItemBag_0207cf30_4 *bag, int itemId, signed char count);
extern "C" int GetHeldItemCount_02083994(struct PartyMemberData_02083994 *memberData, int itemId);
extern "C" int IsPartyMemberReachable_020dc920(int memberIndex, int isWirelessStatusChecked, int isPairedZoneAllowed, int isBenediction);
extern "C" int *func_0202ae18(void);
extern "C" int IsLocalWirelessOn_0202b7d8(int *wireless);
extern "C" char *FindItemData_020dedd0(struct ItemTable_0201099c_10 *itemTable, int itemId);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState *gameState);
extern "C" void SetCursorTextWindow_0205dee8(struct TextWindowManager_0205dee8 *windowManager, int windowId);
extern "C" int IsCancelPressed_ov002_02161b48(char *menu, int isTouchCancelAllowed);
extern "C" void func_ov002_0215b814(char *arg0);
extern "C" void ConfigureMenuCursors_ov002_02161cf0(char *menu);
extern "C" void OpenItemTransferTargetWindow_ov002_0215d654(char *menu);
extern "C" void ReturnToPreviousMenuWindow_ov002_02156e90(void *menu);
extern "C" void RebuildMenuWindowText_ov002_0215b9a4(char *menu, unsigned char windowId, int hasCursorMark);
extern "C" void RemoveItemFromHolder_ov002_0215a7b4(char *menu, int holderIndex, short itemId, int heldItemIndex, int isConsumableOnly);
extern "C" void LoadFieldMenuItemSortList_ov002_0215b2c8(char *menu);
extern "C" void SetItemTransferRequestState_ov002_0216bfd4(char *menu, int requestState);
extern "C" void QueuePartyMemberStatusPacket_ov017_021c9e00(int memberIndex, int updateDeathState, int recalculateStats, int redrawPanels);
extern "C" char gSoundEffectManager_02108760[];

#define L(base) ((base) + REGIONAL_OFFSET(0xe20, 0x2c8 + 0xc00))

// USA: UpdateItemTransferTargetWindow_ov002_02163bd0
extern "C" ARM void UpdateItemTransferTargetWindow_ov002_02163bd0(char *menu) {
    GameState *gameState = GameState::GetInstance();
    int step     = *(int *) (menu + 0x1000 + REGIONAL_OFFSET(0xa88, 0xbc0));
    if (step == 0) {
        *(short *) (menu + REGIONAL_OFFSET(0x1a00 + 0xb6, 0x1b00 + 0xee)) = func_ov002_02154f4c((unsigned char *) menu);
        if (gameState->GetProtagonist() != NULL) {
            int i;
            for (i = 0; i <= *(unsigned char *) (menu + 0x1000 + REGIONAL_OFFSET(0xb31, 0xc6d)); i++) {
                GameObject *member = gameState->GetPartyMemberByIndex(*(unsigned char *) (menu + i + 0x1000 + REGIONAL_OFFSET(0xb2c, 0xc68)));
                if (member != NULL && *(int *) ((char *) member + REGIONAL_OFFSET(0x1b8, 0x1c4)) != 0) {
                    int j;
                    for (j = i; j <= *(unsigned char *) (menu + 0x1000 + REGIONAL_OFFSET(0xb31, 0xc6d)); j++) {
                        *(unsigned char *) (menu + j + 0x1000 + REGIONAL_OFFSET(0xb2c, 0xc68)) = *(unsigned char *) (menu + REGIONAL_OFFSET(0x32c + 0x1800, 0x68 + 0x1c00) + (j + 1));
                        *(unsigned char *) (menu + REGIONAL_OFFSET(0x32c + 0x1800, 0x68 + 0x1c00) + (j + 1)) = 0xff;
                    }
                    (*(unsigned char *) (menu + REGIONAL_OFFSET(0x31 + 0x1b00, 0x6d + 0x1c00)))--;
                }
            }
            int lastTargetObjectIndex = *(short *) ((char *) func_02053c6c((unsigned char *) gameState->GetProtagonist()) + REGIONAL_OFFSET(0x800 + 0xc6, 0x900 + 0x5e));
            int partyListIndex;
            for (partyListIndex = 0; partyListIndex <= *(unsigned char *) (menu + 0x1000 + REGIONAL_OFFSET(0xb31, 0xc6d)); partyListIndex++) {
                if (lastTargetObjectIndex == *(unsigned char *) (menu + partyListIndex + 0x1000 + REGIONAL_OFFSET(0xb2c, 0xc68))) {
                    *(short *) (menu + REGIONAL_OFFSET(0x1a00 + 0xb6, 0x1b00 + 0xee)) = partyListIndex;
                    break;
                }
            }
        }
        func_ov002_0215b814(menu);
        *(unsigned char *) (menu + 0x1000 + REGIONAL_OFFSET(0xae9, 0xc21)) =
            *(unsigned char *) (menu + *(short *) (menu + REGIONAL_OFFSET(0x1a00 + 0xb6, 0x1b00 + 0xee)) + 0x1000 + REGIONAL_OFFSET(0xb2c, 0xc68));
        SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2 *) L(menu), 0, 3);
        ConfigureMenuCursors_ov002_02161cf0(menu);
        OpenItemTransferTargetWindow_ov002_0215d654(menu);
        *(int *) (menu + 0x1000 + REGIONAL_OFFSET(0xa88, 0xbc0)) += 1;
    } else if (step == 1) {
        *(unsigned int *) (menu + 0x2000 + REGIONAL_OFFSET(0x2ac, 0x47c)) |= 4;
        int previousCursorIndex = *(short *) (menu + REGIONAL_OFFSET(0x1a00 + 0xb6, 0x1b00 + 0xee));
        *(short *) (menu + REGIONAL_OFFSET(0x1a00 + 0xb6, 0x1b00 + 0xee)) =
            GetCursorIndex_0205d794((struct Struct_0205c570 *) L(menu));
        if (previousCursorIndex != *(short *) (menu + REGIONAL_OFFSET(0x1a00 + 0xb6, 0x1b00 + 0xee))) *(int *) (menu + 0x1000 + REGIONAL_OFFSET(0xa94, 0xbcc)) = 1;
        if (*(short *) (menu + REGIONAL_OFFSET(0x1a00 + 0xb6, 0x1b00 + 0xee)) < *(unsigned char *) (menu + 0x1000 + REGIONAL_OFFSET(0xb31, 0xc6d))) {
            *(unsigned char *) (menu + 0x1000 + REGIONAL_OFFSET(0xae9, 0xc21)) =
                *(unsigned char *) (menu + *(short *) (menu + REGIONAL_OFFSET(0x1a00 + 0xb6, 0x1b00 + 0xee)) + 0x1000 + REGIONAL_OFFSET(0xb2c, 0xc68));
        } else {
            *(unsigned char *) (menu + 0x1000 + REGIONAL_OFFSET(0xae9, 0xc21)) = 4;
        }
        if (!func_020dcc20(*(unsigned char *) (menu + 0x1000 + REGIONAL_OFFSET(0xb31, 0xc6d)), 1)) {
            *(short *) (menu + REGIONAL_OFFSET(0x1a00 + 0xb6, 0x1b00 + 0xee))        = -1;
            *(signed char *) (menu + 0x1000 + REGIONAL_OFFSET(0xae9, 0xc21)) = -1;
            ReturnToPreviousMenuWindow_ov002_02156e90(menu);
            return;
        }
        int isItemWindowTouched = 0;
        if (!IsInParty_02086ef0((struct Party_02048150 *) GetParty_02010828(gameState),
                               *(signed char *) (menu + REGIONAL_OFFSET(0x1a00 + 0xe9, 0x1c00 + 0x21))) &&
            *(signed char *) (menu + REGIONAL_OFFSET(0x1a00 + 0xe9, 0x1c00 + 0x21)) != 4)
        {
            SetTextWindowVisible_0205def8((struct TextWindowManager_0205def8 *) L(menu), isItemWindowTouched, Enum_ov002_02163bd0_13);
        } else {
            SetTextWindowVisible_0205def8((struct TextWindowManager_0205def8 *) L(menu), 1, Enum_ov002_02163bd0_13);
            if (IsTextWindowTouched_0205df38(L(menu), Enum_ov002_02163bd0_13)) isItemWindowTouched = 1;
        }
        if (*(unsigned char *) (menu + 0x1000 + REGIONAL_OFFSET(0xb88, 0xcc4)) != 0 ||
            func_020dcbbc((unsigned char *) (menu + REGIONAL_OFFSET(0x32c + 0x1800, 0x68 + 0x1c00)),
                                                  *(unsigned char *) (menu + 0x1000 + REGIONAL_OFFSET(0xb31, 0xc6d)), 0, 0, 0))
        {
            *(int *) (menu + 0x1000 + REGIONAL_OFFSET(0xa94, 0xbcc)) = 1;
            RebuildMenuWindowText_ov002_0215b9a4(menu, *(int *) (menu + 0x1000 + REGIONAL_OFFSET(0xa80, 0xbb8)), 0);
        }
        SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c *) L(menu), Enum_ov002_02163bd0_13, 1);
        if (previousCursorIndex != *(short *) (menu + REGIONAL_OFFSET(0x1a00 + 0xb6, 0x1b00 + 0xee))) return;
        int isConfirmKeyPressed = g_keyManager.TestKeysPressed(0x601);
        int isEntryTouchedAgain = IsEntryTouchedAgain_0205da38((struct TextWindowManager_0205da38*)(L(menu)), 0x14);
        if (((isConfirmKeyPressed | isEntryTouchedAgain) ? 1 : 0) || isItemWindowTouched) {
            GameObject *protagonist = gameState->GetProtagonist();
            if (protagonist != NULL) {
                int targetIndex = *(signed char *) (menu + REGIONAL_OFFSET(0x1a00 + 0xe9, 0x1c00 + 0x21));
                *(short *) ((char *) func_02053c6c((unsigned char *) protagonist) + REGIONAL_OFFSET(0x800 + 0xc6, 0x900 + 0x5e)) = targetIndex;
            }
            if (*(signed char *) (menu + REGIONAL_OFFSET(0x1a00 + 0xe9, 0x1c00 + 0x21)) == 4) {
                PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) gSoundEffectManager_02108760, 1, 0);
                *(unsigned int *) (menu + 0x2000 + REGIONAL_OFFSET(0x2ac, 0x47c)) &= ~4;
                if (*(signed char *) (menu + REGIONAL_OFFSET(0x1a00 + 0xe8, 0x1c00 + 0x20)) == 4) {
                    void *bag = GetParty_02010828(GameState::GetInstance());
                    int count     = GetBagItemCount_020a0b3c((struct ItemBag_0207cf30_3 *) bag,
                                                                               *(short *) (menu + REGIONAL_OFFSET(0x1a00 + 0xea, 0x1c00 + 0x22)));
                    RemoveItemFromBag_020a0a08((struct ItemBag_02061c04_23 *) bag, *(short *) (menu + REGIONAL_OFFSET(0x1a00 + 0xea, 0x1c00 + 0x22)), (signed char)count);
                    AddItemToBag_020a095c((struct ItemBag_0207cf30_4 *) bag,
                                                                      *(short *) (menu + REGIONAL_OFFSET(0x1a00 + 0xea, 0x1c00 + 0x22)), count);
                    *(short *) (menu + REGIONAL_OFFSET(0x1a00 + 0xf0, 0x1c00 + 0x28)) = 0x236e;
                } else {
                    GameState *gameState = GameState::GetInstance();
                    void *bag     = GetParty_02010828(gameState);
                    char *sourceMember       = (char *)GetPartyMemberBaseByIndex_0200ff1c(gameState, *(signed char *) (menu + REGIONAL_OFFSET(0x1a00 + 0xe8, 0x1c00 + 0x20)));
                    if (sourceMember != NULL) {
                        RemoveItemFromHolder_ov002_0215a7b4(menu, *(signed char *) (menu + REGIONAL_OFFSET(0x1a00 + 0xe8, 0x1c00 + 0x20)), *(short *) (menu + REGIONAL_OFFSET(0x1a00 + 0xea, 0x1c00 + 0x22)),
                                            *(short *) (menu + REGIONAL_OFFSET(0x1a00 + 0xb0, 0x1b00 + 0xe8)), 0);
                        AddItemToBag_020a095c((struct ItemBag_0207cf30_4 *) bag,
                                                                          *(short *) (menu + REGIONAL_OFFSET(0x1a00 + 0xea, 0x1c00 + 0x22)), 1);
#if !defined(jpn)
                        LoadFieldMenuItemSortList_ov002_0215b2c8(menu);
#endif
                        if (**(int **) (sourceMember + 0x130) & 1) {
                            *(short *) (menu + REGIONAL_OFFSET(0x1a00 + 0xf0, 0x1c00 + 0x28)) = 0x2362;
                        } else {
                            *(short *) (menu + REGIONAL_OFFSET(0x1a00 + 0xf0, 0x1c00 + 0x28)) = 0x2361;
                        }
                        if (*(short *) (menu + REGIONAL_OFFSET(0x1a00 + 0xea, 0x1c00 + 0x22)) == 0x570a &&
                            GetHeldItemCount_02083994(
                                (struct PartyMemberData_02083994 *) func_02053c6c((unsigned char *) sourceMember), 0x570a) == 0)
                        {
                            *(unsigned char *) (*(char **) (sourceMember + 0x130) + 8) = 0;
                            QueuePartyMemberStatusPacket_ov017_021c9e00(*(short *) (sourceMember + 4), 0, 0, 1);
                        }
                    } else {
                        *(short *) (menu + REGIONAL_OFFSET(0x1a00 + 0xf0, 0x1c00 + 0x28)) = 0x2361;
                    }
                }
                RebuildMenuWindowText_ov002_0215b9a4(menu, *(int *) (menu + 0x1000 + REGIONAL_OFFSET(0xa80, 0xbb8)), 1);
                RebuildMenuWindowText_ov002_0215b9a4(menu, Enum_ov002_02163bd0_13, 0);
                *(short *) (menu + REGIONAL_OFFSET(0x1a00 + 0xf2, 0x1c00 + 0x2a))          = -1;
                *(int *) (menu + 0x1000 + REGIONAL_OFFSET(0xa80, 0xbb8))           = Enum_ov002_02163bd0_38;
                *(int *) (menu + 0x1000 + REGIONAL_OFFSET(0xa84, 0xbbc))           = 5;
                *(int *) (menu + 0x1000 + REGIONAL_OFFSET(0xa88, 0xbc0))           = 0;
                *(unsigned char *) (menu + 0x2000 + REGIONAL_OFFSET(0x2a8, 0x478)) = 1;
            } else if (IsPartyMemberReachable_020dc920(*(signed char *) (menu + REGIONAL_OFFSET(0x1a00 + 0xe9, 0x1c00 + 0x21)) & 0xff, 0, 0, 0)) {
                PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) gSoundEffectManager_02108760, 1, 0);
                *(unsigned int *) (menu + 0x2000 + REGIONAL_OFFSET(0x2ac, 0x47c)) &= ~4;
                RebuildMenuWindowText_ov002_0215b9a4(menu, *(int *) (menu + 0x1000 + REGIONAL_OFFSET(0xa80, 0xbb8)), 1);
                if (IsLocalWirelessOn_0202b7d8(func_0202ae18())) {
                    int isTargetNotInList = 1;
                    int i  = 0;
                    for (; i < *(int *) (menu + 0x1000 + REGIONAL_OFFSET(0xafc, 0xc38)); i++) {
                        if (*(signed char *) (menu + REGIONAL_OFFSET(0x1a00 + 0xe9, 0x1c00 + 0x21)) == *(int *) (menu + i * 4 + 0x1000 + REGIONAL_OFFSET(0xb00, 0xc3c))) isTargetNotInList = 0;
                    }
                    if (isTargetNotInList) {
                        int isGivableToGuest = 0;
                        char *item  = FindItemData_020dedd0(
                            (struct ItemTable_0201099c_10 *) (menu + REGIONAL_OFFSET(0x750, 0x3ec + 0x400)), *(short *) (menu + REGIONAL_OFFSET(0x1a00 + 0xea, 0x1c00 + 0x22)));
                        if (item != NULL && ((*(unsigned int *) (item + 8) << 14) >> 30) == 1) isGivableToGuest = 1;
                        if (!isGivableToGuest) {
                            *(short *) (menu + REGIONAL_OFFSET(0x1a00 + 0xf0, 0x1c00 + 0x28)) = 0x2376;
                            *(short *) (menu + REGIONAL_OFFSET(0x1a00 + 0xf2, 0x1c00 + 0x2a)) = -1;
                            *(int *) (menu + 0x1000 + REGIONAL_OFFSET(0xa80, 0xbb8))  = Enum_ov002_02163bd0_38;
                            *(int *) (menu + 0x1000 + REGIONAL_OFFSET(0xa84, 0xbbc))  = 5;
                            *(int *) (menu + 0x1000 + REGIONAL_OFFSET(0xa88, 0xbc0))  = 0;
                            return;
                        }
                        if (*(signed char *) (menu + REGIONAL_OFFSET(0x1a00 + 0xe8, 0x1c00 + 0x20)) == 4) {
                            *(signed char *) (menu + 0x1000 + REGIONAL_OFFSET(0xae8, 0xc20))   = GetProtagonistObjectIndex_020100a8(GameState::GetInstance());
                            *(unsigned char *) (menu + 0x1000 + REGIONAL_OFFSET(0xb3c, 0xc78)) = 1;
                        }
                        SetItemTransferRequestState_ov002_0216bfd4(menu, 0);
                        return;
                    }
                }
                *(int *) (menu + 0x1000 + REGIONAL_OFFSET(0xa80, 0xbb8)) = Enum_ov002_02163bd0_13;
                *(int *) (menu + 0x1000 + REGIONAL_OFFSET(0xa88, 0xbc0)) = 0;
                SetCursorTextWindow_0205dee8((struct TextWindowManager_0205dee8 *) L(menu), Enum_ov002_02163bd0_13);
            }
        } else if (IsCancelPressed_ov002_02161b48(menu, 1)) {
            *(short *) (menu + REGIONAL_OFFSET(0x1a00 + 0xb6, 0x1b00 + 0xee))        = -1;
            *(signed char *) (menu + 0x1000 + REGIONAL_OFFSET(0xae9, 0xc21)) = -1;
            ReturnToPreviousMenuWindow_ov002_02156e90(menu);
        }
    }
}
