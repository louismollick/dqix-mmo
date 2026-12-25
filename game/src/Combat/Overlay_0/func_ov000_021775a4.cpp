#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_0201099c_3;

extern "C" int HasCursorFrame_ov000_0217542c(void* battleUI);
extern "C" int AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int AppendCursorTag_02041ea4(char* buffer, int entryIndex);
extern "C" void* func_0202ae18(void);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" int AppendMenuEntry_02041b70(char* buffer, int entryIndex, const char* text);
extern "C" int AppendText_02042058(char* buffer, const char* text);

extern short data_ov000_021834bc[];

// USA: func_ov000_021775a4
extern "C" ARM void func_ov000_021775a4(void* arg0, char* arg1) {
    if (arg1 == NULL) return;

#if defined(jpn)
    signed char var0 = *(signed char*)((char*)arg0 + 0x1f00 + 0xa2);
#else
    signed char var0 = *(signed char*)((char*)arg0 + 0x1d00 + 0x6a);
#endif
    int var1 = 0;

    if (HasCursorFrame_ov000_0217542c(arg0)) {
        AppendFrameTag_02041c08(arg1, var0, 8, 5, 5, 5);
    }
    AppendCursorTag_02041ea4(arg1, var0);

    void* var2 = func_0202ae18();
    int var3 = 3;
    if (IsLocalWirelessOn_0202b7d8((int*)var2)) {
        if (GetProtagonistObjectIndex_020100a8(GameState::GetInstance()) == 0) var3 = 4;
    }

    struct Struct_0201099c_3* var4 = (struct Struct_0201099c_3*)((char*)arg0 + 0xb8);
    for (int var5 = 0; var5 < var3; var5++) {
        int var6 = ((int)((StringList*)(var4))->GetString(data_ov000_021834bc[var5]));
        AppendMenuEntry_02041b70(arg1, var1, (const char*)var6);
        if (var5 != var3 - 1) {
            int var7 = ((int)((StringList*)(var4))->GetString(0));
            AppendText_02042058(arg1, (const char*)var7);
        }
        var1++;
    }
}
