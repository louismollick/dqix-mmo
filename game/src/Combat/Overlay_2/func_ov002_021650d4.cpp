#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "Resource/Brightness.h"
#include <globaldefs.h>
#include "Input/Input.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define RG(u, j) (j)
#else
#define RG(u, j) (u)
#endif

struct TextWindowManager_0205de24_2;
struct TextWindowManager_0205def8;
struct Struct_ov002_021650d4;
extern "C" int GetResources_0200fb8c(int *gameState);
extern "C" void *func_020d6c00();
extern "C" void SetGlobalFlags_020466e4(unsigned int *globalFlags, unsigned int mask);
extern "C" void SetNextTextWindowBGLayer_0205de24(struct TextWindowManager_0205de24_2 *windowManager, unsigned char isSubScreen,
                                                                        unsigned char bgIndex);
extern "C" void SetTextWindowVisible_0205def8(struct TextWindowManager_0205def8 *windowManager, int isVisible, int windowId);
extern "C" void func_ov023_021e71b4(void *arg0, SafeAllocator *arg1);
extern "C" void SuspendMapDisplay_020dc2bc();
extern "C" void RestartMapDisplay_020dc2d0(int modeOverride);
extern "C" void func_ov023_021e7bc4(struct Struct_ov002_021650d4 *arg0, unsigned int arg1, int arg2);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState *gameState);
extern "C" int IsCancelPressed_ov002_02161b48(char *menu, int isTouchCancelAllowed);
extern "C" void LoadPartyMemberColors_020dc7e8(int destination, int partyMemberIndex);
extern "C" void ConfigureMenuCursors_ov002_02161cf0(void *menu);
extern "C" void OpenPartyMemberCardWindows_ov002_0215e44c(void *menu);
extern "C" void ReturnToPreviousMenuWindow_ov002_02156e90(void *menu);
extern "C" short func_020dc428();
extern "C" void InitPlayerInfoPanel_ov023_021e7220(void *panel, int page);
extern "C" int UpdatePlayerInfoPanelLoad_ov023_021e76c4(void *panel);
extern "C" void func_ov023_021e7b34(void *arg0, int arg1);
extern "C" void ClosePlayerInfoPanel_ov023_021e7340(void *panel);
extern "C" unsigned char gWholePartyHiddenWindowIds_ov002_0216cc88[];

// USA: UpdateWholePartyWindow_ov002_021650d4
extern "C" ARM void UpdateWholePartyWindow_ov002_021650d4(char *menu) {
    GameState *gameState      = GameState::GetInstance();
    GameResources *resources = (GameResources *) GetResources_0200fb8c((int *) gameState);
    if (*(unsigned char *) (menu + 0x1000 + RG(0xcc3, 0xb87)) == 0) {
        int step = *(int *) (menu + 0x1000 + RG(0xbc0, 0xa88));
        if (step == 0) {
            SetGlobalFlags_020466e4((unsigned int *) func_020d6c00(), 1);
            LoadPartyMemberColors_020dc7e8(1, -1);
            SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2 *) (menu + RG(0x2c8, 0) + RG(0xc00, 0xe20)), 0, 3);
            ConfigureMenuCursors_ov002_02161cf0(menu);
            OpenPartyMemberCardWindows_ov002_0215e44c(menu);
            for (int i = 0; i < 3; i++) {
                SetTextWindowVisible_0205def8((struct TextWindowManager_0205def8 *) (menu + RG(0x2c8, 0) + RG(0xc00, 0xe20)), 0,
                                                                        gWholePartyHiddenWindowIds_ov002_0216cc88[i]);
            }
            SetSubBrightness(resources, -16, 0xf);
            *(unsigned char *) (menu + 0x1000 + RG(0xcc3, 0xb87)) = 1;
            ((SafeAllocator *) (menu + RG(0x64, 0x3c8) + RG(0x800, 0x400)))->Reset();
            InitPlayerInfoPanel_ov023_021e7220(menu + RG(0xb4, 0x18) + 0x800, 0);
            func_ov023_021e71b4(menu + RG(0xb4, 0x18) + 0x800, (SafeAllocator *) (menu + RG(0x64, 0x3c8) + RG(0x800, 0x400)));
            *(int *) (menu + 0x1000 + RG(0xbc0, 0xa88)) += 1;
        } else if (step == 6) {
            *(int *) (menu + 0x1000 + RG(0xbc0, 0xa88)) = step + 1;
        } else if (step == 7) {
            ReturnToPreviousMenuWindow_ov002_02156e90(menu);
            ReturnToPreviousMenuWindow_ov002_02156e90(menu);
            *(int *) (menu + 0x1000 + RG(0xbb8, 0xa80))  = RG(0xe, 0xf);
            *(short *) (menu + RG(0x1b00, 0x1a00) + RG(0xf6, 0xbe)) = func_020dc428();
            *(int *) (menu + 0x1000 + RG(0xbc0, 0xa88))  = 0;
        }
    } else {
        int step = *(int *) (menu + 0x1000 + RG(0xbc0, 0xa88));
        if (step == 1) {
            if (IsSubBrightnessTransitionActive(resources)) return;
            SuspendMapDisplay_020dc2bc();
            *(int *) (menu + 0x1000 + RG(0xbc0, 0xa88)) += 1;
        } else if (step == 2) {
            if (!UpdatePlayerInfoPanelLoad_ov023_021e76c4(menu + RG(0xb4, 0x18) + 0x800)) return;
            func_ov023_021e7b34(menu + RG(0xb4, 0x18) + 0x800, GetProtagonistObjectIndex_020100a8(gameState));
            func_ov023_021e7bc4((struct Struct_ov002_021650d4 *) (menu + RG(0xb4, 0x18) + 0x800), 0,
                                                                 GetProtagonistObjectIndex_020100a8(gameState));
            *(int *) (menu + 0x1000 + RG(0xbc0, 0xa88)) += 1;
        } else if (step == 3) {
            SetSubBrightness(resources, 0, 0xf);
            *(int *) (menu + 0x1000 + RG(0xbc0, 0xa88)) += 1;
        } else if (step == 4) {
            if (!IsCancelPressed_ov002_02161b48(menu, 1) && g_touchInput.pressed_ == 0) return;
            SetSubBrightness(resources, -16, 0xa);
            *(int *) (menu + 0x1000 + RG(0xbc0, 0xa88)) += 1;
        } else if (step == 5) {
            if (IsSubBrightnessTransitionActive(resources)) return;
            RestartMapDisplay_020dc2d0(0);
            ClosePlayerInfoPanel_ov023_021e7340(menu + RG(0xb4, 0x18) + 0x800);
            *(unsigned char *) (menu + 0x1000 + RG(0xcc3, 0xb87)) = 0;
            *(int *) (menu + 0x1000 + RG(0xbc0, 0xa88)) += 1;
        }
    }
}
