#include "GameState/GameState.h"
#include <globaldefs.h>
#include "Input/Input.h"

#if defined(jpn)
#define RG(u, j) (j)
#define K(u, j) (j)
#else
#define RG(u, j) (u)
#define K(u, j) (u)
#endif

struct TextWindowManager_0205de24_2;
struct Struct_0205c570;
struct SoundEffectManager_02108760;
struct TextWindowManager_0205def8;
struct TextWindowManager_0205d81c;
struct TextWindowManager_0205dee8;
struct YesNoWindow_020e280c;
struct Struct_020676e0;
struct YesNoWindow_020e25e8;
struct TextWindowManager_0205d6a0;
struct MenuCursor_0205bcdc;
struct ItemTable_0201099c_10;
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void SetNextTextWindowBGLayer_0205de24(struct TextWindowManager_0205de24_2 *windowManager, unsigned char isSubScreen,
                                                                        unsigned char bgIndex);
extern "C" void ConfigureMenuCursors_ov002_02161cf0(char *menu);
extern "C" void func_ov002_02160fb4(char *arg0);
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760 *manager, int soundEffectIndex, int handle);
extern "C" void SetTextWindowVisible_0205def8(struct TextWindowManager_0205def8 *windowManager, int isVisible, int windowId);
extern "C" char *GetCanvasWindowLayout_020e1b24(void *canvasWindow);
extern "C" void OpenYesNoWindow_020e280c(struct YesNoWindow_020e280c *yesNoWindow, void *objVRAMEnd);
extern "C" int GetCursorIndex_0205d794(struct Struct_0205c570 *windowManager);
extern "C" char *GetFollowCamera_020100f8(char *gameState);
extern "C" int IsCameraTurningEnabled_020a27c4(struct Struct_020676e0 *camera);
extern "C" int GetYesNoWindowChoice_020e2918(signed char *yesNoWindow);
extern "C" int GetYesNoWindowCursorIndex_020e2910(signed char *yesNoWindow);
extern "C" void CloseYesNoWindow_020e25e8(struct YesNoWindow_020e25e8 *yesNoWindow);
extern "C" char *FindItemData_020dedd0(struct ItemTable_0201099c_10 *itemTable, int itemId);
extern "C" void RebuildMenuWindowText_ov002_0215b9a4(char *menu, unsigned char windowId, int hasCursorMark);
extern "C" void CloseTextWindows_0205d6a0(struct TextWindowManager_0205d6a0 *windowManager, int isAll);
extern "C" void QueueReturnHomeTask_ov017_0219577c(int isWatchersWingsUsed, int isZoneEntryImmediate, int isErrorWindowImmediate);
extern "C" int IsPartyMemberReachable_020dc920(int memberIndex, int isWirelessStatusChecked, int isPairedZoneAllowed, int isBenediction);
extern "C" void SetItemTransferRequestState_ov002_0216bfd4(char *menu, int requestState);
extern "C" void SendItemTransferMessage_ov017_021d0198(int messageKind, int giverMemberIndex, int receiverMemberIndex, int itemId);
extern "C" int func_ov002_0215753c(unsigned char *arg0);
extern "C" void ReturnToPreviousMenuWindow_ov002_02156e90(void *menu);
extern "C" void SetTextWindowPalette_0205deb4(struct TextWindowManager_0205d81c *windowManager, int windowId, int palette);
extern "C" void ResetMessageWindow_02043204(char *window);
extern "C" void SetCursorTextWindow_0205dee8(struct TextWindowManager_0205dee8 *windowManager, int windowId);
extern "C" void SetTouchMenuCursorIndex_0205bcdc(struct MenuCursor_0205bcdc *cursor, int index);
extern "C" void SetMenuCursorIndex_0205bb04(void *cursor, int index);
extern "C" int IsYesNoWindowCancelPressed_020e2984(struct YesNoWindow_020e28dc* yesNoWindow);
extern "C" char gSoundEffectManager_02108760[];
extern "C" unsigned char data_ov002_0216d3ac;

struct Struct_ov002_0216a300 {
    char unknown_0_[0x3f];
    unsigned char isOpen_3f_0_ : 1;
};
#define LST(base) ((base) + RG(0x2c8 + 0xc00, 0xe20))

