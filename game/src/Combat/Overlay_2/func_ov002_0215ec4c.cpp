#include <globaldefs.h>


#if defined(jpn)
#define RG(u, j) (j)
#else
#define RG(u, j) (u)
#endif

extern "C" int AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int AppendCursorTag_02041ea4(char* buffer, int entryIndex);

struct MenuCursor_0205c508;
extern "C" void GetMenuCursorPageRange_0205c508(struct MenuCursor_0205c508* cursor, int* outPageStartIndex, int* outPageEndIndex);

extern "C" void AppendActionListEntries_ov002_0215ece4(void* arg0, char* arg1, int arg2, int arg3, int arg4);

// USA: BuildActionListWindowText_ov002_0215ec4c
extern "C" ARM void BuildActionListWindowText_ov002_0215ec4c(void* menu, char* buffer, int hasFrame) {
    int pageStartIndex;
    int pageEndIndex;
    if (buffer == 0) {
        return;
    }
    int cursorIndex = *(short*)((char*)menu + RG(0x1bfa, 0x1ac2)) % 8;
    if (hasFrame) {
        AppendFrameTag_02041c08(buffer, cursorIndex, 8, 5, 5, 5);
    }
    AppendCursorTag_02041ea4(buffer, cursorIndex);
    void* windowManager = (void*)((char*)menu + RG(0x2c8 + 0xc00, 0xe20));
    GetMenuCursorPageRange_0205c508((struct MenuCursor_0205c508*)((unsigned char*)windowManager + 0x54), &pageStartIndex, &pageEndIndex);
    int memberIndex = *(signed char*)((char*)menu + RG(0x1c20, 0x1ae8));
    AppendActionListEntries_ov002_0215ece4(menu, buffer, memberIndex, pageStartIndex, pageEndIndex);
}
