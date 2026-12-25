#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState* gameState, int index);
extern "C" int func_02053c6c(unsigned char* arg0);
extern "C" void SetCharacterModelFacing_ov023_021e60e0(void* characterModel, unsigned int angle);
extern "C" void func_ov023_021e616c(char* arg0);
extern "C" int StartCharacterModelLoad_ov023_021e5974(int characterModel, int memberData, int memberIndex, int arg3, int isReloadForced);

struct Struct_ov023_021fc71c {
    unsigned char unknown_0_0_ : 1;
    unsigned char unknown_0_1_ : 7;
};

// USA: func_ov023_021fc71c
extern "C" ARM void func_ov023_021fc71c(void* arg0, int arg1, int arg2) {
    GameState* var0 = GameState::GetInstance();
    GameObject* var1 = GetPartyMemberBaseByIndex_0200ff1c(var0, arg1);
    unsigned char var2 = ((struct Struct_ov023_021fc71c*)((char*)arg0 + 0x1864))->unknown_0_0_;
    int var3 = (var2 + 1) % 2;
    int var4 = var3 * 0xc20;
    char* var5 = (char*)arg0 + 0x20;
    if (arg2 != 0) {
        SetCharacterModelFacing_ov023_021e60e0(var5 + var4, 0x1eb);
    }
    func_ov023_021e616c(var5 + var4);
    int var6 = func_02053c6c((unsigned char*)var1);
    StartCharacterModelLoad_ov023_021e5974((int)(var5 + var4), var6, arg1, 1, 0);
    *(unsigned char*)((int)arg0 + 0x1864) |= 8;
}
