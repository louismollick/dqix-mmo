#include "GameState/GameState.h"
#include <globaldefs.h>
#include "Input/Input.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct TextWindowManager_0205de24_2;
struct Struct_0205c570;
struct TextWindowManager_0205d81c;
struct TextWindowManager_0205def8;
struct SoundEffectManager_02108760;
struct TimedMessageQueue_020d7aa0_2;
struct Struct_020a095c;

extern "C" void LoadFieldMenuItemSortList_ov002_0215b2c8(char *menu);
extern "C" void SetNextTextWindowBGLayer_0205de24(struct TextWindowManager_0205de24_2 *windowManager, unsigned char isSubScreen,
                                                                        unsigned char bgIndex);
extern "C" void ConfigureMenuCursors_ov002_02161cf0(char *menu);
extern "C" void OpenEverydayItemsWindow_ov002_0215c614(char *arg0);
extern "C" int GetCursorIndex_0205d794(struct Struct_0205c570 *windowManager);
extern "C" void RebuildMenuWindowText_ov002_0215b9a4(void *menu, int windowId, int hasCursorMark);
extern "C" void SetTextWindowVisible_0205def8(struct TextWindowManager_0205def8 *windowManager, int isVisible, int windowId);
extern "C" void SetTextWindowPalette_0205deb4(struct TextWindowManager_0205d81c *windowManager, int windowId, int palette);
extern "C" int IsTextWindowTouched_0205df38(void *windowManager, int windowId);
extern "C" void SortBagItems_ov002_0215b458(char *menu, int isSelectionKept);
struct TextWindowManager_0205da38;
extern "C" int IsEntryTouchedAgain_0205da38(struct TextWindowManager_0205da38* windowManager, int arg1);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState *gameState);
extern "C" TimedMessageQueue_020d7aa0_2 *GetTimedMessageQueue_020d7a50();
extern "C" void ClearTimedMessageQueue_020d7aa0(TimedMessageQueue_020d7aa0_2 *queue);
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760 *manager, int soundEffectIndex, int handle);
extern "C" int func_ov002_021573f8(void *arg0, int arg1);
extern "C" int CountItemsInHolder_ov002_02157108(void *menu, int holder);
extern "C" unsigned char *func_02053c6c(unsigned char *arg0);
extern "C" void *GetParty_02010828(GameState *gameState);
extern "C" int FindBagItemSlot_020a0af4(struct Struct_020a095c *bag, int itemId);
extern "C" int IsCancelPressed_ov002_02161b48(char *menu, int isTouchCancelAllowed);
extern "C" void ResetFieldMenuItemSortList_ov002_0215b428(unsigned char *menu);
extern "C" void ReturnToPreviousMenuWindow_ov002_02156e90(void *menu);

extern "C" char gSoundEffectManager_02108760;

#if defined(jpn)
#define RG(u, j) (j)
extern "C" void SortBagItems_ov002_0215b458(char *arg0, int arg1);
#else
#define RG(u, j) (u)
#endif

#define OBJ (arg0 + RG(0x2c8 + 0xc00, 0xe20))
#define CUR (*(short *) (arg0 + RG(0x1be6, 0x1aae)))
#define SEL (*(signed char *) (arg0 + RG(0x1c20, 0x1ae8)))
#define LAST (*(signed char *) (arg0 + RG(0x1c73, 0x1b37)))

