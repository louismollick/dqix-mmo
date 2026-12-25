#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/BGLayer.h"

extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" void* FindMenuObjectById_ov023_021f6880(void*, int);
extern "C" int func_ov024_021f6f10(void* arg0);
struct Struct_02000c9c_8;
extern "C" unsigned char func_0200fb08(struct Struct_02000c9c_8* arg0);
extern "C" void* GetMenuObjectBGLayer_ov023_021f79e4(void* object);

struct BGLayer_0204b988;

struct BGLayer_0204b8d0;

struct BGLayer_02020cb8_2;

struct Struct_ov004_0215de9c;
extern "C" void SetMenuSpriteTouchRect_ov023_021fb25c(Struct_ov004_0215de9c*, unsigned int, unsigned int, unsigned int, int);

// USA: func_ov004_02165c04
extern "C" ARM int func_ov004_02165c04(void* arg0) {
    unsigned char var0 = func_0200fb08((struct Struct_02000c9c_8*)GameState::GetInstance());
    unsigned short var1 = 0x4a;
    unsigned int var2 = 0;
    switch (var0) {
    case 2: var2 = 1; var1 = 0x5a; break;
    case 4: var2 = 2; var1 = 0x80; break;
    case 3: var2 = 3; break;
    case 5: var2 = 4; var1 = 0x78; break;
    }

    void* var3 = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(arg0), 3);
    if (!var3) return 0;
    if (func_ov024_021f6f10(var3) != 2) return 0;

    *(unsigned char*)((char*)var3 + 0xc) |= 1;
    void* var4 = GetMenuObjectBGLayer_ov023_021f79e4(var3);
    ((BGLayer*)((struct BGLayer_0204b988*)var4))->BlitSpriteByIndex(0, 0, 0, 0xffff);
    if (var2 != 0) {
        ((BGLayer*)((struct BGLayer_0204b8d0*)var4))->BlitSpriteByIndex(var2, 0, 0, 0x16, 2, 9, 3, 0xffff);
    }
    ((BGLayer*)((struct BGLayer_02020cb8_2*)var4))->CleanCacheAndUploadIndexBuffer((const void*)(0));

    void* var5 = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(arg0), 0x1f8);
    if (var5 && func_ov024_021f6f10(var5) == 1) {
        if (!var5) return 0;
        SetMenuSpriteTouchRect_ov023_021fb25c((struct Struct_ov004_0215de9c*)var5, 0, 0, var1, 0x11);
    }
    return 0;
}