#define CONFIRM_0216A300() \
    do { \
        char *e = FindItemData_020dedd0((struct ItemTable_0201099c_10 *) (menu + RG(0x3ec + 0x400, 0x750)), \
                                                                    *(short *) (menu + RG(0x1c00 + 0x22, 0x1a00 + 0xea))); \
        if (e != NULL && *(short *) (e + 0x18) == 0x5612) { \
            RebuildMenuWindowText_ov002_0215b9a4(menu, *(int *) (menu + 0x1000 + RG(0xbb8, 0xa80)), 1); \
            CloseTextWindows_0205d6a0((struct TextWindowManager_0205d6a0 *) LST(menu), 0); \
            *(short *) (menu + RG(0x1c00 + 0x28, 0x1a00 + 0xf0))          = 0x797e; \
            *(short *) (menu + RG(0x1c00 + 0x2a, 0x1a00 + 0xf2))          = -1; \
            *(int *) (menu + 0x1000 + RG(0xbb8, 0xa80))           = K(0x26, 0x29); \
            *(int *) (menu + 0x1000 + RG(0xbbc, 0xa84))           = 5; \
            *(int *) (menu + 0x1000 + RG(0xbc0, 0xa88))           = 0; \
            *(unsigned char *) (menu + 0x1000 + RG(0xc2e, 0xaf6)) = 0; \
            return; \
        } \
        if (*(unsigned char *) (menu + 0x1000 + RG(0xc30, 0xaf8)) != 0) { \
            RebuildMenuWindowText_ov002_0215b9a4(menu, *(int *) (menu + 0x1000 + RG(0xbb8, 0xa80)), 1); \
            CloseTextWindows_0205d6a0((struct TextWindowManager_0205d6a0 *) LST(menu), 0); \
            switch (*(unsigned char *) (menu + 0x1000 + RG(0xc79, 0xb3d))) { \
                case 0: SetItemTransferRequestState_ov002_0216bfd4(menu, 4); return; \
                case 3: SetItemTransferRequestState_ov002_0216bfd4(menu, 2); return; \
            } \
            return; \
        } \
        ReturnToPreviousMenuWindow_ov002_02156e90(menu); \
        ResetMessageWindow_02043204(messageWindow); \
        if (*(unsigned char *) (menu + 0x2000 + RG(0x521, 0x351)) != 0) { \
            *(int *) (menu + 0x1000 + RG(0xbb8, 0xa80)) = *(int *) (menu + 0x1000 + RG(0xbbc, 0xa84)); \
            SetCursorTextWindow_0205dee8((struct TextWindowManager_0205dee8 *) LST(menu), 4); \
            SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c *) LST(menu), 4, 0); \
            ConfigureMenuCursors_ov002_02161cf0(menu); \
            *(unsigned char *) (menu + 0x2000 + RG(0x521, 0x351)) = 0; \
        } else if ((*(short *) (menu + RG(0x1b00 + 0xf0, 0x1a00 + 0xb8)) >= 0 || *(short *) (menu + RG(0x1b00 + 0xe8, 0x1a00 + 0xb0)) >= 0 || \
                    *(short *) (menu + RG(0x1c00 + 0xa, 0x1a00 + 0xd2)) >= 0) && \
                   *(short *) (menu + RG(0x1c00 + 0xa, 0x1a00 + 0xd2)) != 0) \
        { \
            int n_   = (*(short *) (menu + RG(0x1c00 + 0xa, 0x1a00 + 0xd2)) = 7); \
            char *l_ = LST(menu); \
            SetTouchMenuCursorIndex_0205bcdc((struct MenuCursor_0205bcdc *) (l_ + 4), n_); \
            SetMenuCursorIndex_0205bb04(l_ + 0x54, n_); \
            RebuildMenuWindowText_ov002_0215b9a4(menu, K(0x21, 0x24), 0); \
        } \
        if (*(int *) (menu + 0x1000 + RG(0xbbc, 0xa84)) == K(0xb, 0xc)) { \
            *(int *) (menu + 0x1000 + RG(0xbb8, 0xa80)) = K(0xb, 0xc); \
            RebuildMenuWindowText_ov002_0215b9a4(menu, K(0xb, 0xc), 0); \
            SetCursorTextWindow_0205dee8((struct TextWindowManager_0205dee8 *) LST(menu), K(0xb, 0xc)); \
            SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c *) LST(menu), K(0xb, 0xc), 0); \
            SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c *) LST(menu), K(0xd, 0xe), 1); \
            ConfigureMenuCursors_ov002_02161cf0(menu); \
        } \
    } while (0)

