#include "Resource/StringList.h"


#include <globaldefs.h>
#include "std_library_functions.h"

struct Struct_0201099c_3;
extern "C" int AppendTextColorTag_02041e70(char*, int);
extern "C" int AppendXPositionTag_02041a28(char*, int);
extern "C" int AppendText_02042058(char*, const char*);
extern "C" int func_020420e8(void*, int);

struct TextWindowManager_0205d5d0;
extern "C" int SetTextWindowText_0205d5d0(TextWindowManager_0205d5d0*, int, int, int, unsigned char);

// USA: func_ov023_021d9a6c
extern "C" ARM void func_ov023_021d9a6c(char* arg0) {
    int var10 = *(int*)(arg0 + 0xd9c);
    if (!(var10 & 0x100)) return;

    if (*(signed char*)(arg0 + 0xc58) >= 0xb) {
        *(int*)(arg0 + 0xd9c) = var10 & ~0x100;
        return;
    }

    unsigned char var11 = *(unsigned char*)(arg0 + 0xda3);
    char* var12 = *(char**)(arg0 + 0xf8);
    char* var13 = arg0 + var11;
    short var14 = (short)(var11 * 100);

    short var15[7];
    var15[0] = (short)(var14 + 0x2710);
    var15[1] = (short)(*(unsigned char*)(var13 + 0xda4) + 0x2af8);
    var15[2] = (short)(var14 + 0x3a98 + *(unsigned char*)(var13 + 0xdac));
    var15[3] = (short)(*(unsigned char*)(var13 + 0xdae) + 0x3e80);
    var15[4] = (short)(var14 + 0x2ee0 + *(unsigned char*)(var13 + 0xda6));
    var15[5] = (short)(*(unsigned char*)(var13 + 0xdaa) + 0x36b0);
    var15[6] = (short)(*(unsigned char*)(var13 + 0xda8) + 0x32c8);

    memset(var12, 0, 0x960);

    int var16;
    for (var16 = 0; var16 < *(signed char*)(arg0 + *(unsigned char*)(arg0 + 0xda3) + 0xda0); var16++) {
        signed char var17 = *(signed char*)(arg0 + 0xc58);
        int var18 = 15;
        if (var16 == var17 - 1) var18 = 14;
        AppendTextColorTag_02041e70(var12, var18);

        if (var16 < 7) {
            short var19 = var15[var16];
            AppendXPositionTag_02041a28(var12, 0x32 - func_020420e8((void*)((int)((StringList*)((Struct_0201099c_3*)(arg0 + 0xe0)))->GetString(var19)), 0));
            AppendText_02042058(var12, (const char*)((int)((StringList*)((Struct_0201099c_3*)(arg0 + 0xe0)))->GetString(var19)));
            AppendText_02042058(var12, (const char*)((int)((StringList*)((Struct_0201099c_3*)(arg0 + 0xe0)))->GetString(0x4273)));
        } else if (var16 == 7) {
            char* var20 = (*(char***)(arg0 + 0xdb0))[*(unsigned char*)(arg0 + 0xda3)];
            if (*(signed char*)var20 != 0) {
                AppendXPositionTag_02041a28(var12, 0x32 - func_020420e8(var20, 0));
                AppendText_02042058(var12, var20);
            } else {
                AppendText_02042058(var12, (const char*)((int)((StringList*)((Struct_0201099c_3*)(arg0 + 0xe0)))->GetString(0x4274)));
            }
        }
    }

    SetTextWindowText_0205d5d0((TextWindowManager_0205d5d0*)(arg0 + 0x1f8), 0, (int)var12, 0, 0);
    *(int*)(arg0 + 0xd9c) &= ~0x100;
}

