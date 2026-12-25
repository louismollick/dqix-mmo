#include <globaldefs.h>
#include "Resource/GameStrings.h"
#include "Resource/StringList.h"

#if defined(jpn)
enum { Enum_ov002_0215f4e8_7166 = 0x1ac6, Enum_ov002_0215f4e8_3036 = 0xaa4, Enum_ov002_0215f4e8_32 = 0x8 };
#else
enum { Enum_ov002_0215f4e8_7166 = 0x1bfe, Enum_ov002_0215f4e8_3036 = 0xbdc, Enum_ov002_0215f4e8_32 = 0x20 };
#endif

struct Struct_0201099c_3;
extern "C" int AppendFrameTag_02041c08(char *buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int AppendCursorTag_02041ea4(char *buffer, int entryIndex);
extern "C" int AppendText_02042058(char *buffer, const char *text);
#if defined(jpn)
extern "C" int AppendHorizontalLineTag_02041cc0(char *arg0, int arg1);
#else
extern "C" int AppendHorizontalLineTag_02041cc0(char *buffer, int y);
#endif
extern "C" int AppendPositionTag_02041a90(char *buffer, int x, int y);
extern "C" int AppendTextColorTag_02041e70(char *buffer, int colorIndex);
extern "C" int AppendMenuEntry_02041b70(char *buffer, int entryIndex, const char *text);
extern "C" void GetMiscMenuEntries_ov002_02156080(void *menu, short *outEntryIds, short *outCount);
extern "C" int func_ov002_02161920(void *arg0);

// USA: BuildMiscMenuWindowText_ov002_0215f4e8
extern "C" ARM void BuildMiscMenuWindowText_ov002_0215f4e8(unsigned char *menu, char *buffer, int hasFrame) {
    if (buffer == NULL) return;

    int cursorIndex = *(short *) (menu + Enum_ov002_0215f4e8_7166);
    if (hasFrame) {
        AppendFrameTag_02041c08(buffer, cursorIndex, 8, 5, 5, 5);
    }
    AppendCursorTag_02041ea4(buffer, cursorIndex);
#if defined(jpn)
    AppendText_02042058(buffer, (const char *) ((int)((StringList*)((struct Struct_0201099c_3 *) (menu + Enum_ov002_0215f4e8_32)))->GetString(0xfa0)));
#else
    AppendText_02042058(buffer, GetGameString((eGameString)(0x16)));
#endif
    AppendText_02042058(buffer, *(const char **) (menu + 0x1000 + Enum_ov002_0215f4e8_3036));
    AppendHorizontalLineTag_02041cc0(buffer, 0x18);
    AppendPositionTag_02041a90(buffer, 0xc, 0x1f);

    short entryCount = 0;
    short entryIds[9];
    GetMiscMenuEntries_ov002_02156080(menu, entryIds, &entryCount);
    int wirelessMode = func_ov002_02161920(menu);
    for (unsigned char i = 0; i < entryCount; i++) {
        short entryId = entryIds[i];
        if (wirelessMode == 1 && entryId == 6) {
            AppendTextColorTag_02041e70(buffer, 3);
        }
        AppendMenuEntry_02041b70(buffer, i,
                      (const char *) ((int)((StringList*)((struct Struct_0201099c_3 *) (menu + Enum_ov002_0215f4e8_32)))->GetString((short) (entryId + 0xfa1))));
        if (i != entryCount - 1) {
            AppendText_02042058(buffer, *(const char **) (menu + 0x1000 + Enum_ov002_0215f4e8_3036));
        }
        if (wirelessMode == 1 && entryId == 6) {
            AppendTextColorTag_02041e70(buffer, 0xf);
        }
    }
}
