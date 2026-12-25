#include <globaldefs.h>

struct MenuCursor_0205ba68;
extern "C" void SetMenuCursorGrid_0205ba68(struct MenuCursor_0205ba68* cursor, int columnCount, int rowCount, int isRowMajor);
struct MenuCursor_0205bacc;
extern "C" void SetMenuCursorItemCount_0205bacc(struct MenuCursor_0205bacc* cursor, int itemCount);
struct MenuCursor_0205bcdc;
extern "C" void SetTouchMenuCursorIndex_0205bcdc(struct MenuCursor_0205bcdc* cursor, int index);
extern "C" void SetMenuCursorIndex_0205bb04(void* cursor, int index);

// USA: SetupChurchMenuCursors_ov003_0215b3bc
extern "C" ARM void SetupChurchMenuCursors_ov003_0215b3bc(char* church) {
    int entryCount, columnCount, cursorIndex;
    unsigned char cursorWindowId = *(unsigned char*)(church + 0x1a4);
    switch (cursorWindowId) {
    case 1:
        entryCount = *(unsigned char*)(church + 0x589);
        cursorIndex = *(signed char*)(church + 0x584);
        columnCount = 1;
        break;
    case 2:
        entryCount = *(unsigned char*)(church + 0x590);
        cursorIndex = *(signed char*)(church + 0x585);
        columnCount = 1;
        break;
    case 3:
        cursorIndex = *(signed char*)(church + 0x586);
        columnCount = 1;
        entryCount = 2;
        break;
    }

    SetMenuCursorGrid_0205ba68((struct MenuCursor_0205ba68*)(church + 0xf8), columnCount, entryCount, 0);
    SetMenuCursorGrid_0205ba68((struct MenuCursor_0205ba68*)(church + 0x148), columnCount, entryCount, 0);
    SetMenuCursorItemCount_0205bacc((struct MenuCursor_0205bacc*)(church + 0xf8), entryCount);
    SetMenuCursorItemCount_0205bacc((struct MenuCursor_0205bacc*)(church + 0x148), entryCount);
    *(int*)(church + 0xfc) = columnCount;
    *(int*)(church + 0x14c) = columnCount;
    SetTouchMenuCursorIndex_0205bcdc((struct MenuCursor_0205bcdc*)(church + 0xf8), cursorIndex);
    SetMenuCursorIndex_0205bb04((void*)(church + 0x148), cursorIndex);
}
