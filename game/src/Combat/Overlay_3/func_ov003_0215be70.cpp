#include <globaldefs.h>
#include "Resource/StringList.h"

struct Struct_0201099c_3;
extern "C" int AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int AppendCursorTag_02041ea4(char* buffer, int entryIndex);
extern "C" int AppendMenuEntry_02041b70(char* buffer, int entryIndex, const char* text);
extern "C" int AppendText_02042058(char* buffer, const char* text);

extern char gMenuEntrySeparatorText_ov003_0217fe7f;

// USA: func_ov003_0215be70
extern "C" ARM void func_ov003_0215be70(char* arg0, char* arg1, int arg2) {
	int var0;
	struct Struct_0201099c_3* var1;
	signed char var2;

	if (arg1 == NULL) return;

	var2 = *(signed char*)(arg0 + 0x586);
	if (arg2) {
		AppendFrameTag_02041c08(arg1, var2, 8, 5, 5, 5);
	}
	AppendCursorTag_02041ea4(arg1, var2);

	var1 = (struct Struct_0201099c_3*)(arg0 + 0x64);
	for (var0 = 0; var0 < 2; var0++) {
		int var3 = ((int)((StringList*)(var1))->GetString((short)(var0 + 0x14)));
		AppendMenuEntry_02041b70(arg1, var0, (const char*)var3);
		if (var0 != 1) {
			AppendText_02042058(arg1, &gMenuEntrySeparatorText_ov003_0217fe7f);
		}
	}
}
