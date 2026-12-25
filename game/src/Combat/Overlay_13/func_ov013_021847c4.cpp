#if defined(jpn)
#define R(j,u) (j)
#define func_ov013_0218678c func_ov013_02187ab8
#define func_ov013_0218683c func_ov013_02187b68
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#if defined(jpn)
#define func_ov013_021864f0 func_ov013_02187820
#endif
#include "GameState/GameState.h"
#include "Graphics/OBJSpriteSet.h"

struct TextWindowManager_0205d0e0_2;
extern "C" void* GetLastOpenedTextWindow_0205d888(struct TextWindowManager_0205d0e0_2* windowManager);
extern "C" int IsTextWindowReady_0204c7cc(unsigned char* textWindow);
extern "C" void SetMenuCursorTouchedIndex_0205bc24(void* cursor, int index);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void UpdateChoiceList_0205c904(unsigned char* choiceList, int ticks);

struct SpriteAnimationList_0205a330;

struct Struct_0205bc10;
extern "C" void ResetTouchMenuCursorInput_0205bc10(struct Struct_0205bc10* cursor);

struct MenuCursor_0205ba68;
extern "C" void SetMenuCursorGrid_0205ba68(struct MenuCursor_0205ba68* cursor, int columnCount, int rowCount, int isRowMajor);

struct MenuCursor_0205bacc;
extern "C" void SetMenuCursorItemCount_0205bacc(struct MenuCursor_0205bacc* cursor, int itemCount);

struct MenuCursor_0205bcdc;
extern "C" void SetTouchMenuCursorIndex_0205bcdc(struct MenuCursor_0205bcdc* cursor, int index);

struct TextWindowManager_0205d81c;
extern "C" void SetTextWindowPalette_0205deb4(struct TextWindowManager_0205d81c* windowManager, int windowId, int palette);

extern "C" void SetMenuCursorIndex_0205bb04(void* cursor, int index);
extern "C" int UpdateTextWindowManager_0205d0e0(void* windowManager, int ticks);
extern "C" void RefreshSkillPointAllocationWindowText_ov013_02186bd4(void* allocationWindows);
extern "C" void LoadSkillPointAllocationWindows_ov013_02184d80(void* allocationWindows);
extern "C" void UpdateSkillPointAllocationRows_ov013_02186160(void* allocationWindows);
extern "C" void func_ov013_0218678c(void* arg0);
extern "C" void func_ov013_021864f0(void* arg0);
extern "C" void func_ov013_0218683c(void* arg0);
extern "C" void UpdateSkillPointAllocationChoice_ov013_02186590(void* allocationWindows);
extern "C" void DestroySkillPointAllocationWindows_ov013_021846a0(void* allocationWindows);

