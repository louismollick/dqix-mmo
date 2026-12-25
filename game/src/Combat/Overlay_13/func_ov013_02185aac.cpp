#if defined(jpn)
#define R(j,u) (j)
#define data_ov013_02187d98 data_ov013_02188ccc
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "std_library_functions.h"

struct TextWindowManager_0205de24_2;
extern "C" void SetNextTextWindowBGLayer_0205de24(struct TextWindowManager_0205de24_2* windowManager, unsigned char isSubScreen, unsigned char bgIndex);

struct MenuCursor_0205ba68;
extern "C" void SetMenuCursorGrid_0205ba68(struct MenuCursor_0205ba68* cursor, int columnCount, int rowCount, int isRowMajor);

struct MenuCursor_0205bacc;
extern "C" void SetMenuCursorItemCount_0205bacc(struct MenuCursor_0205bacc* cursor, int itemCount);

struct MenuCursor_0205bcdc;
extern "C" void SetTouchMenuCursorIndex_0205bcdc(struct MenuCursor_0205bcdc* cursor, int index);

extern "C" void SetMenuCursorIndex_0205bb04(void* cursor, int index);
extern "C" void BuildSkillPointAllocationYesNoWindowText_ov013_02185be0(void* allocationWindows, void* buffer);
#if defined(jpn)
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins);
#else
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#endif

extern int data_ov013_02187d98;

// USA: OpenSkillPointAllocationYesNoWindow_ov013_02185aac
extern "C" ARM void OpenSkillPointAllocationYesNoWindow_ov013_02185aac(unsigned char* allocationWindows) {
    SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2*)(allocationWindows + R(0x34, 0x38)), 0, 2);

    *(unsigned short*)(allocationWindows + R(0xd4, 0xd8)) = 7;
    *(unsigned short*)(allocationWindows + R(0xd6, 0xda)) = 5;
    *(unsigned short*)(allocationWindows + R(0xd8, 0xdc)) = 0x19;
    *(unsigned short*)(allocationWindows + R(0xda, 0xde)) = 0x13;
    *(unsigned short*)(allocationWindows + R(0xdc, 0xe0)) = 0xc;
    *(unsigned short*)(allocationWindows + R(0xde, 0xe2)) = 7;
    *(unsigned short*)(allocationWindows + R(0xe0, 0xe4)) = 0xa;
    *(unsigned short*)(allocationWindows + R(0xe2, 0xe6)) = 0x10;
    allocationWindows[R(0xe5, 0xe9)] = 3;

    if (allocationWindows[R(0x5cc, 0x640)] != 0) allocationWindows[R(0xe9, 0xed)] = 0;
    else allocationWindows[R(0xe9, 0xed)] = 1;

    memset(*(void**)(allocationWindows + R(0x5e0, 0x658)), 0, R(0x800, 0x960));

    BuildSkillPointAllocationYesNoWindowText_ov013_02185be0(allocationWindows, *(void**)(allocationWindows + R(0x5e0, 0x658)));

#if defined(jpn)
    OpenTextWindow_0205d304(allocationWindows + R(0x34, 0x38), *(void**)(allocationWindows + R(0x5e0, 0x658)), 0, 0, 0, 1, (int)&data_ov013_02187d98);
#else
    OpenTextWindow_0205d304(allocationWindows + R(0x34, 0x38), *(void**)(allocationWindows + R(0x5e0, 0x658)), 0, 0, 0, 1, (int)&data_ov013_02187d98, 1);
#endif

    allocationWindows[R(0xe5, 0xe9)] = 3;
    *(int*)(allocationWindows + R(0x3c, 0x40)) = 1;
    *(int*)(allocationWindows + R(0x8c, 0x90)) = 1;
    SetMenuCursorGrid_0205ba68((struct MenuCursor_0205ba68*)(allocationWindows + R(0x38, 0x3c)), 1, 2, 0);
    SetMenuCursorGrid_0205ba68((struct MenuCursor_0205ba68*)(allocationWindows + R(0x88, 0x8c)), 1, 2, 0);
    SetMenuCursorItemCount_0205bacc((struct MenuCursor_0205bacc*)(allocationWindows + R(0x38, 0x3c)), 2);
    SetMenuCursorItemCount_0205bacc((struct MenuCursor_0205bacc*)(allocationWindows + R(0x88, 0x8c)), 2);

    int cursorIndex = *(int*)(allocationWindows + R(0x5e8, 0x660));
    SetTouchMenuCursorIndex_0205bcdc((struct MenuCursor_0205bcdc*)(allocationWindows + R(0x38, 0x3c)), cursorIndex);
    SetMenuCursorIndex_0205bb04(allocationWindows + R(0x88, 0x8c), cursorIndex);
}
