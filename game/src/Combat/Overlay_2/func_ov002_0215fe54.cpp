#include <globaldefs.h>
#include "Resource/StringList.h"

#if defined(jpn)
extern "C" int AppendMenuEntry_02041b70(char* buffer, int entryIndex, const char* text);
extern "C" int AppendText_02042058(char* buffer, const char* text);
extern "C" int AppendPositionTag_02041a90(char* buffer, int x, int y);
extern "C" void* GetMessageWindow_020421a0(void);
extern "C" void SetMessageNumber_020465c0(void* window, int index, int number);
extern "C" void SetMessageNumberAlignment_020465d8(void* window, int index, unsigned char alignment);
extern "C" void SetMessageNumberWidth_020465f0(void* window, int index, unsigned char width);
extern "C" void func_020474a8(void* arg0, int arg1, const char* arg2, char* arg3);

// JPN: AppendActionListEntries_ov002_0215ece4
extern "C" ARM void AppendActionListEntries_ov002_0215ece4(void* arg0, char* arg1, int arg2, int arg3, int arg4) {
    char* var0 = (char*)arg0;
    char* var1;
    int var2;
    int var3 = 0;
    int var4 = (arg2 >= 0) && (arg2 <= 3);

    if (var4) {
        int var5;
        var2 = arg4 - 1;
        var1 = var0 + 0x1000;
        for (var5 = arg3; var5 < arg4; var5++) {
            void* var6 = *(void**)(var0 + (var5 << 2) + 0x2000 + 0x2d0);
            if (var6 != 0) {
                const char* var7 = *(const char**)var6;
                AppendMenuEntry_02041b70(arg1, var3, var7);
                if (var5 != var2) {
                    AppendText_02042058(arg1, *(char**)(var1 + 0xaa4));
                }
                var3++;
            }
        }
    }

    int var9 = *(unsigned char*)(var0 + 0x2000 + 0x350);
    if (var9 != 0) {
        var9 = (var9 + 7) / 8;
        void* var10 = GetMessageWindow_020421a0();
        SetMessageNumber_020465c0(var10, 0, arg3 / 8 + 1);
        SetMessageNumber_020465c0(var10, 1, var9);
        SetMessageNumberWidth_020465f0(var10, 0, 1);
        SetMessageNumberWidth_020465f0(var10, 1, 1);
        SetMessageNumberAlignment_020465d8(var10, 0, 1);
        SetMessageNumberAlignment_020465d8(var10, 1, 0);
        AppendPositionTag_02041a90(arg1, 0x20, 0x74);
        char var11[0x40] = {};
        func_020474a8(var10, 8, ((StringList*)(var0 + 8))->GetString(9), var11);
        AppendText_02042058(arg1, var11);
    }
}
#endif
