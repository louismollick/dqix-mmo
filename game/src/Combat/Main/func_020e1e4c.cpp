#include <globaldefs.h>
#include "Input/Input.h"

struct Struct_020e1e4c;
extern "C" ARM int FindCanvasEntryAtPoint_020e1eb0(struct Struct_020e1e4c* canvasWindow, int x, int y);

// USA: GetTouchedCanvasEntry_020e1e4c
extern "C" ARM int GetTouchedCanvasEntry_020e1e4c(struct Struct_020e1e4c* canvasWindow) {
    if (!g_touchInput.pressed_) {
        goto no_flag;
    }
    {
        int touchX, touchY;
        g_touchInput.GetTouchPoint(&touchX, &touchY);
        int entryIndex = FindCanvasEntryAtPoint_020e1eb0(canvasWindow, (short)touchX, (short)touchY);
        return (entryIndex < 0) ? -2 : entryIndex;
    }
no_flag:
    return -1;
}
