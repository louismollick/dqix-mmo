#include <globaldefs.h>
#include "Resource/StringList.h"

struct Struct_0201099c_3;

extern "C" int AppendXPositionTag_02041a28(char* buffer, int x);
extern "C" int AppendTextCenteredInWidth_02042084(char* buffer, char* text, int availableWidth, int arg3);
#if defined(jpn)
extern "C" int AppendHorizontalLineTag_02041cc0(char* arg0, int arg1);
extern "C" int AppendText_02042058(char* buffer, const char* text);
#else
extern "C" int AppendHorizontalLineTag_02041cc0(char* buffer, int y);
#endif
extern "C" int AppendPositionTag_02041a90(char* buffer, int x, int y);

// USA: BuildColorNameWindowText_ov002_021601e0
#if defined(jpn)
extern "C" ARM void BuildColorNameWindowText_ov002_021601e0(char* menu, char* buffer, int) {
    struct Struct_0201099c_3* stringList;
    int text;

    if (buffer == NULL) return;

    stringList = (struct Struct_0201099c_3*)(menu + 0x8);
    text = ((int)((StringList*)(stringList))->GetString(0x1130));
    AppendText_02042058(buffer, (const char*)text);

    AppendHorizontalLineTag_02041cc0(buffer, 0x10);
    AppendPositionTag_02041a90(buffer, 0, 0x3a);

    text = ((int)((StringList*)(stringList))->GetString((short)(*(short*)(menu + 0x1a00 + 0xce) + 0x31 + 0x1100)));
    AppendTextCenteredInWidth_02042084(buffer, (char*)text, 0x48, 0xa);
}
#else
extern "C" ARM void BuildColorNameWindowText_ov002_021601e0(char* menu, char* buffer, int) {
    struct Struct_0201099c_3* stringList;
    int text;

    if (buffer == NULL) return;

    AppendXPositionTag_02041a28(buffer, 0);

    stringList = (struct Struct_0201099c_3*)(menu + 0x20);
    text = ((int)((StringList*)(stringList))->GetString(0x1130));
    AppendTextCenteredInWidth_02042084(buffer, (char*)text, 0x48, 0);

    AppendHorizontalLineTag_02041cc0(buffer, 0x10);
    AppendPositionTag_02041a90(buffer, 0, 0x3a);

    text = ((int)((StringList*)(stringList))->GetString((short)(*(short*)(menu + 0x1c00 + 0x6) + 0x31 + 0x1100)));
    AppendTextCenteredInWidth_02042084(buffer, (char*)text, 0x48, 0);
}
#endif
