#include <globaldefs.h>

struct MenuCursor_0205bb84;
extern "C" int GetMenuCursorIndex_0205bb84(struct MenuCursor_0205bb84*);

struct MenuCursor_0205bd04 {
    char unknown_0_[0x4e];
    unsigned char isTouched_4e_;
};

// USA: GetTouchedMenuCursorIndex_0205bd04
extern "C" ARM int GetTouchedMenuCursorIndex_0205bd04(struct MenuCursor_0205bd04* cursor) {
    if (cursor->isTouched_4e_ == 0) return -1;
    return GetMenuCursorIndex_0205bb84((struct MenuCursor_0205bb84*)cursor);
}
