#if defined(jpn)
#define LOW_REGION(j, u) (j)
#else
#define LOW_REGION(j, u) (u)
#endif
#include <globaldefs.h>

struct TextWindowManager_0205d1e0;
struct TextWindowManager_0205d228;
struct TextWindowManager_0205d274;
struct YesNoWindow_020e28dc;
struct YesNoWindow_020e2794_2;
#if defined(jpn)
extern "C" void func_ov023_021e7868(void *arg0);
#else
extern "C" void func_ov023_021e761c(void *arg0);
#endif
extern "C" void DrawAccoladeDisplay_ov023_021eb4b8(void *display);
extern "C" void DrawSkillPointAllocationWindows_ov013_02184a58(void *allocationWindows);
extern "C" void ClearTextWindowManagerBGScreenData_0205d1e0(struct TextWindowManager_0205d1e0 *windowManager);
extern "C" void DrawTextWindows_0205d228(struct TextWindowManager_0205d228 *windowManager);
extern "C" void FlushTextWindowManagerBGScreenData_0205d274(struct TextWindowManager_0205d274 *windowManager);
extern "C" int IsYesNoWindowOpen_020e28dc(struct YesNoWindow_020e28dc *yesNoWindow);
extern "C" void DrawYesNoWindow_020e2794(struct YesNoWindow_020e2794_2 *yesNoWindow, void *spriteSet);
extern "C" void FillBGUnderTextWindows_0205da88(void *windowManager, int fillBGIndex, int windowBGIndex, int screenEntry);
extern "C" void func_ov002_0215aaa4(void *arg0);
#if !defined(jpn)
extern "C" void RebuildMenuWindowText_ov002_0215b9a4(void *menu, int windowId, int hasCursorMark);
#endif
#if !defined(jpn)
extern "C" void func_ov002_021619b4(int arg0, int arg1, int arg2);
#endif
extern "C" void DrawTacticsWindowSprites_ov002_0215ab60(void *menu);
extern "C" void DrawColorWindowSprites_ov002_0215ad70(void *menuBytes);
extern "C" void DrawMenuCursorSprite_ov002_0215afb8(void *menuBytes);
extern "C" void DrawSaveQuillSprite_ov002_0215b0a8(void *menu);
extern "C" void func_ov002_0215b138(void *arg0);

// USA: DrawFieldMenu_ov002_02155dbc
extern "C" ARM void DrawFieldMenu_ov002_02155dbc(char *menu) {
    if (*(unsigned char *) (menu + 0x1000 + LOW_REGION(0xb87, 0xcc3)) != 0) {
#if defined(jpn)
        func_ov023_021e7868(menu + 0x18 + 0x800);
#else
        func_ov023_021e761c(menu + 0xb4 + 0x800);
#endif
    }
    if (*(void **) (menu + 0x2000 + LOW_REGION(0x298, 0x468)) != NULL) {
        DrawAccoladeDisplay_ov023_021eb4b8(*(void **) (menu + 0x2000 + LOW_REGION(0x298, 0x468)));
    }
    if (*(int *) (menu + 0x1000 + LOW_REGION(0xa80, 0xbb8)) == LOW_REGION(0x1f, 0x1e) && *(int *) (menu + 0x1000 + LOW_REGION(0xa88, 0xbc0)) > 4) {
        DrawSkillPointAllocationWindows_ov013_02184a58(menu + LOW_REGION(0xc20, 0xd70) + 0x1000);
    } else {
        char *windowBase = menu + LOW_REGION(0x220, 0x2c8);
        ClearTextWindowManagerBGScreenData_0205d1e0((struct TextWindowManager_0205d1e0 *) (windowBase + 0xc00));
        DrawTextWindows_0205d228((struct TextWindowManager_0205d228 *) (windowBase + 0xc00));
        FillBGUnderTextWindows_0205da88(windowBase + 0xc00, 1, 2, 1);
        FillBGUnderTextWindows_0205da88(windowBase + 0xc00, 1, 3, 1);
        FillBGUnderTextWindows_0205da88(windowBase + 0xc00, 2, 3, 0);
        FlushTextWindowManagerBGScreenData_0205d274((struct TextWindowManager_0205d274 *) (windowBase + 0xc00));
        func_ov002_0215aaa4(menu);
#if !defined(jpn)
        if (*(unsigned char *) (menu + 0x1000 + 0xc34) != 0) {
            RebuildMenuWindowText_ov002_0215b9a4(menu, 0x1b, 0);
            RebuildMenuWindowText_ov002_0215b9a4(menu, 0x1a, 0);
            func_ov002_021619b4(*(signed char *) (menu + 0x1c00 + 0x20), *(int *) (menu + 0x1000 + LOW_REGION(0x9c0, 0xa68)),
                                *(int *) (menu + 0x1000 + 0xbd8));
            *(unsigned char *) (menu + 0x1000 + 0xc34) = 0;
        }

#endif
        DrawTacticsWindowSprites_ov002_0215ab60(menu);
        DrawColorWindowSprites_ov002_0215ad70(menu);
        DrawMenuCursorSprite_ov002_0215afb8(menu);
        DrawSaveQuillSprite_ov002_0215b0a8(menu);
        func_ov002_0215b138(menu);
    }
    if (*(struct YesNoWindow_020e28dc **) menu != NULL && IsYesNoWindowOpen_020e28dc(*(struct YesNoWindow_020e28dc **) menu)) {
        DrawYesNoWindow_020e2794(*(struct YesNoWindow_020e2794_2 **) menu, NULL);
    }
    if (*(struct YesNoWindow_020e28dc **) (menu + 4) != NULL && IsYesNoWindowOpen_020e28dc(*(struct YesNoWindow_020e28dc **) (menu + 4))) {
        DrawYesNoWindow_020e2794(*(struct YesNoWindow_020e2794_2 **) (menu + 4), *(void **) (menu + 0x1000 + LOW_REGION(0x9c0, 0xa68)));
    }
}
