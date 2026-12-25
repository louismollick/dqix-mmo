#include <globaldefs.h>
#include "Input/Input.h"

extern "C" int func_ov008_02186b18(void* arg0, int arg1, int arg2);

struct MenuCursor_0205bb04;
extern "C" void SetMenuCursorIndex_0205bb04(struct MenuCursor_0205bb04*, int);
extern "C" int UpdateKeyMenuCursor_0205bf58(void*, void*);

// USA: UpdateBattleRecordsMenuInput_ov008_02186a30
extern "C" ARM int UpdateBattleRecordsMenuInput_ov008_02186a30(void* battleRecords, void* ticks) {
    int isTouchUsed = 0;
    int entryIndex = -1;
    int touchX, touchY;
    g_touchInput.GetTouchPoint(&touchX, &touchY);

    if (g_touchInput.pressed_ != 0) {
        isTouchUsed = 1;
        entryIndex = func_ov008_02186b18(battleRecords, touchX, touchY);
        if (entryIndex != -1) {
            SetMenuCursorIndex_0205bb04((struct MenuCursor_0205bb04*)((char*)battleRecords + 0x750), entryIndex);
        }
    } else {
        if (g_touchInput.isRepeatValid_ != 0 && g_touchInput.currentReading_.isHeld != 0) {
            isTouchUsed = 1;
        } else if (g_touchInput.released_ != 0) {
            isTouchUsed = 1;
        }
    }

    if (isTouchUsed == 0) {
        UpdateKeyMenuCursor_0205bf58((char*)battleRecords + 0x750, ticks);
    }
    if (isTouchUsed != 0) {
        if (entryIndex == -1) return 0;
        if (entryIndex == -2) return -2;
        if (entryIndex >= 0) return 1;
    }
    return 0;
}