// USA: UpdateSkillPointAllocationWindows_ov013_021847c4
extern "C" ARM unsigned char UpdateSkillPointAllocationWindows_ov013_021847c4(void* allocationWindows, int ticks) {
    unsigned char* allocationWindowsBytes = (unsigned char*)allocationWindows;
    GameState* gameState;
    void* lastOpenedWindow;
    int var3;

    *(int*)(allocationWindowsBytes + 0x14) = ticks;
    gameState = GameState::GetInstance();
    *(int*)(allocationWindowsBytes + R(0x5d0,0x644)) = gameState->GetTickCount();

    lastOpenedWindow = GetLastOpenedTextWindow_0205d888((struct TextWindowManager_0205d0e0_2*)(allocationWindowsBytes + R(0x34,0x38)));
    if (lastOpenedWindow != 0) {
        if (IsTextWindowReady_0204c7cc((unsigned char*)lastOpenedWindow) != 0) {
            if ((((unsigned char*)lastOpenedWindow)[0xc5] & 2) == 0) {
                SetMenuCursorTouchedIndex_0205bc24(allocationWindowsBytes + R(0x38,0x3c), -1);
            }
        }
    }

    *(int*)(allocationWindowsBytes + R(0x5d4,0x648)) = UpdateTextWindowManager_0205d0e0(allocationWindowsBytes + R(0x34,0x38), *(int*)(allocationWindowsBytes + R(0x5d0,0x644)));
    UpdateChoiceList_0205c904(allocationWindowsBytes + R(0x3d0,0x3d4), *(int*)(allocationWindowsBytes + R(0x5d0,0x644)));

    {
        int messageWindow = GetMessageWindow_020421a0();
        struct SpriteAnimationList_0205a330* spriteList = *(struct SpriteAnimationList_0205a330**)(messageWindow + R(0x230,0x2e0));
        if (spriteList != 0) {
            ((OBJSpriteSet::List*)(spriteList))->UpdateAll(gameState->GetTickCount());
        }
    }

    if (allocationWindowsBytes[R(0x5cb,0x63f)] != 0) {
        if (allocationWindowsBytes[R(0x5cc,0x640)] != 0) {
            ResetTouchMenuCursorInput_0205bc10((struct Struct_0205bc10*)(allocationWindowsBytes + R(0x38,0x3c)));
        }
        if (allocationWindowsBytes[R(0x5c8,0x63c)] == 1) {
            allocationWindowsBytes[R(0xe5,0xe9)] = 0;
            *(int*)(allocationWindowsBytes + R(0x3c,0x40)) = 1;
            *(int*)(allocationWindowsBytes + R(0x8c,0x90)) = 1;
            SetMenuCursorGrid_0205ba68((struct MenuCursor_0205ba68*)(allocationWindowsBytes + R(0x38,0x3c)), 1, 6, 0);
            SetMenuCursorGrid_0205ba68((struct MenuCursor_0205ba68*)(allocationWindowsBytes + R(0x88,0x8c)), 1, 6, 0);
            SetMenuCursorItemCount_0205bacc((struct MenuCursor_0205bacc*)(allocationWindowsBytes + R(0x38,0x3c)), 6);
            SetMenuCursorItemCount_0205bacc((struct MenuCursor_0205bacc*)(allocationWindowsBytes + R(0x88,0x8c)), 6);
            var3 = *(int*)(allocationWindowsBytes + R(0x5e4,0x65c));
            SetTouchMenuCursorIndex_0205bcdc((struct MenuCursor_0205bcdc*)(allocationWindowsBytes + R(0x38,0x3c)), var3);
            SetMenuCursorIndex_0205bb04(allocationWindowsBytes + R(0x88,0x8c), var3);
            RefreshSkillPointAllocationWindowText_ov013_02186bd4(allocationWindows);
        }
        if (allocationWindowsBytes[R(0x5c8,0x63c)] == 3 && allocationWindowsBytes[R(0x5cc,0x640)] != 0) {
            allocationWindowsBytes[R(0xe5,0xe9)] = 3;
            *(int*)(allocationWindowsBytes + R(0x3c,0x40)) = 1;
            *(int*)(allocationWindowsBytes + R(0x8c,0x90)) = 1;
            SetMenuCursorGrid_0205ba68((struct MenuCursor_0205ba68*)(allocationWindowsBytes + R(0x38,0x3c)), 1, 2, 0);
            SetMenuCursorGrid_0205ba68((struct MenuCursor_0205ba68*)(allocationWindowsBytes + R(0x88,0x8c)), 1, 2, 0);
            SetMenuCursorItemCount_0205bacc((struct MenuCursor_0205bacc*)(allocationWindowsBytes + R(0x38,0x3c)), 2);
            SetMenuCursorItemCount_0205bacc((struct MenuCursor_0205bacc*)(allocationWindowsBytes + R(0x88,0x8c)), 2);
            SetTouchMenuCursorIndex_0205bcdc((struct MenuCursor_0205bcdc*)(allocationWindowsBytes + R(0x38,0x3c)), 0);
            SetMenuCursorIndex_0205bb04(allocationWindowsBytes + R(0x88,0x8c), 0);
        }
        allocationWindowsBytes[R(0x5cb,0x63f)] = 0;
        return allocationWindowsBytes[R(0x5c8,0x63c)];
    }

    switch (allocationWindowsBytes[R(0x5c8,0x63c)]) {
        case 0:
            LoadSkillPointAllocationWindows_ov013_02184d80(allocationWindows);
            break;
        case 1:
            UpdateSkillPointAllocationRows_ov013_02186160(allocationWindows);
            break;
        case 2:
            if (allocationWindowsBytes[R(0x5cc,0x640)] != 0) func_ov013_0218678c(allocationWindows);
            else func_ov013_021864f0(allocationWindows);
            break;
        case 3:
        case 4:
            if (allocationWindowsBytes[R(0x5cc,0x640)] != 0) func_ov013_0218683c(allocationWindows);
            else UpdateSkillPointAllocationChoice_ov013_02186590(allocationWindows);
            break;
        case 5:
            DestroySkillPointAllocationWindows_ov013_021846a0(allocationWindows);
            break;
    }

    for (var3 = 0; var3 < 4; var3++) {
        unsigned char* paletteBase = allocationWindowsBytes + var3;
        unsigned char palette = paletteBase[R(0x5c4,0x638)];
        struct TextWindowManager_0205d81c* windowManager = (struct TextWindowManager_0205d81c*)(allocationWindowsBytes + R(0x34,0x38));
        SetTextWindowPalette_0205deb4(windowManager, (unsigned char)var3, palette);
    }

    allocationWindowsBytes[R(0x5cb,0x63f)] = (allocationWindowsBytes[R(0x5c8,0x63c)] != allocationWindowsBytes[R(0x5c9,0x63d)]) ? 1 : 0;
    allocationWindowsBytes[R(0x5c9,0x63d)] = allocationWindowsBytes[R(0x5c8,0x63c)];
    return allocationWindowsBytes[R(0x5c8,0x63c)];
}
