#include <globaldefs.h>

#define REGION_OFFSET_0 0x5c
#define REGION_OFFSET_1 0x960

#include "std_library_functions.h"

struct MenuCursor_0205ba68;
struct MenuCursor_0205bacc;

extern "C" int CountListedEnemyGroups_ov000_0217538c(void* battleUI);
extern "C" int GetListedEnemyGroupRow_ov000_021753d8(void* battleUI, int enemyTargetSlot);
extern "C" void ConfigureBattleMenuCursors_ov000_0217c638(void* battleUI, int panelCount, int enemyTargetCount);
extern "C" void SetMenuCursorGrid_0205ba68(struct MenuCursor_0205ba68* cursor, int columnCount, int rowCount, int isRowMajor);
extern "C" void SetMenuCursorItemCount_0205bacc(struct MenuCursor_0205bacc* cursor, int itemCount);
extern "C" void SetMenuCursorIndex_0205bb04(void* cursor, int index);
extern "C" int GetMessageWindow_020421a0();
extern "C" void BuildPartyEnemyTargetListText_ov000_0217a688(void* battleUI, void* panel, int enemyTargetCount, void* text);
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);

// USA: func_ov000_0217a514
extern "C" ARM void func_ov000_0217a514(char* arg0, char* arg1, int arg2, int arg3) {
    if (arg1 == NULL) return;

    int var0 = CountListedEnemyGroups_ov000_0217538c(arg0);
    int var1 = GetListedEnemyGroupRow_ov000_021753d8(arg0, *(signed char*)(arg1 + 0x1d));
    ConfigureBattleMenuCursors_ov000_0217c638(arg0, arg2, arg3);

    char* var2 = arg0 + 0x188;
    *(short*)(var2 + 0xa0) = 0x10;
    *(short*)(var2 + 0xa2) = 1;
    *(short*)(var2 + 0xa4) = 0xd;
    *(short*)(var2 + 0xa6) = 9;
    *(short*)(var2 + 0xa8) = 0xc;
    *(short*)(var2 + 0xaa) = 6;
    *(short*)(var2 + 0xac) = 0xa;
    *(short*)(var2 + 0xae) = 0x10;
    *(unsigned char*)(var2 + 0xb1) = 0x19;

    SetMenuCursorGrid_0205ba68((struct MenuCursor_0205ba68*)(arg0 + 0x244), 1, var0, 0);
    *(int*)(arg0 + 0x248) = 1;
    SetMenuCursorItemCount_0205bacc((struct MenuCursor_0205bacc*)(arg0 + 0x244), var0);
    SetMenuCursorIndex_0205bb04(arg0 + 0x244, var1);

    int var3 = GetMessageWindow_020421a0();
    void* var4 = *(void**)((char*)var3 + REGION_OFFSET_0);
    memset(var4, 0, REGION_OFFSET_1);
    BuildPartyEnemyTargetListText_ov000_0217a688(arg0, arg1, arg3, var4);
    OpenTextWindow_0205d304(var2, var4, 0, 1, 0, 1, 0, 0);
}
