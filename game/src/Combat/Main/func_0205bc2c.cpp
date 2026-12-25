#include <globaldefs.h>
#include "Input/Input.h"

extern "C" int MoveMenuCursorToTouchedEntry_0205bd78(void* cursor, int x, int y);

struct Struct_0205bc2c {
    int itemCount_0_;
    char unknown_4_[0x30 - 0x4];
    int touchedIndex_30_;
    char unknown_34_[0x4c - 0x34];
    unsigned char isTouchedAgain_4c_;
    unsigned char unknown_4d_;
    unsigned char isTouched_4e_;
};

// USA: UpdateTouchMenuCursor_0205bc2c
extern "C" ARM int UpdateTouchMenuCursor_0205bc2c(Struct_0205bc2c* cursor, int) {
    int touchX, touchY;

    if (cursor->itemCount_0_ == 0) return 0;

    g_touchInput.GetTouchPoint(&touchX, &touchY);

    if (g_touchInput.pressed_ != 0 && cursor->isTouched_4e_ == 0) {
        int previousTouchedIndex;

        cursor->isTouched_4e_ = 1;
        previousTouchedIndex = cursor->touchedIndex_30_;
        cursor->touchedIndex_30_ = MoveMenuCursorToTouchedEntry_0205bd78(cursor, touchX, touchY);
        if (cursor->touchedIndex_30_ < 0) {
            cursor->isTouched_4e_ = 0;
            return 0;
        }
        cursor->isTouchedAgain_4c_ = 1;
        if (previousTouchedIndex != cursor->touchedIndex_30_) cursor->isTouchedAgain_4c_ = 0;
        return 1;
    }

    cursor->isTouchedAgain_4c_ = 0;
    cursor->isTouched_4e_ = 0;
    return 0;
}
