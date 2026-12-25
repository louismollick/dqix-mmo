#include <globaldefs.h>
#include "Input/Input.h"

extern "C" int MoveMenuCursorToTouchedEntry_0205bd78(void* cursor, int x, int y);

// USA: MoveMenuCursorToTouchPoint_0205bea0
extern "C" ARM int MoveMenuCursorToTouchPoint_0205bea0(void* cursor) {
    if (g_touchInput.pressed_ != 0) {
        int touchX;
        int touchY;
        g_touchInput.GetTouchPoint(&touchX, &touchY);
        return (MoveMenuCursorToTouchedEntry_0205bd78(cursor, touchX, touchY) >= 0) ? 1 : 0;
    }
    return 0;
}
