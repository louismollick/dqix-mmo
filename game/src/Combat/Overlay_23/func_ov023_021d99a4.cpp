#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "Resource/StringList.h"

struct Struct_02000c9c_8;
extern "C" unsigned char func_0200fb08(struct Struct_02000c9c_8* gameState);

struct Struct_0201099c_3;

extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);


// USA: func_ov023_021d99a4
extern "C" ARM void func_ov023_021d99a4(void* arg0) {
 enum {Enum_ov023_021d99a4_504=0x1f8};
    char* var0 = (char*)arg0;
    struct Struct_02000c9c_8* var1 = (struct Struct_02000c9c_8*)GameState::GetInstance();
    int var2 = 0x18;
    int var3 = func_0200fb08(var1);
    if (var3 == 4) var2 = 0x19;

    char* var4 = var0 + Enum_ov023_021d99a4_504;
    enum { Enum_ov023_021d99a4_0=0 };
    *(unsigned short*)(var4 + Enum_ov023_021d99a4_0 + 0xa0) = 7;
    *(unsigned short*)(var4 + Enum_ov023_021d99a4_0 + 0xa2) = 0x11;
    *(unsigned short*)(var4 + Enum_ov023_021d99a4_0 + 0xa4) = var2;
    *(unsigned short*)(var4 + Enum_ov023_021d99a4_0 + 0xa6) = 5;
    *(unsigned short*)(var4 + Enum_ov023_021d99a4_0 + 0xa8) = 6;
    *(unsigned short*)(var4 + Enum_ov023_021d99a4_0 + 0xaa) = 6;
    *(unsigned short*)(var4 + Enum_ov023_021d99a4_0 + 0xac) = 0xa;
    *(unsigned short*)(var4 + Enum_ov023_021d99a4_0 + 0xae) = 0x10;
    unsigned char var5 = 0;
    var4[Enum_ov023_021d99a4_0 + 0xb1] = var5;
    var4[Enum_ov023_021d99a4_0 + 0xb5] = 1;
    var4[Enum_ov023_021d99a4_0 + 0xb6] = 1;
    void* var7 = *(void**)(var0 + 0xf8);
    memset(var7, var5, 0x960);
    int var8 = ((int)((StringList*)((struct Struct_0201099c_3*)(var0 + 0xe0)))->GetString(0x4274));
    sprintf((char*)var7, (const char*)(long)var8);
    OpenTextWindow_0205d304(var4, var7, 0, 0, 0, 0, 0, 0);

}
