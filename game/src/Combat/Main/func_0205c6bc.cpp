#include <globaldefs.h>

extern "C" int MoveMenuCursorToTouchPoint_0205bea0(void* cursor);

struct Struct_0205c5b0_2 {
    char unknown_0_[0x94];
    unsigned char isTouchMenuCursorEnabled_94_;
};

// USA: MoveTouchMenuCursorToTouchPoint_0205c6bc
extern "C" ARM int MoveTouchMenuCursorToTouchPoint_0205c6bc(Struct_0205c5b0_2* cursors) {
    int var0 = 0;
    if (cursors->isTouchMenuCursorEnabled_94_) {
        var0 = MoveMenuCursorToTouchPoint_0205bea0((char*)cursors + 4);
    }
    return var0;
}
