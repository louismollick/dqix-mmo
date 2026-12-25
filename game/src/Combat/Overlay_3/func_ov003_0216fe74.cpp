#include <globaldefs.h>
#include "Resource/StringList.h"

struct TextWindowManager_0205de24_2;
extern "C" void SetNextTextWindowBGLayer_0205de24(struct TextWindowManager_0205de24_2* windowManager, unsigned char isSubScreen, unsigned char bgIndex);

extern "C" void* __clear(void* arg0, int arg1);

extern "C" int AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);

struct Struct_0201099c_3;
extern "C" short func_ov003_0216df38(char* arg0, struct Struct_0201099c_3* arg1, int arg2);

struct TextWindowManager_0205d5d0;
extern "C" int SetTextWindowText_0205d5d0(struct TextWindowManager_0205d5d0* windowManager, int windowId, int text, int isWrappedAtScreenWidth, unsigned char font);

// USA: func_ov003_0216fe74
extern "C" ARM void func_ov003_0216fe74(char* arg0, int arg1, int arg2, int arg3) {
    char* var0 = *(char**)(arg0 + 0x3c);
    if (var0 == 0) {
        return;
    }
    SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2*)var0, 0, 1);

    (*(char**)(arg0 + 0x3c))[0xb1] = 0;

    var0 = *(char**)(arg0 + 0x3c);
    *(short*)(var0 + 0xa0) = 0x11;
    *(short*)(var0 + 0xa2) = 9;

    var0 = *(char**)(arg0 + 0x3c);
    *(short*)(var0 + 0xa4) = 6;
    *(short*)(var0 + 0xa6) = 6;

    var0 = *(char**)(arg0 + 0x3c);
    *(short*)(var0 + 0xa8) = 0xc;
    *(short*)(var0 + 0xaa) = 0xe;

    var0 = *(char**)(arg0 + 0x3c);
    *(short*)(var0 + 0xac) = 0xa;
    *(short*)(var0 + 0xae) = 0x10;

    (*(char**)(arg0 + 0x3c))[0xb5] = 1;

    char var3[0x200];
    __clear(var3, 0x200);

    if (arg3 != -1) {
        AppendFrameTag_02041c08(var3, arg3, 8, 5, 5, 5);
    }

    short var4 = func_ov003_0216df38(var3, (struct Struct_0201099c_3*)(arg0 + 0xdc), arg1);

    var0 = *(char**)(arg0 + 0x3c);
    *(short*)(var0 + 0xa4) = (short)((0x20 - var4) >> 1);
    *(short*)(var0 + 0xa6) = 6;

    var0 = *(char**)(arg0 + 0x3c);
    *(short*)(var0 + 0xa0) = var4;
    *(short*)(var0 + 0xa2) = 9;

    SetTextWindowText_0205d5d0((struct TextWindowManager_0205d5d0*)*(char**)(arg0 + 0x3c), 0, (int)var3, 1, 0);
}
