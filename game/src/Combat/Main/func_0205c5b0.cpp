#include <globaldefs.h>

struct Struct_0205c5b0_2;
extern "C" int MoveTouchMenuCursorToTouchPoint_0205c6bc(Struct_0205c5b0_2*);
struct MenuCursor_0205bd04;
extern "C" int GetTouchedMenuCursorIndex_0205bd04(struct MenuCursor_0205bd04*);
struct MenuCursor_0205bb04;
extern "C" void SetMenuCursorIndex_0205bb04(struct MenuCursor_0205bb04*, int);
struct KeyMenuCursor_0205bf3c;
extern "C" void ResetKeyMenuCursorInput_0205bf3c(struct KeyMenuCursor_0205bf3c*);
struct Struct_0205bc10;
extern "C" void ResetTouchMenuCursorInput_0205bc10(struct Struct_0205bc10*);
struct Struct_0205bc2c;
extern "C" int UpdateTouchMenuCursor_0205bc2c(Struct_0205bc2c*, int);
struct MenuCursor_0205bb84;
extern "C" int GetMenuCursorIndex_0205bb84(struct MenuCursor_0205bb84*);
extern "C" int UpdateKeyMenuCursor_0205bf58(void*, void*);
struct MenuCursor_0205bcdc;
extern "C" void SetTouchMenuCursorIndex_0205bcdc(struct MenuCursor_0205bcdc*, int);

struct Struct_0205c5b0 {
    char unknown_0_[0x34];
    int touchedIndex_34_;
    char unknown_38_[0x94 - 0x38];
    unsigned char isTouchMenuCursorEnabled_94_;
    unsigned char isKeyMenuCursorEnabled_95_;
};

// USA: UpdateMenuCursors_0205c5b0
extern "C" ARM int UpdateMenuCursors_0205c5b0(void* cursors, void* ticks) {
    void* updateTicks = ticks;
    struct Struct_0205c5b0* cursorPair = (struct Struct_0205c5b0*)cursors;
    int cursorChange = 0;
    int previousTouchedIndex = cursorPair->touchedIndex_34_;

    if (cursorPair->isTouchMenuCursorEnabled_94_ != 0) {
        if (MoveTouchMenuCursorToTouchPoint_0205c6bc((Struct_0205c5b0_2*)cursors) != 0) {
            int touchedIndex = GetTouchedMenuCursorIndex_0205bd04((struct MenuCursor_0205bd04*)((char*)cursorPair + 0x4));
            SetMenuCursorIndex_0205bb04((struct MenuCursor_0205bb04*)((char*)cursorPair + 0x54), touchedIndex);
            ResetKeyMenuCursorInput_0205bf3c((struct KeyMenuCursor_0205bf3c*)((char*)cursorPair + 0x54));
            ResetTouchMenuCursorInput_0205bc10((struct Struct_0205bc10*)((char*)cursorPair + 0x4));
            cursorChange = 1;
            goto done;
        }
    }

    if (cursorPair->isTouchMenuCursorEnabled_94_ != 0) {
        typedef int (*Type_0205c5b0)(struct Struct_0205bc2c*, void*);
        if (((Type_0205c5b0)UpdateTouchMenuCursor_0205bc2c)((struct Struct_0205bc2c*)((char*)cursorPair + 0x4), updateTicks) != 0) {
            int newTouchedIndex = GetTouchedMenuCursorIndex_0205bd04((struct MenuCursor_0205bd04*)((char*)cursorPair + 0x4));
            if (previousTouchedIndex != newTouchedIndex) cursorChange = 2;
            SetMenuCursorIndex_0205bb04((struct MenuCursor_0205bb04*)((char*)cursorPair + 0x54), newTouchedIndex);
            ResetKeyMenuCursorInput_0205bf3c((struct KeyMenuCursor_0205bf3c*)((char*)cursorPair + 0x54));
            goto done;
        }
    }

    if (cursorPair->isKeyMenuCursorEnabled_95_ != 0) {
        int previousKeyIndex = GetMenuCursorIndex_0205bb84((struct MenuCursor_0205bb84*)((char*)cursorPair + 0x54));
        if (UpdateKeyMenuCursor_0205bf58((char*)cursorPair + 0x54, updateTicks) != 0) {
            int keyIndex = GetMenuCursorIndex_0205bb84((struct MenuCursor_0205bb84*)((char*)cursorPair + 0x54));
            if (previousKeyIndex != keyIndex) {
                cursorChange = 1;
                int newKeyIndex = GetMenuCursorIndex_0205bb84((struct MenuCursor_0205bb84*)((char*)cursorPair + 0x54));
                SetTouchMenuCursorIndex_0205bcdc((struct MenuCursor_0205bcdc*)((char*)cursorPair + 0x4), newKeyIndex);
                cursorPair->touchedIndex_34_ = -1;
                ResetTouchMenuCursorInput_0205bc10((struct Struct_0205bc10*)((char*)cursorPair + 0x4));
            }
        }
    }

done:
    return cursorChange;
}