// USA: UpdateMenuYesNoWindow_ov002_0216a300
extern "C" ARM void UpdateMenuYesNoWindow_ov002_0216a300(char *menu) {
    char *messageWindow                                 = (char *) GetMessageWindow_020421a0();
    *(unsigned char *) (messageWindow + 0x1000 + RG(0x9ae, 0x7de)) = 0;
    int step                               = *(int *) (menu + 0x1000 + RG(0xbc0, 0xa88));
    if (step == 0) {
        *(unsigned int *) (menu + 0x2000 + RG(0x47c, 0x2ac)) &= ~4;
        SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2 *) LST(menu), 0, 3);
        ConfigureMenuCursors_ov002_02161cf0(menu);
        func_ov002_02160fb4(menu);
        PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) gSoundEffectManager_02108760, 5, 0);
        SetTextWindowVisible_0205def8((struct TextWindowManager_0205def8 *) LST(menu), 0, K(0x25, 0x28));
        char *layout = GetCanvasWindowLayout_020e1b24(*(void **) (*(char **) menu + 0x10));
        if (((struct Struct_ov002_0216a300 *) layout)->isOpen_3f_0_) {
            OpenYesNoWindow_020e280c(*(struct YesNoWindow_020e280c **) (menu + 4), *(void **) (layout + 0x30));
        } else {
            OpenYesNoWindow_020e280c(*(struct YesNoWindow_020e280c **) (menu + 4), (void *) -1);
        }
        *(int *) (menu + 0x1000 + RG(0xbc0, 0xa88)) += 1;
    } else if (step == 1) {
        SetTextWindowVisible_0205def8((struct TextWindowManager_0205def8 *) LST(menu), 0, K(0x25, 0x28));
        *(unsigned int *) (menu + 0x2000 + RG(0x47c, 0x2ac)) |= 4;
        *(short *) (menu + RG(0x1c00 + 0x12, 0x1a00 + 0xda)) =
            GetCursorIndex_0205d794((struct Struct_0205c570 *) LST(menu));
        int isLPressed  = 0;
        char *camera = GetFollowCamera_020100f8((char *) GameState::GetInstance());
        if (camera != NULL && ((*(unsigned char *) (camera + 0x244) & 2) || IsCameraTurningEnabled_020a27c4((struct Struct_020676e0 *) camera) == 0)) {
            if (g_keyManager.TestKeysPressed(0x200)) {
                isLPressed = 1;
            } else {
                isLPressed = 0;
            }
        }
        *(short *) (menu + RG(0x1c00 + 0x12, 0x1a00 + 0xda)) = GetYesNoWindowChoice_020e2918(*(signed char **) (menu + 4));
        if (*(short *) (menu + RG(0x1c00 + 0x12, 0x1a00 + 0xda)) >= 0 || isLPressed) {
            *(short *) (menu + RG(0x1c00 + 0x12, 0x1a00 + 0xda)) = GetYesNoWindowCursorIndex_020e2910(*(signed char **) (menu + 4));
            CloseYesNoWindow_020e25e8(*(struct YesNoWindow_020e25e8 **) (menu + 4));
            PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) gSoundEffectManager_02108760, 1, 0);
            data_ov002_0216d3ac = 0;
            switch (*(short *) (menu + RG(0x1c00 + 0x12, 0x1a00 + 0xda))) {
                case 0: {
                    *(unsigned int *) (menu + 0x2000 + RG(0x47c, 0x2ac)) &= ~4;
                    *(unsigned char *) (menu + RG(0xf80, 0xed8)) = *(int *) (menu + 0x1000 + RG(0xbb8, 0xa80));
                    char *item                           = FindItemData_020dedd0(
                        (struct ItemTable_0201099c_10 *) (menu + RG(0x3ec + 0x400, 0x750)), *(short *) (menu + RG(0x1c00 + 0x22, 0x1a00 + 0xea)));
                    if (item != NULL && *(short *) (item + 0x18) == 0x5612) {
                        RebuildMenuWindowText_ov002_0215b9a4(menu, *(int *) (menu + 0x1000 + RG(0xbb8, 0xa80)), 1);
                        CloseTextWindows_0205d6a0((struct TextWindowManager_0205d6a0 *) LST(menu), 0);
                        *(short *) (menu + RG(0x1c00 + 0x28, 0x1a00 + 0xf0))          = 0x7972;
                        *(short *) (menu + RG(0x1c00 + 0x2a, 0x1a00 + 0xf2))          = -1;
                        *(int *) (menu + 0x1000 + RG(0xbb8, 0xa80))           = K(0x26, 0x29);
                        *(int *) (menu + 0x1000 + RG(0xbbc, 0xa84))           = K(0x2b, 0x2e);
                        *(int *) (menu + 0x1000 + RG(0xbc0, 0xa88))           = 0;
                        *(unsigned char *) (menu + 0x1000 + RG(0xc2e, 0xaf6)) = 0;
                        QueueReturnHomeTask_ov017_0219577c(1, 1, 1);
                        return;
                    }
                    if (*(unsigned char *) (menu + 0x1000 + RG(0xc30, 0xaf8)) != 0) {
                        *(unsigned char *) (menu + 0x1000 + RG(0xc2e, 0xaf6)) = 0;
                        CloseTextWindows_0205d6a0((struct TextWindowManager_0205d6a0 *) LST(menu), 0);
                        switch (*(unsigned char *) (menu + 0x1000 + RG(0xc79, 0xb3d))) {
                            case 0: {
                                char *target = (char *)GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), *(signed char *) (menu + RG(0x1c00 + 0x21, 0x1a00 + 0xe9)));
                                int isTargetValid  = 1;
                                if (target != NULL && *(unsigned short *) (*(char **) (target + 0x130) + 4) == 0) isTargetValid = 0;
                                if (!IsPartyMemberReachable_020dc920(*(unsigned char *) (menu + 0x1000 + RG(0xc21, 0xae9)), 1, 0, 0)) isTargetValid = 0;
                                if (isTargetValid) {
                                    SetItemTransferRequestState_ov002_0216bfd4(menu, 1);
                                    SendItemTransferMessage_ov017_021d0198(1, *(signed char *) (menu + RG(0x1c00 + 0x20, 0x1a00 + 0xe8)),
                                                                        *(signed char *) (menu + RG(0x1c00 + 0x21, 0x1a00 + 0xe9)),
                                                                        *(short *) (menu + RG(0x1c00 + 0x22, 0x1a00 + 0xea)));
                                    *(int *) (menu + 0x1000 + RG(0xc74, 0xb38)) = 0x1e;
                                } else {
                                    SetItemTransferRequestState_ov002_0216bfd4(menu, 6);
                                }
                                return;
                            }
                            case 3:
                                SetItemTransferRequestState_ov002_0216bfd4(menu, 4);
                                SendItemTransferMessage_ov017_021d0198(2, *(signed char *) (menu + RG(0x1c00 + 0x20, 0x1a00 + 0xe8)),
                                                                    *(signed char *) (menu + RG(0x1c00 + 0x21, 0x1a00 + 0xe9)),
                                                                    *(short *) (menu + RG(0x1c00 + 0x22, 0x1a00 + 0xea)));
                                return;
                        }
                        return;
                    }
                    if (*(unsigned char *) (menu + 0x1000 + RG(0xc32, 0xafa)) != 0) {
                        *(unsigned char *) (menu + 0x1000 + RG(0xc32, 0xafa)) = 0;
                        *(short *) (menu + RG(0x1c00 + 0x28, 0x1a00 + 0xf0))          = 0x2367;
                        *(short *) (menu + RG(0x1c00 + 0x2a, 0x1a00 + 0xf2))          = -1;
                        *(int *) (menu + 0x1000 + RG(0xbb8, 0xa80))           = K(0x26, 0x29);
                        *(int *) (menu + 0x1000 + RG(0xbbc, 0xa84))           = 5;
                        *(int *) (menu + 0x1000 + RG(0xbc0, 0xa88))           = 0;
                        *(unsigned char *) (menu + 0x1000 + RG(0xc2e, 0xaf6)) = 1;
                        return;
                    }
                    *(short *) (menu + RG(0x1c00 + 0x28, 0x1a00 + 0xf0))          = func_ov002_0215753c((unsigned char *) menu);
                    *(short *) (menu + RG(0x1c00 + 0x2a, 0x1a00 + 0xf2))          = -1;
                    *(unsigned char *) (menu + 0x1000 + RG(0xc2e, 0xaf6)) = 0;
                    if (*(short *) (menu + RG(0x1c00 + 0x28, 0x1a00 + 0xf0)) < 0) {
                        ReturnToPreviousMenuWindow_ov002_02156e90(menu);
                        if (*(short *) (menu + RG(0x1c00 + 0xa, 0x1a00 + 0xd2)) >= 0) {
                            ReturnToPreviousMenuWindow_ov002_02156e90(menu);
                            ReturnToPreviousMenuWindow_ov002_02156e90(menu);
                            ConfigureMenuCursors_ov002_02161cf0(menu);
                            *(int *) (menu + 0x1000 + RG(0xbc0, 0xa88)) = 1;
                            *(short *) (menu + RG(0x1c00 + 0xa, 0x1a00 + 0xd2)) = -1;
                        }
                    } else {
                        CloseTextWindows_0205d6a0((struct TextWindowManager_0205d6a0 *) LST(menu), 0);
                        *(int *) (menu + 0x1000 + RG(0xbb8, 0xa80))  = K(0x26, 0x29);
                        *(short *) (menu + RG(0x1c00 + 0x16, 0x1a00 + 0xde)) = 0;
                        *(short *) (menu + RG(0x1c00 + 0x18, 0x1a00 + 0xe0)) = 0;
                        ConfigureMenuCursors_ov002_02161cf0(menu);
                        *(int *) (menu + 0x1000 + RG(0xbc8, 0xa90)) = 1;
                        *(int *) (menu + 0x1000 + RG(0xbc0, 0xa88)) = 0;
                    }
                    if (*(int *) (menu + 0x1000 + RG(0xbbc, 0xa84)) == K(0x24, 0x27)) {
                        SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c *) LST(menu), K(0x15, 0x16), 1);
                        *(int *) (menu + 0x1000 + RG(0xbb8, 0xa80)) = K(0x24, 0x27);
                        *(int *) (menu + 0x1000 + RG(0xbc0, 0xa88)) = 1;
                    }
                    if (*(int *) (menu + 0x1000 + RG(0xbbc, 0xa84)) == K(0xb, 0xc)) {
                        RebuildMenuWindowText_ov002_0215b9a4(menu, K(0xd, 0xe), 0);
                        SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c *) LST(menu), K(0xb, 0xc), 1);
                        SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c *) LST(menu), K(0xd, 0xe), 1);
                    }
                    break;
                }
                case 1:
                    *(unsigned int *) (menu + 0x2000 + RG(0x47c, 0x2ac)) &= ~4;
                    *(unsigned char *) (menu + 0x1000 + RG(0xc2e, 0xaf6)) = 0;
                    CONFIRM_0216A300();
                    break;
            }
        } else if (*(struct YesNoWindow_020e28dc **) (menu + 4) != NULL && IsYesNoWindowCancelPressed_020e2984(*(struct YesNoWindow_020e28dc **) (menu + 4))) {
            CloseYesNoWindow_020e25e8(*(struct YesNoWindow_020e25e8 **) (menu + 4));
            *(unsigned int *) (menu + 0x2000 + RG(0x47c, 0x2ac)) &= ~4;
            *(unsigned char *) (menu + 0x1000 + RG(0xc2e, 0xaf6)) = 0;
            data_ov002_0216d3ac                        = 0;
            CONFIRM_0216A300();
        } else {
            data_ov002_0216d3ac = 1;
        }
    }
}