// USA: UpdateEverydayItemsWindow_ov002_02162964
extern "C" ARM void UpdateEverydayItemsWindow_ov002_02162964(char *arg0) {
    int var0 = *(int *) (arg0 + RG(0x1bc0, 0x1a88));
    if (var0 == 0) {
        unsigned int var1 = *(unsigned int *) (arg0 + RG(0x247c, 0x22ac));
        if (var1 & 2) {
            return;
        }
#if !defined(jpn)
        if (!(var1 & 0x20)) {
            return;
        }
#endif
        *(unsigned char *) (arg0 + RG(0x248d, 0x22bd)) = 0;
#if !defined(jpn)
        LoadFieldMenuItemSortList_ov002_0215b2c8(arg0);
#endif
        CUR = 0;
        SEL = *(int *) (arg0 + CUR * 4 + RG(0x1c3c, 0x1b00));
        SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2 *) OBJ, 0, 2);
        ConfigureMenuCursors_ov002_02161cf0(arg0);
        OpenEverydayItemsWindow_ov002_0215c614(arg0);
        *(int *) (arg0 + RG(0x1bc0, 0x1a88)) += 1;
    } else if (var0 == 1) {
        *(short *) (arg0 + RG(0x1bf0, 0x1ab8)) = -1;
        *(unsigned int *) (arg0 + RG(0x247c, 0x22ac)) |= 4;
        short var2 = CUR;
        CUR       = GetCursorIndex_0205d794((struct Struct_0205c570 *) OBJ);
        RebuildMenuWindowText_ov002_0215b9a4(arg0, *(int *) (arg0 + RG(0x1bb8, 0x1a80)) & 0xff, 0);
        signed char var3 = SEL;
        SEL              = *(signed char *) (arg0 + CUR + RG(0x1c6e, 0x1b32));
        if (CUR == LAST) {
            SEL = 4;
        }
        if (CUR == LAST + 1) {
            SEL = -1;
        }
        if (var3 != SEL) {
            RebuildMenuWindowText_ov002_0215b9a4(arg0, 5, 0);
            SetTextWindowVisible_0205def8((struct TextWindowManager_0205def8 *) OBJ, SEL >= 0 ? 1 : 0, 5);
        }
        SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c *) OBJ, 5, 1);
        if (g_keyManager.TestKeysHeld(0x40)) {
            return;
        }
        if (g_keyManager.TestKeysHeld(0x80)) {
            return;
        }
        if ((g_keyManager.TestKeysPressed(4) || IsTextWindowTouched_0205df38(OBJ, RG(0x28, 0x2b))) && CUR == LAST) {
            SortBagItems_ov002_0215b458(arg0, 0);
            return;
        }
        int var4 = 0;
        if (IsTextWindowTouched_0205df38(OBJ, 5) && CUR != LAST + 1) {
            var4 = 1;
        }
        if (var2 != CUR) {
            return;
        }
        int var5  = g_keyManager.TestKeysPressed(0x601);
        int var6  = IsEntryTouchedAgain_0205da38((struct TextWindowManager_0205da38*)OBJ, 0x14);
        int var7 = (var5 | var6) ? 1 : 0;
        if (var7 || var4) {
            *(unsigned char *) (arg0 + RG(0x1c21, 0x1ae9)) = GetProtagonistObjectIndex_020100a8(GameState::GetInstance());
            ClearTimedMessageQueue_020d7aa0(GetTimedMessageQueue_020d7a50());
            *(unsigned char *) (arg0 + RG(0xf80, 0xed8)) = *(int *) (arg0 + RG(0x1bb8, 0x1a80));
            *(unsigned int *) (arg0 + RG(0x247c, 0x22ac)) &= ~4;
            PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760 *) &gSoundEffectManager_02108760, 1, 0);
            if (CUR == LAST + 1) {
                if (LAST != 1) {
                    *(int *) (arg0 + RG(0x1bb8, 0x1a80)) = RG(0xb, 0xc);
                } else {
                    *(unsigned char *) (arg0 + RG(0x1c32, 0x1afa)) = 0;
                    SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c *) OBJ, 4, 1);
                    *(short *) (arg0 + RG(0x1bf0, 0x1ab8)) = *(unsigned char *) (arg0 + RG(0x2521, 0x2351)) = 1;
                    SEL                                = func_ov002_021573f8(arg0, 1);
                    *(short *) (arg0 + RG(0x1c12, 0x1ada))         = 0;
                    *(short *) (arg0 + RG(0x1c28, 0x1af0))         = 0x238d;
                    *(short *) (arg0 + RG(0x1c2a, 0x1af2))         = -1;
                    *(int *) (arg0 + RG(0x1bb8, 0x1a80))           = RG(0x26, 0x29);
                    *(int *) (arg0 + RG(0x1bbc, 0x1a84))           = 4;
                    *(unsigned char *) (arg0 + RG(0x1c2e, 0x1af6)) = 1;
                }
                *(int *) (arg0 + RG(0x1bc0, 0x1a88)) = 0;
                return;
            }
            *(int *) (arg0 + RG(0x1bb8, 0x1a80)) = 5;
            *(int *) (arg0 + RG(0x1bc0, 0x1a88)) = 0;
            if (!CountItemsInHolder_ov002_02157108(arg0, SEL)) {
                *(short *) (arg0 + RG(0x1c28, 0x1af0)) = 0x2369;
                *(short *) (arg0 + RG(0x1c2a, 0x1af2)) = -1;
                int var8                     = 0;
                if (SEL >= 0 && SEL <= 3) {
                    var8 = 1;
                }
                if (var8) {
                    *(short *) (arg0 + RG(0x1c28, 0x1af0)) = 0x235a;
                }
                *(int *) (arg0 + RG(0x1bb8, 0x1a80))           = RG(0x26, 0x29);
                *(int *) (arg0 + RG(0x1bbc, 0x1a84))           = 5;
                *(unsigned char *) (arg0 + RG(0x2478, 0x22a8)) = 1;
                *(unsigned char *) (arg0 + RG(0x1c31, 0x1af9)) = 0;
            }
            *(short *) (arg0 + RG(0x1be8, 0x1ab0)) = 0;
            if (CUR != LAST) {
                return;
            }
            GameState *var9    = GameState::GetInstance();
            GameObject *var10 = var9->GetProtagonist();
            if (!var10) {
                return;
            }
            unsigned char *var11 = func_02053c6c((unsigned char *) var10);
            *(short *) (arg0 + RG(0x1be8, 0x1ab0)) =
                FindBagItemSlot_020a0af4((struct Struct_020a095c *) GetParty_02010828(var9), *(short *) (var11 + RG(0x958, 0x8c0)));
            if (*(short *) (arg0 + RG(0x1be8, 0x1ab0)) == -1) {
                *(short *) (arg0 + RG(0x1be8, 0x1ab0)) = 0;
            }
        } else if (IsCancelPressed_ov002_02161b48(arg0, 1)) {
#if !defined(jpn)
            ResetFieldMenuItemSortList_ov002_0215b428((unsigned char *) arg0);
#endif
            SEL                                = -1;
            CUR                                = -1;
            *(unsigned char *) (arg0 + RG(0x2521, 0x2351)) = 0;
            ReturnToPreviousMenuWindow_ov002_02156e90(arg0);
        }
    }
}
