#include <globaldefs.h>
#include "Resource/GameStrings.h"
#include "Resource/StringList.h"

struct Struct_0201099c_3;
extern "C" int AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int AppendCursorTag_02041ea4(char* buffer, int entryIndex);
extern "C" int AppendMenuEntry_02041b70(char* buffer, int entryIndex, const char* text);
extern "C" int AppendText_02042058(char* buffer, const char* text);
extern "C" int func_02041fac(char* arg0, int arg1, int arg2);

// USA: func_ov002_0216186c
extern "C" ARM void func_ov002_0216186c(char* arg0, char* arg1, int arg2) {
    if (arg1 == NULL) {
        return;
    }

    int var2 = *(short*)(arg0 + 0x1c00 + 0x14);
    if (arg2) {
        AppendFrameTag_02041c08(arg1, var2, 8, 5, 5, 5);
    }
    AppendCursorTag_02041ea4(arg1, var2);

    int var3 = ((int)((StringList*)((struct Struct_0201099c_3*)(arg0 + 0x20)))->GetString(0x23f0));
    func_02041fac(arg1, var3, 0x10);

    AppendMenuEntry_02041b70(arg1, 0, (const char*)((int)GetGameString((eGameString)(0x1b))));

    void* var4 = *(void**)(arg0 + 0x1000 + 0xbdc);
    AppendText_02042058(arg1, (const char*)var4);

    AppendMenuEntry_02041b70(arg1, 1, (const char*)((int)GetGameString((eGameString)(0x1c))));
}
