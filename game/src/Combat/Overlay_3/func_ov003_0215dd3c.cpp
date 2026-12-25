#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov003_0215dd3c_328 = 0x160 };
enum { Enum_ov003_0215dd3c_960 = 0x3d8 };
enum { Enum_ov003_0215dd3c_961 = 0x3d9 };
enum { Enum_ov003_0215dd3c_156 = 0xb4 };
enum { Enum_ov003_0215dd3c_236 = 0x104 };
enum { Enum_ov003_0215dd3c_160 = 0xb8 };
enum { Enum_ov003_0215dd3c_240 = 0x108 };
#else
enum { Enum_ov003_0215dd3c_328 = 0x148 };
enum { Enum_ov003_0215dd3c_960 = 0x3c0 };
enum { Enum_ov003_0215dd3c_961 = 0x3c1 };
enum { Enum_ov003_0215dd3c_156 = 0x9c };
enum { Enum_ov003_0215dd3c_236 = 0xec };
enum { Enum_ov003_0215dd3c_160 = 0xa0 };
enum { Enum_ov003_0215dd3c_240 = 0xf0 };
#endif


struct MenuCursor_0205ba68;
extern "C" void SetMenuCursorGrid_0205ba68(struct MenuCursor_0205ba68* cursor, int columnCount, int rowCount, int isRowMajor);
struct MenuCursor_0205bacc;
extern "C" void SetMenuCursorItemCount_0205bacc(struct MenuCursor_0205bacc* cursor, int itemCount);
struct MenuCursor_0205bcdc;
extern "C" void SetTouchMenuCursorIndex_0205bcdc(struct MenuCursor_0205bcdc* cursor, int index);
extern "C" void SetMenuCursorIndex_0205bb04(void* cursor, int index);

// USA: SetupInnMenuCursors_ov003_0215dd3c
extern "C" ARM void SetupInnMenuCursors_ov003_0215dd3c(char* inn) {
    int entryCount, columnCount, cursorIndex;
    if (*(unsigned char*)(inn + Enum_ov003_0215dd3c_328) == 1) {
        entryCount = *(unsigned char*)(inn + Enum_ov003_0215dd3c_960);
        columnCount = 1;
        cursorIndex = *(signed char*)(inn + Enum_ov003_0215dd3c_961);
    }
    SetMenuCursorGrid_0205ba68((struct MenuCursor_0205ba68*)(inn + Enum_ov003_0215dd3c_156), columnCount, entryCount, 0);
    SetMenuCursorGrid_0205ba68((struct MenuCursor_0205ba68*)(inn + Enum_ov003_0215dd3c_236), columnCount, entryCount, 0);
    SetMenuCursorItemCount_0205bacc((struct MenuCursor_0205bacc*)(inn + Enum_ov003_0215dd3c_156), entryCount);
    SetMenuCursorItemCount_0205bacc((struct MenuCursor_0205bacc*)(inn + Enum_ov003_0215dd3c_236), entryCount);
    *(int*)(inn + Enum_ov003_0215dd3c_160) = columnCount;
    *(int*)(inn + Enum_ov003_0215dd3c_240) = columnCount;
    SetTouchMenuCursorIndex_0205bcdc((struct MenuCursor_0205bcdc*)(inn + Enum_ov003_0215dd3c_156), cursorIndex);
    SetMenuCursorIndex_0205bb04((void*)(inn + Enum_ov003_0215dd3c_236), cursorIndex);
}
