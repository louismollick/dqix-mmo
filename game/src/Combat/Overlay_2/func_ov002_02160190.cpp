#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov002_02160190_7174 = 0x1ace };
#else
enum { Enum_ov002_02160190_7174 = 0x1c06 };
#endif

extern "C" int AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int AppendCursorTag_02041ea4(char* buffer, int entryIndex);

// USA: BuildColorGridWindowText_ov002_02160190
extern "C" ARM void BuildColorGridWindowText_ov002_02160190(char* menu, char* buffer, int hasFrame) {
    if (hasFrame) {
        int colorIndex = *(short*)(menu + Enum_ov002_02160190_7174);
        AppendFrameTag_02041c08(buffer, colorIndex, 8, 5, 5, 5);
    }
    int colorIndex = *(short*)(menu + Enum_ov002_02160190_7174);
    AppendCursorTag_02041ea4(buffer, colorIndex);
}
